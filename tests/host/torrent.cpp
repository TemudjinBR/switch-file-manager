// Testes de host do cliente BitTorrent do SFM (ver include/network/torrent.h).
// Cobre a lógica pura (sha1, bencode, parsers, codec, agendador, BEP 9) e a
// sessão download() de ponta a ponta: peers injetados, peers hostis e um peer
// TCP real em loopback. O peer de teste segue os BEPs à risca e derruba quem
// não segue — foi um peer de teste permissivo que escondeu os ids trocados.
#include "network/torrent.h"

#include "network/socket_runtime.h"
#include "switch.h"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
#include <thread>
#include <atomic>
#include <chrono>
#include <memory>
#include <poll.h>
#include <sys/stat.h>
#include <vector>

using namespace sfm::net::torrent;

// ---- helpers de fixture ----
static std::string beStr(const std::string& s) { return std::to_string(s.size()) + ":" + s; }
static std::string beInt(long long v) { return "i" + std::to_string(v) + "e"; }
static std::string toStr(const std::vector<uint8_t>& v) { return std::string(v.begin(), v.end()); }
static uint32_t be32Of(const std::string& s, size_t at) {
    return (uint32_t(uint8_t(s[at])) << 24) | (uint32_t(uint8_t(s[at + 1])) << 16) |
           (uint32_t(uint8_t(s[at + 2])) << 8) | uint32_t(uint8_t(s[at + 3]));
}
static std::string makeContent(size_t n) {
    std::string c;
    c.reserve(n);
    for (size_t i = 0; i < n; ++i) c += char((i * 37 + 11) % 251);
    return c;
}
// Lê um arquivo inteiro; aborta se não existir (fixtures de teste).
static std::string slurp(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    assert(f.is_open());
    return std::string((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
}

// ---- peer de teste fiel aos BEPs 3, 9 e 10 (lado que envia) ----
struct Swarm {
    std::string content, infoHash, metadata;
    uint32_t pieceLength = 0;
    uint32_t pieces() const { return uint32_t((content.size() + pieceLength - 1) / pieceLength); }
};
struct StrictPeer {
    const Swarm* swarm = nullptr;
    bool serveMetadata = false, hostileMetadata = false, neverUnchoke = false, silent = false;
    int corrupt = 0;                 // blocos a corromper (todos da peça 0)
    int dropAfter = -1;              // encerra depois de N blocos
    int rechokeEvery = 0;            // choke/unchoke a cada N blocos
    std::vector<bool> have;          // vazio = seed
    std::string injected;            // bytes crus logo depois do handshake
    std::string in, out;
    bool shaken = false, choked = true, interested = false, closed = false;
    int blocks = 0, violations = 0, metadataServed = 0;
    std::string why;

    void violate(const std::string& reason) { ++violations; why = reason; closed = true; }
    static std::string be(uint32_t v) { return {char(v >> 24), char(v >> 16), char(v >> 8), char(v)}; }
    static std::string msg(uint8_t id, const std::string& body) { return be(uint32_t(body.size() + 1)) + char(id) + body; }
    bool has(uint32_t i) const { return have.empty() || have[i]; }
    void feed(const std::string& bytes) {
        in += bytes;
        if (!shaken) {
            if (in.size() < 68) return;
            if (in[0] != 19 || in.compare(1, 19, "BitTorrent protocol") || in.compare(28, 20, swarm->infoHash)) return violate("handshake");
            in.erase(0, 68);
            shaken = true;
            std::string hs = std::string(1, char(19)) + "BitTorrent protocol" + std::string(8, '\0') + swarm->infoHash + "-TEST01-abcdefghijkl";
            if (serveMetadata) hs[25] = char(0x10);
            out += hs + injected;
            if (silent) return;
            std::string bits((swarm->pieces() + 7) / 8, '\0');
            for (uint32_t i = 0; i < swarm->pieces(); ++i)
                if (has(i)) bits[i / 8] = char(uint8_t(bits[i / 8]) | (0x80 >> (i % 8)));
            out += msg(5, bits);
            // id 7 de propósito: o cliente responde pelo id que ELE anunciou (1).
            if (serveMetadata) out += msg(20, std::string(1, '\0') + "d1:md11:ut_metadatai7ee13:metadata_sizei" +
                                              std::to_string(hostileMetadata ? 2000000000L : long(swarm->metadata.size())) + "ee");
        }
        while (!closed && in.size() >= 4) {
            const uint32_t len = be32Of(in, 0);
            if (len > 65536) return violate("mensagem enorme");
            if (in.size() < 4 + size_t(len)) return;
            const std::string m = in.substr(4, len);
            in.erase(0, 4 + size_t(len));
            if (len) handle(uint8_t(m[0]), m.substr(1));
        }
    }
    void handle(uint8_t id, const std::string& b) {
        if (silent) return;
        if (id == 2) {
            if (!b.empty()) return violate("interested com corpo");
            interested = true;
            if (!neverUnchoke) { choked = false; out += msg(1, ""); }
        } else if (id == 6) {
            if (b.size() != 12) return violate("request malformado");
            if (!interested) return violate("request sem interested");
            const uint32_t i = be32Of(b, 0), at = be32Of(b, 4), n = be32Of(b, 8);
            if (choked) return rechokeEvery ? void() : violate("request com choke");
            if (n == 0 || n > 16384) return violate("bloco de " + std::to_string(n));
            if (i >= swarm->pieces() || uint64_t(i) * swarm->pieceLength + at + n > swarm->content.size()) return violate("fora do conteúdo");
            if (!has(i)) return violate("peça que não tenho");
            if (dropAfter >= 0 && blocks >= dropAfter) { closed = true; return; }
            std::string data = swarm->content.substr(size_t(i) * swarm->pieceLength + at, n);
            if (corrupt > 0 && i == 0) { --corrupt; data[0] = char(data[0] ^ 0x5A); }
            out += msg(7, be(i) + be(at) + data);
            if (++blocks && rechokeEvery && blocks % rechokeEvery == 0) out += msg(0, "") + msg(1, "");
        } else if (id == 20) {
            if (b.empty()) return violate("extensão vazia");
            if (b[0] == 0) return; // handshake estendido do cliente
            if (b[0] != 7) return violate("ut_metadata com id errado");
            int type, piece; long total; std::string data, err;
            if (!MetadataExchange::decode(b.substr(1), type, piece, total, data, err) || type != 0) return violate("ut_metadata");
            const size_t at = size_t(piece) * 16384;
            if (at >= swarm->metadata.size()) return;
            ++metadataServed;
            out += msg(20, std::string(1, '\x01') + "d8:msg_typei1e5:piecei" + std::to_string(piece) + "e10:total_sizei" +
                           std::to_string(swarm->metadata.size()) + "ee" + swarm->metadata.substr(at, 16384));
        } else if (id != 4 && id != 3) violate("id inesperado " + std::to_string(id));
    }
};

// O mesmo peer ligado direto à sessão (sem rede).
struct InjectedConn : PeerConn {
    StrictPeer* peer;
    bool dead = false;
    explicit InjectedConn(StrictPeer* p) : peer(p) { p->in.clear(); p->out.clear(); p->shaken = p->interested = p->closed = false; p->choked = true; }
    bool send(const std::string& bytes) override { if (link() == Link::Dead) return false; peer->feed(bytes); return true; }
    bool recv(std::string& out, int) override {
        if (dead || peer->out.empty()) return false;
        const size_t n = std::min<size_t>(peer->out.size(), 7001); // corta no meio das mensagens
        out.append(peer->out, 0, n);
        peer->out.erase(0, n);
        return true;
    }
    void close() override { dead = true; }
    Link link() override { return dead || (peer->closed && peer->out.empty()) ? Link::Dead : Link::Ready; }
};

// O mesmo peer atrás de um socket TCP de verdade.
struct TcpSeeder {
    int listener = -1;
    unsigned port = 0;
    std::atomic<bool> stop{false};
    std::vector<std::unique_ptr<StrictPeer>> served;
    std::thread worker;
    TcpSeeder(const Swarm& swarm, bool metadata, int delayMs = 0) {
        listener = socket(AF_INET, SOCK_STREAM, 0);
        sockaddr_in a{};
        a.sin_family = AF_INET;
        a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        assert(bind(listener, (sockaddr*)&a, sizeof a) == 0 && listen(listener, 8) == 0);
        socklen_t len = sizeof a;
        getsockname(listener, (sockaddr*)&a, &len);
        port = ntohs(a.sin_port);
        worker = std::thread([this, &swarm, metadata, delayMs] {
            std::vector<std::pair<int, StrictPeer*>> conns;
            while (!stop) {
                std::vector<pollfd> fds{{listener, POLLIN, 0}};
                for (auto& c : conns) fds.push_back({c.first, short(POLLIN | (c.second->out.empty() ? 0 : POLLOUT)), 0});
                poll(fds.data(), fds.size(), 20);
                if (delayMs) std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
                for (size_t i = conns.size(); i-- > 0;) {
                    char buf[8192];
                    bool dead = false;
                    if (fds[i + 1].revents & (POLLIN | POLLHUP)) {
                        const ssize_t n = ::recv(conns[i].first, buf, sizeof buf, 0);
                        if (n <= 0) dead = true; else conns[i].second->feed(std::string(buf, size_t(n)));
                    }
                    std::string& out = conns[i].second->out;
                    if (!dead && !out.empty() && (fds[i + 1].revents & POLLOUT)) {
                        const ssize_t n = ::send(conns[i].first, out.data(), std::min<size_t>(out.size(), 65536), MSG_NOSIGNAL | MSG_DONTWAIT);
                        if (n > 0) out.erase(0, size_t(n));
                    }
                    if (dead || conns[i].second->closed) { ::close(conns[i].first); conns.erase(conns.begin() + long(i)); }
                }
                if (fds[0].revents & POLLIN) {
                    const int c = accept(listener, nullptr, nullptr);
                    served.push_back(std::make_unique<StrictPeer>());
                    served.back()->swarm = &swarm;
                    served.back()->serveMetadata = metadata;
                    conns.push_back({c, served.back().get()});
                }
            }
            for (auto& c : conns) ::close(c.first);
        });
    }
    ~TcpSeeder() { stop = true; worker.join(); ::close(listener); }
};

struct RecordingObs : Observer {
    std::vector<Status> seen;
    int cancelAfter = -1;
    int exitsDuring = 0; // socketExit() com a sessão aberta = queda no console
    bool saw(Phase p) const { for (auto& s : seen) if (s.phase == p) return true; return false; }
    bool update(const Status& s) override {
        seen.push_back(s);
        exitsDuring = std::max(exitsDuring, int(socketExitCalls));
        return cancelAfter < 0 || int(seen.size()) <= cancelAfter;
    }
};

static std::string g_tmp; // pasta exclusiva deste processo
struct Fixture {
    Swarm swarm;
    MetaInfo meta, magnet;
};
static Fixture fixture(size_t size, uint32_t pieceLength, const std::string& files = "") {
    Fixture f;
    f.swarm.content = makeContent(size);
    f.swarm.pieceLength = pieceLength;
    std::string hashes;
    for (size_t off = 0; off < size; off += pieceLength) hashes += sha1Raw(f.swarm.content.substr(off, pieceLength));
    f.swarm.metadata = "d" + (files.empty() ? beStr("length") + beInt((long long)size) : beStr("files") + files) +
                       beStr("name") + beStr("Jogo Teste [NSP]") + beStr("piece length") + beInt(pieceLength) +
                       beStr("pieces") + beStr(hashes) + "e";
    f.swarm.infoHash = sha1Raw(f.swarm.metadata);
    std::string err;
    assert(parseTorrentBytes("d8:announce20:http://fake/announce4:info" + f.swarm.metadata + "e", f.meta, err));
    assert(parseMagnet("magnet:?xt=urn:btih:" + sha1Hex(f.swarm.metadata) + "&dn=Link&tr=http://fake/announce", f.magnet, err));
    return f;
}
// Um endereço por peer injetado: 10.0.0.<índice>.
static Options injected(const std::string& dest, std::vector<StrictPeer*> peers) {
    Options o;
    o.destination = dest;
    o.timeoutMs = 1000;
    o.announceRounds = 2;
    o.announceRetryMs = 10;
    o.announceFn = [n = peers.size()](const MetaInfo&) {
        std::vector<Peer> v;
        for (size_t i = 0; i < n; ++i) v.push_back({"10.0.0." + std::to_string(i), 1});
        return v;
    };
    o.peerFactory = [peers](const std::string& ip, unsigned, int, std::string&) {
        return std::unique_ptr<PeerConn>(new InjectedConn(peers[size_t(atoi(ip.c_str() + 7))]));
    };
    return o;
}
static void must(bool ok, const std::string& err, const char* what) {
    if (!ok) { fprintf(stderr, "FALHOU %s: %s\n", what, err.c_str()); abort(); }
}

static void testSha1() {
    assert(sha1Hex("") == "da39a3ee5e6b4b0d3255bfef95601890afd80709");
    assert(sha1Hex("abc") == "a9993e364706816aba3e25717850c26c9cd0d89d");
    assert(sha1Hex("The quick brown fox jumps over the lazy dog") ==
           "2fd4e1c67a2d28fced849ee1bb76e7391b93eb12");
    assert(sha1Hex(std::string(1000000, 'a')) == "34aa973cd4c4daa4f61eeb2bdbad27316534016f");
    assert(sha1Raw("abc").size() == 20);
    // sha1Hex é o hex minúsculo de sha1Raw
    const std::string raw = sha1Raw("abc");
    static const char* hexd = "0123456789abcdef";
    std::string expect;
    for (unsigned char c : raw) { expect += hexd[c >> 4]; expect += hexd[c & 15]; }
    assert(sha1Hex("abc") == expect);
    puts("sha1 ok");
}

static void testBencode() {
    size_t pos;
    Bencode b;
    std::string err;
    pos = 0; assert(bencodeParse("i42e", pos, b, err));
    assert(b.kind == Bencode::Kind::Int && b.i == 42);
    pos = 0; assert(bencodeParse("4:spam", pos, b, err));
    assert(b.kind == Bencode::Kind::Str && b.s == "spam");
    pos = 0; assert(bencodeParse("li1ei2e3:ee-e", pos, b, err));
    assert(b.kind == Bencode::Kind::List && b.list.size() == 3);
    assert(b.list[0].i == 1 && b.list[2].s == "ee-");
    pos = 0; assert(bencodeParse("d3:cow3:moo4:spam4:eggse", pos, b, err));
    assert(b.kind == Bencode::Kind::Dict && b.dict.size() == 2);
    assert(b.find("cow")->s == "moo" && b.find("spam")->s == "eggs");
    assert(b.find("nao-existe") == nullptr);
    // Aninhado + spans (begin/end cobrem o trecho exato no fonte).
    pos = 0;
    const std::string src = std::string("d4:info") + "d6:lengthi100e" + "4:namel3:fooe" + "ee";
    assert(bencodeParse(src, pos, b, err));
    const Bencode* info = b.find("info");
    assert(info && info->kind == Bencode::Kind::Dict);
    const std::string infoValue = "d6:lengthi100e" "4:namel3:fooe" "e";
    assert(src.substr(info->begin, info->end - info->begin) == infoValue);
    assert(info->find("length") && info->find("length")->i == 100);
    assert(info->find("name") && info->find("name")->list.size() == 1);
    // Erros: inteiro sem fechamento, string truncada, caractere inválido,
    // dict não fechado, profundidade excessiva.
    pos = 0; assert(!bencodeParse("i42", pos, b, err));
    pos = 0; assert(!bencodeParse("3:ab", pos, b, err));
    pos = 0; assert(!bencodeParse("xd", pos, b, err));
    pos = 0; assert(!bencodeParse("d3:cow", pos, b, err));
    std::string deep(70, 'l');
    deep += "i0e";
    deep += std::string(70, 'e');
    pos = 0; assert(!bencodeParse(deep, pos, b, err)); // kMaxDepth = 64
    puts("bencode ok");
}

static void testParseTorrent() {
    const std::string content = makeContent(5000);
    const uint32_t pl = 2048; // 3 peças: 2048 + 2048 + 904
    std::string hashes;
    for (size_t off = 0; off < content.size(); off += pl)
        hashes += sha1Raw(content.substr(off, std::min<size_t>(pl, content.size() - off)));
    const std::string info = "d" + beStr("name") + beStr("JogoTeste") +
                             beStr("piece length") + beInt(pl) +
                             beStr("pieces") + beStr(hashes) +
                             beStr("length") + beInt(5000) + "e";
    const std::string root = "d" + beStr("announce") + beStr("http://fake/announce") +
                             beStr("info") + info + "e";
    MetaInfo m;
    std::string err;
    assert(parseTorrentBytes(root, m, err));
    assert(m.name == "JogoTeste");
    assert(m.pieceLength == pl);
    assert(m.pieceHashes.size() == 3);
    assert(m.pieceHashes[0] == sha1Raw(content.substr(0, pl)));
    assert(m.totalSize == 5000);
    assert(!m.multiFile);
    assert(m.infoHashHex == sha1Hex(info));
    assert(m.announceList.size() == 1 && m.announceList[0] == "http://fake/announce");
    // announce-list (várias camadas) entra também
    const std::string annList = "ll" + beStr("http://a.example/announce") + "e" +
                                "l" + beStr("udp://b.example:6969/announce") + "e" + "e";
    const std::string root2 = "d" + beStr("announce-list") + annList + beStr("info") + info + "e";
    assert(parseTorrentBytes(root2, m, err));
    assert(m.announceList.size() == 2);
    assert(m.announceList[0] == "http://a.example/announce");
    assert(m.announceList[1] == "udp://b.example:6969/announce");
    // Erros: sem info; piece length inválido; contagem de peças incoerente.
    assert(!parseTorrentBytes("d8:announce22:http://fake/a/announcee", m, err)); // sem dict info
    const std::string badPl = "d4:infod4:name1:x12:piece lengthi0e6:pieces20:" +
                              std::string(20, '\0') + "6:lengthi1000ee";
    assert(!parseTorrentBytes(badPl, m, err));
    const std::string badCount = "d4:infod4:name1:x12:piece lengthi2048e6:pieces20:" +
                                 std::string(20, '\0') + "6:lengthi5000ee";
    assert(!parseTorrentBytes(badCount, m, err));
    puts("parse torrent ok");
}

static void testParseMultiFile() {
    const std::string content = makeContent(5000);
    const uint32_t pl = 2048;
    std::string hashes;
    for (size_t off = 0; off < content.size(); off += pl)
        hashes += sha1Raw(content.substr(off, std::min<size_t>(pl, content.size() - off)));
    const std::string files =
        "ld" + beStr("length") + beInt(3000) + beStr("path") + "l" + beStr("pasta") + beStr("a.bin") + "e" + "e" +
        "d" + beStr("length") + beInt(2000) + beStr("path") + "l" + beStr("b.bin") + "e" + "e" + "e";
    const std::string info = "d" + beStr("name") + beStr("MultiTeste") +
                             beStr("piece length") + beInt(pl) +
                             beStr("pieces") + beStr(hashes) +
                             beStr("files") + files + "e";
    MetaInfo m;
    std::string err;
    assert(parseTorrentBytes("d4:info" + info + "e", m, err));
    assert(m.multiFile);
    assert(m.totalSize == 5000);
    assert(m.filePaths.size() == 2);
    assert(m.filePaths[0] == "pasta/a.bin" && m.filePaths[1] == "b.bin");
    assert(m.fileSizes[0] == 3000 && m.fileSizes[1] == 2000);
    // Caminhos sanitizados: ".." e vazias somem.
    const std::string files2 =
        "ld" + beStr("length") + beInt(100) + beStr("path") + "l" + beStr("..") + beStr("a//b.bin") + "e" + "e" + "e";
    const std::string info2 = "d" + beStr("name") + beStr("Sanit") +
                              beStr("piece length") + beInt(100) +
                              beStr("pieces") + beStr(sha1Raw(std::string(100, 'x'))) +
                              beStr("files") + files2 + "e";
    assert(parseTorrentBytes("d4:info" + info2 + "e", m, err));
    assert(m.filePaths[0] == "a/b.bin");
    puts("parse multi-file ok");
}

static void testParseMagnet() {
    MetaInfo m;
    std::string err;
    const std::string hexHash = "0123456789abcdef0123456789abcdef01234567";
    assert(parseMagnet("magnet:?xt=urn:btih:" + hexHash +
                       "&dn=Teste%20Torrent&tr=http%3A%2F%2Ftracker.example%2Fannounce" +
                       "&tr=udp%3A%2F%2Fudp.example%3A6969", m, err));
    assert(m.infoHashHex == hexHash);
    assert(m.name == "Teste Torrent"); // %20 → espaço
    assert(m.announceList.size() == 2);
    assert(m.announceList[0] == "http://tracker.example/announce");
    assert(m.announceList[1] == "udp://udp.example:6969");
    assert(m.pieceLength == 0); // magnet puro: metadados vêm na troca BEP 9
    // "+" também vira espaço; hash em maiúsculas é normalizado
    assert(parseMagnet("magnet:?xt=urn:BTIH:" + hexHash + "&dn=Jogo+Teste", m, err));
    assert(m.infoHashHex == hexHash && m.name == "Jogo Teste");
    // base32 (32 chars) → mesmos 20 bytes
    const std::string raw = sha1Raw("base32-magnet");
    static const char* b32 = "ABCDEFGHIJKLMNOPQRSTUVWXYZ234567";
    std::string encoded;
    int bits = 0;
    uint32_t value = 0;
    for (unsigned char c : raw) {
        value = (value << 8) | c;
        bits += 8;
        while (bits >= 5) { encoded += b32[(value >> (bits - 5)) & 31]; bits -= 5; }
    }
    if (bits > 0) encoded += b32[(value << (5 - bits)) & 31];
    assert(encoded.size() == 32);
    assert(parseMagnet("magnet:?xt=urn:btih:" + encoded, m, err));
    assert(m.infoHashHex == sha1Hex("base32-magnet"));
    // Erros: sem xt; xt fora do padrão urn:btih.
    assert(!parseMagnet("magnet:?dn=semhash", m, err));
    assert(!parseMagnet("magnet:?xt=urn:hash:abc", m, err));
    assert(!parseMagnet("http://nao-e-magnet", m, err));
    puts("parse magnet ok");
}

static void testMessages() {
    const std::string hash20(20, '\xAB'), pid20(20, '\xCD');
    const auto hs = encodeHandshake(hash20, pid20);
    assert(hs.size() == 68);
    assert(hs[0] == 19);
    assert(std::string(hs.begin() + 1, hs.begin() + 20) == "BitTorrent protocol");
    assert(hs[25] & 0x10); // bit de extensão (BEP 10)
    assert(hs[27] & 0x01); // bit DHT (BEP 5)
    assert(std::string(hs.begin() + 28, hs.begin() + 48) == hash20);
    assert(std::string(hs.begin() + 48, hs.begin() + 68) == pid20);
    // request: id 6 (BEP 3), payload index/begin/length BE32
    const auto req = encodeRequest(7, 4096, 1024);
    size_t consumed;
    Message msg;
    std::string err;
    assert(decodeMessage(toStr(req), consumed, msg, err));
    assert(msg.id == 6 && msg.payload.size() == 12);
    assert(be32Of(msg.payload, 0) == 7 && be32Of(msg.payload, 4) == 4096 && be32Of(msg.payload, 8) == 1024);
    // have: id 4
    const auto hv = encodeHave(42);
    assert(decodeMessage(toStr(hv), consumed, msg, err));
    assert(msg.id == 4 && be32Of(msg.payload, 0) == 42);
    // interested: id 2, payload vazio
    const auto intr = encodeInterested();
    assert(decodeMessage(toStr(intr), consumed, msg, err));
    assert(msg.id == 2 && msg.payload.empty());
    // keepalive: len 0 → id 255
    const std::string ka(4, '\0');
    assert(decodeMessage(ka, consumed, msg, err));
    assert(msg.id == 255 && consumed == 4);
    // incompleta: menos de 4 bytes; header pedindo mais que o buffer
    const std::string inc(2, 'x');
    assert(!decodeMessage(inc, consumed, msg, err));
    assert(err == "incompleta" && consumed == 0);
    std::string partial;
    partial += char(0); partial += char(0); partial += char(0); partial += char(100);
    partial += "abc"; // len 100, só 3 bytes de payload
    assert(!decodeMessage(partial, consumed, msg, err) && err == "incompleta");
    // grande demais: len > 8 MiB
    std::string big;
    big += char(0); big += char(129); big += char(0); big += char(0); // 9 MiB
    assert(!decodeMessage(big, consumed, msg, err) && err == "mensagem grande demais");
    puts("messages ok");
}

static void testScheduler() {
    Scheduler s;
    s.setPieceCount(5);
    std::vector<bool> done(5, false);
    // Todas as Disponibilidades 0 → empate resolvido pela rotação do seed.
    assert(s.pickRarest(done, 0) == 0);
    assert(s.pickRarest(done, 2) == 2);
    s.addAvailability(2, 3);
    assert(s.pickRarest(done, 0) == 0);          // 0 continua a mais rara
    assert(s.pickRarest(done, 3) == 3);          // rotação a partir de 3: 3 tem 0 < 3
    s.addAvailability(0, 5); s.addAvailability(1, 5);
    s.addAvailability(3, 5); s.addAvailability(4, 5);
    assert(s.pickRarest(done, 0) == 2);          // só a peça 2 tem disponibilidade baixa
    done[2] = true;
    assert(s.pickRarest(done, 0) == 0);          // empate 5 → seed 0 → índice 0
    for (size_t di = 0; di < done.size(); ++di) done[di] = true;
    assert(s.pickRarest(done, 0) == -1);         // tudo completo
    // clamp: disponibilidade nunca negativa
    Scheduler s2;
    s2.setPieceCount(2);
    s2.addAvailability(0, -5);
    assert(s2.availability()[0] == 0);
    // tamanho divergente → -1
    assert(s2.pickRarest(std::vector<bool>(3, false), 0) == -1);
    assert(s2.pickRarest(std::vector<bool>(0, false), 0) == -1);
    puts("scheduler ok");
}

static void testMetadataExchange() {
    MetadataExchange ex;
    ex.setTotalSize(40000); // need = ceil(40000/16384) = 3
    assert(!ex.complete());
    assert(ex.nextRequest() == 0);
    ex.addPiece(0, std::string(MetadataExchange::kPieceLen, 'A'));
    assert(ex.nextRequest() == 1 && !ex.complete());
    ex.addPiece(2, std::string(MetadataExchange::kPieceLen, 'C')); // maior do que o resto: recusada
    assert(!ex.has(2));
    ex.addPiece(2, std::string(40000 - 2 * MetadataExchange::kPieceLen, 'C'));
    assert(ex.nextRequest() == 1); // peça 1 ainda falta
    ex.addPiece(1, std::string(MetadataExchange::kPieceLen, 'B'));
    assert(ex.complete());
    assert(ex.infoDict().size() == 40000);
    assert(ex.infoDict()[0] == 'A' && ex.infoDict()[16384] == 'B' && ex.infoDict()[32768] == 'C');
    // Sem total_size: fecha quando o acumulado é bencode válido.
    MetadataExchange ex2;
    ex2.addPiece(0, "d3:fooi42ee");
    assert(ex2.complete());
    assert(ex2.infoDict() == "d3:fooi42ee");
    // Codec: encodeRequest → id 20, sub-id, corpo bencode.
    const auto reqMsg = MetadataExchange::encodeRequest(1, 3);
    assert(reqMsg.size() > 5 && reqMsg[4] == 20);
    std::string body(reqMsg.begin() + 5, reqMsg.end());
    assert(body[0] == char(1)); // sub-id
    int msgType, piece;
    long total;
    std::string data, err;
    assert(MetadataExchange::decode(body.substr(1), msgType, piece, total, data, err));
    assert(msgType == 0 && piece == 3 && total == -1 && data.empty());
    // encodeData com total_size → decode round-trip.
    const auto dataMsg = MetadataExchange::encodeData(2, 5, "hello", 1234);
    std::string body2(dataMsg.begin() + 5, dataMsg.end());
    assert(body2[0] == char(2));
    assert(MetadataExchange::decode(body2.substr(1), msgType, piece, total, data, err));
    assert(msgType == 1 && piece == 5 && total == 1234 && data == "hello");
    // Extended handshake anuncia ut_metadata.
    const auto ext = MetadataExchange::encodeExtendedHandshake();
    assert(ext[4] == 20);
    std::string extBody(ext.begin() + 5, ext.end());
    assert(extBody[0] == char(0));
    size_t pos = 0;
    Bencode d;
    assert(bencodeParse(extBody.substr(1), pos, d, err));
    const Bencode* m = d.find("m");
    assert(m && m->find("ut_metadata") && m->find("ut_metadata")->i == 1);
    // Valores hostis: tamanho e índice fora do teto não alocam nada.
    MetadataExchange bad;
    bad.setTotalSize(2000000000L);
    assert(bad.totalSize() == -1);
    bad.addPiece(2000000, "x");
    bad.addPiece(0, std::string(20000, 'x'));
    assert(!bad.complete() && bad.nextRequest() == 0);
    puts("metadata exchange ok");
}

static void testDownloadSingleFile() {
    // Peças maiores que um bloco: o pedido tem de sair em partes de 16 KiB.
    Fixture f = fixture(300000, 65536);
    StrictPeer peer;
    peer.swarm = &f.swarm;
    peer.rechokeEvery = 5;
    const std::string dest = g_tmp + "/single.nsp";
    RecordingObs obs;
    Options opts = injected(dest, {&peer});
    std::string err;
    Failure why = Failure::Disk;
    opts.failure = &why;
    must(download(f.meta, opts, &obs, err), err + " / " + peer.why, "single");
    assert(err.empty() && why == Failure::None && peer.violations == 0);
    assert(slurp(dest) == f.swarm.content);
    assert(obs.saw(Phase::Downloading) && obs.seen.back().complete && obs.seen.back().phase == Phase::Complete);
    assert(obs.seen.back().doneBytes == 300000 && obs.seen.back().totalBytes == 300000);
    for (size_t i = 1; i < obs.seen.size(); ++i)
        assert(obs.seen[i].doneBytes >= obs.seen[i - 1].doneBytes); // sem corrupção, nunca recua
    // Arquivo já completo: confere por hash e termina sem pedir nada.
    peer.blocks = 0;
    RecordingObs again;
    must(download(f.meta, opts, &again, err), err, "single repetido");
    assert(peer.blocks == 0 && again.saw(Phase::Verifying) && slurp(dest) == f.swarm.content);
    // Arquivo com uma peça estragada: baixa só essa peça (4 blocos).
    {
        std::fstream patch(dest, std::ios::in | std::ios::out | std::ios::binary);
        patch.seekp(70000);
        patch.write("estragado", 9);
    }
    must(download(f.meta, opts, nullptr, err), err, "single retomado");
    assert(peer.blocks == 4 && slurp(dest) == f.swarm.content);
    // Cancelar em qualquer momento para a sessão sem erro de disco.
    for (int after : {0, 1, 3, 6}) {
        RecordingObs cancels;
        cancels.cancelAfter = after;
        Options c = injected(g_tmp + "/cancel" + std::to_string(after), {&peer});
        c.failure = &why;
        assert(!download(f.meta, c, &cancels, err));
        assert(err == "cancelado pelo usuário" && why == Failure::Cancelled);
    }
    puts("download single ok");
}

static void testDownloadMagnet() {
    // 3000 peças → metadados com mais de uma parte de 16 KiB.
    Fixture f = fixture(3000 * 1024, 1024);
    assert(f.swarm.metadata.size() > 3 * 16384 && f.magnet.pieceLength == 0);
    StrictPeer a, b;
    a.swarm = b.swarm = &f.swarm;
    a.serveMetadata = b.serveMetadata = true;
    const std::string dest = g_tmp + "/magnet.nsp";
    RecordingObs obs;
    Options opts = injected(dest, {&a, &b});
    MetaInfo resolved;
    opts.resolved = &resolved;
    std::string err;
    must(download(f.magnet, opts, &obs, err), err + " / " + a.why + b.why, "magnet");
    assert(a.violations == 0 && b.violations == 0 && a.metadataServed + b.metadataServed >= 4);
    assert(slurp(dest) == f.swarm.content);
    assert(resolved.name == "Jogo Teste [NSP]" && resolved.totalSize == f.swarm.content.size() && !resolved.multiFile);
    assert(obs.saw(Phase::Metadata) && obs.seen.back().seedsConnected >= 1);
    puts("download magnet ok");
}

static void testDownloadMultiFile() {
    const std::string files =
        "ld" + beStr("length") + beInt(3000) + beStr("path") + "l" + beStr("pasta") + beStr("a: 1?.bin") + "e" + "e" +
        "d" + beStr("length") + beInt(0) + beStr("path") + "l" + beStr("vazio.txt") + "e" + "e" +
        "d" + beStr("length") + beInt(2000) + beStr("path") + "l" + beStr("..") + beStr("b.bin") + "e" + "e" + "e";
    Fixture f = fixture(5000, 2048, files);
    StrictPeer peer;
    peer.swarm = &f.swarm;
    const std::string dir = g_tmp + "/multi";
    Options opts = injected(dir, {&peer});
    std::string err;
    must(download(f.meta, opts, nullptr, err), err, "multi-file");
    // Peças atravessam a fronteira dos arquivos; o microSD não aceita ':' e '?'.
    assert(slurp(dir + "/pasta/a_ 1_.bin") == f.swarm.content.substr(0, 3000));
    assert(slurp(dir + "/vazio.txt").empty());
    assert(slurp(dir + "/b.bin") == f.swarm.content.substr(3000, 2000)); // ".." não sai da pasta
    puts("download multi-file ok");
}

static void testDownloadCorruptPiece() {
    Fixture f = fixture(100000, 32768);
    StrictPeer once;
    once.swarm = &f.swarm;
    once.corrupt = 1;
    std::string err;
    Options opts = injected(g_tmp + "/corrupt.nsp", {&once});
    must(download(f.meta, opts, nullptr, err), err, "peça corrompida");
    assert(slurp(opts.destination) == f.swarm.content);
    // Quem só manda lixo é descartado e o bom termina o trabalho.
    StrictPeer bad, good;
    bad.swarm = good.swarm = &f.swarm;
    bad.corrupt = 1 << 30;
    Options two = injected(g_tmp + "/corrupt2.nsp", {&bad, &good});
    must(download(f.meta, two, nullptr, err), err, "peer corrompido");
    assert(slurp(two.destination) == f.swarm.content);
    // Só existe o peer ruim: vira erro, nunca laço infinito.
    StrictPeer alone;
    alone.swarm = &f.swarm;
    alone.corrupt = 1 << 30;
    Failure why = Failure::None;
    Options bound = injected(g_tmp + "/corrupt3.nsp", {&alone});
    bound.failure = &why;
    assert(!download(f.meta, bound, nullptr, err) && why == Failure::NoConnection && !err.empty());
    puts("download corrupt-piece ok");
}

// Peers parciais, que caem no meio e que nunca liberam: outro peer completa.
static void testDownloadSwarm() {
    Fixture f = fixture(40 * 32768, 32768);
    StrictPeer odd, even, quits, choker;
    for (StrictPeer* p : {&odd, &even, &quits, &choker}) p->swarm = &f.swarm;
    odd.have.assign(40, false);
    even.have.assign(40, false);
    for (int i = 0; i < 40; ++i) (i % 2 ? odd : even).have[size_t(i)] = true;
    quits.dropAfter = 7;
    choker.neverUnchoke = true;
    std::string err;
    Options opts = injected(g_tmp + "/swarm.nsp", {&odd, &even, &quits, &choker});
    opts.pieceMemory = 1; // memória mínima: uma peça por vez ainda conclui
    must(download(f.meta, opts, nullptr, err), err, "enxame");
    for (StrictPeer* p : {&odd, &even, &quits, &choker}) { if (p->violations) fprintf(stderr, "%s\n", p->why.c_str()); assert(!p->violations); }
    assert(slurp(opts.destination) == f.swarm.content);
    puts("download swarm ok");
}

// Dados hostis viram peer descartado ou erro com código: nada aborta.
static void testHostilePeers() {
    Fixture f = fixture(64 * 1024, 32768);
    std::string err;
    Failure why = Failure::None;
    const std::vector<std::string> attacks = {
        std::string("\xff\xff\xff\xff\x07", 5),                                   // mensagem de 4 GB
        std::string("\0\0\0\x05\x04\xff\xff\xff\xff", 9),                        // have de peça inexistente
        std::string("\0\0\0\x02\x04\x01", 6),                                    // have curto
        std::string("\0\0\0\x03\x07\x01\x02", 7),                                // piece sem cabeçalho
        StrictPeer::msg(5, std::string(4096, '\xff')),                           // bitfield maior que o torrente
        StrictPeer::msg(7, std::string("\0\0\0\x09\0\0\0\0", 8) + std::string(16384, 'x')), // bloco não pedido
        StrictPeer::msg(20, std::string(1, '\0') + "d1:md11:ut_metadatai999999999999ee13:metadata_sizei-5ee"),
        StrictPeer::msg(20, std::string(1, '\x01') + "d8:msg_typei1e5:piecei2147483647e10:total_sizei2147483647eeX"),
        StrictPeer::msg(20, std::string(1, '\0') + std::string(200000, 'l')),    // lista aninhada sem fim
        std::string(300, '\0'),                                                  // só keep-alives
    };
    for (size_t i = 0; i < attacks.size(); ++i)
        for (bool magnet : {false, true}) {
            StrictPeer evil, good;
            evil.swarm = good.swarm = &f.swarm;
            evil.injected = attacks[i];
            evil.silent = true;
            good.serveMetadata = true;
            Options o = injected(g_tmp + "/hostil" + std::to_string(i) + (magnet ? "m" : "t"), {&evil, &good});
            must(download(magnet ? f.magnet : f.meta, o, nullptr, err), err, "peer hostil");
            assert(slurp(o.destination) == f.swarm.content && good.violations == 0);
        }
    // Metadados com tamanho absurdo ou conteúdo trocado: erro, sem travar.
    StrictPeer liar;
    liar.swarm = &f.swarm;
    liar.serveMetadata = liar.hostileMetadata = true;
    Options o = injected(g_tmp + "/hostil-meta", {&liar});
    must(download(f.magnet, o, nullptr, err), err, "tamanho absurdo é ignorado"); // o total certo vem na peça
    Swarm forged = f.swarm;
    forged.metadata[forged.metadata.size() - 3] ^= 1;
    StrictPeer forger;
    forger.swarm = &forged;
    forger.serveMetadata = true;
    Options g = injected(g_tmp + "/hostil-hash", {&forger});
    g.failure = &why;
    assert(!download(f.magnet, g, nullptr, err) && why != Failure::None && !err.empty());
    struct stat st{};
    assert(stat(g.destination.c_str(), &st) != 0); // nada foi criado a partir de metadados falsos
    puts("peers hostis ok");
}

static void testFailures() {
    Fixture f = fixture(64 * 1024, 32768);
    std::string err;
    Failure why = Failure::None;
    auto expect = [&](const MetaInfo& m, Options o, Failure want) {
        o.failure = &why;
        err.clear();
        const bool ok = download(m, o, nullptr, err);
        if (ok || why != want || err.empty()) { fprintf(stderr, "esperava %s, veio %s: %s\n", failureCode(want), failureCode(why), err.c_str()); abort(); }
    };
    StrictPeer seed;
    seed.swarm = &f.swarm;
    Options base = injected(g_tmp + "/falha.nsp", {&seed});
    { Options o = base; o.announceFn = [](const MetaInfo&) { return std::vector<Peer>{}; }; expect(f.meta, o, Failure::NoPeers); }
    { Options o = base; o.peerFactory = [](const std::string&, unsigned, int, std::string& e) { e = "recusou"; return std::unique_ptr<PeerConn>(); }; expect(f.meta, o, Failure::NoConnection); }
    { MetaInfo m; expect(m, base, Failure::Invalid); }
    { MetaInfo m = f.meta; m.announceList.clear(); Options o = base; o.announceFn = nullptr; expect(m, o, Failure::Invalid); }
    { MetaInfo m = f.meta; m.announceList = {"wss://x", "lixo", "http://", "udp://"}; Options o = base; o.announceFn = nullptr; expect(m, o, Failure::NoPeers); }
    { Options o = base; o.destination = ""; expect(f.meta, o, Failure::Invalid); }
    { Options o = base; o.destination = "/proc/nao-existe/x.nsp"; expect(f.meta, o, Failure::Disk); }
    { StrictPeer choker; choker.swarm = &f.swarm; choker.neverUnchoke = true; Options o = injected(g_tmp + "/parado.nsp", {&choker}); o.stallMs = 1000; expect(f.meta, o, Failure::Stalled); }
    { StrictPeer mute; mute.swarm = &f.swarm; Options o = injected(g_tmp + "/sem-meta.nsp", {&mute}); o.stallMs = 1000; expect(f.magnet, o, Failure::Metadata); }
    { // Maior que o espaço livre do disco: recusa antes de criar o arquivo.
        MetaInfo m = f.meta;
        m.totalSize = uint64_t(1) << 43;
        Options o = base;
        o.destination = g_tmp + "/enorme.nsp";
        expect(m, o, Failure::Space);
        struct stat st{};
        assert(stat(o.destination.c_str(), &st) != 0);
    }
    { socketFailNext = 1; expect(f.meta, base, Failure::Network); socketFailNext = 0; }
    puts("falhas com código ok");
}

// Reproduz a queda do console: antes, a rede era desligada (socketExit) entre o
// connect() do peer e o primeiro envio. No libnx isso remove o dispositivo
// "soc:" e o próximo uso do socket lê um ponteiro nulo.
static void testTcpSessionKeepsNetworkUp() {
    Fixture f = fixture(3 * 1024 * 1024, 256 * 1024);
    for (bool magnet : {false, true}) {
        TcpSeeder one(f.swarm, true), two(f.swarm, true);
        socketInitCalls = 0;
        socketExitCalls = 0;
        Options o;
        o.destination = g_tmp + (magnet ? "/tcp-magnet.nsp" : "/tcp.nsp");
        o.announceRounds = 1;
        o.announceFn = [&](const MetaInfo&) {
            return std::vector<Peer>{{"127.0.0.1", one.port}, {"127.0.0.1", two.port}, {"127.0.0.1", 1}};
        };
        RecordingObs obs;
        std::string err;
        must(download(magnet ? f.magnet : f.meta, o, &obs, err), err, "tcp");
        assert(slurp(o.destination) == f.swarm.content);
        assert(socketInitCalls == 1);      // uma posse para a sessão inteira
        assert(obs.exitsDuring == 0);      // nenhum socketExit com peers abertos
        assert(socketExitCalls == 1);      // e a rede é devolvida no fim
        for (TcpSeeder* t : {&one, &two})
            for (auto& p : t->served) { if (p->violations) fprintf(stderr, "%s\n", p->why.c_str()); assert(!p->violations); }
    }
    puts("sessão tcp ok");
}

static void testLeases() {
    using namespace sfm::net;
    socketInitCalls = 0;
        socketExitCalls = 0;
    {
        Lease a(Client::Store), b(Client::Store); // loja: tela + capas
        assert(a.ok() && b.ok() && socketInitCalls == 1);
        { Lease c(Client::Torrent); assert(c.ok()); }
        assert(socketExitCalls == 0);
        std::string err;
        assert(acquire(Client::Drive, err));
        release(Client::Drive);
        assert(socketExitCalls == 0);
    }
    assert(socketInitCalls == 1 && socketExitCalls == 1);
    socketFailNext = 1;
    { Lease fail(Client::Torrent); assert(!fail.ok() && !fail.error().empty()); }
    socketFailNext = 0;
    assert(socketExitCalls == 1); // quem não conseguiu não devolve
    puts("posse de rede ok");
}

// ---- servidores locais de announce: HTTP cru + UDP ----
static void testAnnounceTrackers() {
    // HTTP: servidor em porta efêmera responde com peers compactos 127.8.9.10:6997
    int lfd = socket(AF_INET, SOCK_STREAM, 0);
    assert(lfd >= 0);
    struct sockaddr_in a {};
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    a.sin_port = 0;
    assert(bind(lfd, (sockaddr*)&a, sizeof a) == 0);
    assert(listen(lfd, 1) == 0);
    socklen_t alen = sizeof a;
    assert(getsockname(lfd, (sockaddr*)&a, &alen) == 0);
    const unsigned hport = ntohs(a.sin_port);
    std::string reqSeen;
    std::thread httpServer([lfd, &reqSeen] {
        int c = accept(lfd, nullptr, nullptr);
        if (c >= 0) {
            char buf[2048];
            const ssize_t n = read(c, buf, sizeof buf - 1);
            if (n > 0) { buf[n] = 0; reqSeen = buf; }
            const std::string body = "d5:peers6:" + std::string("\x7f\x08\x09\x0a\x1b\x55", 6) + "e";
            const std::string resp = "HTTP/1.1 200 OK\r\nContent-Length: " + std::to_string(body.size()) +
                                     "\r\n\r\n" + body;
            ssize_t off = 0;
            while (off < ssize_t(resp.size())) {
                const ssize_t w = write(c, resp.data() + off, resp.size() - off);
                if (w <= 0) break;
                off += w;
            }
            close(c);
        }
        close(lfd);
    });
    MetaInfo m;
    m.announceList = {"http://127.0.0.1:" + std::to_string(hport) + "/announce"};
    std::string err;
    auto peers = announceTrackers(m, "-SF0001-testpeer", 3000, err);
    httpServer.join();
    assert(err.empty());
    assert(peers.size() == 1);
    assert(peers[0].ip == "127.8.9.10" && peers[0].port == 6997);
    // A requisição saiu com os parâmetros de announce esperados.
    assert(reqSeen.find("GET /announce?") != std::string::npos);
    assert(reqSeen.find("info_hash=") != std::string::npos);
    assert(reqSeen.find("peer_id=") != std::string::npos);
    assert(reqSeen.find("compact=1") != std::string::npos);
    assert(reqSeen.find("HTTP/1.0\r\n") != std::string::npos);
    assert(reqSeen.find("left=16384&") != std::string::npos); // left=0 diria "sou seed" e esconderia os seeds
    // UDP: connect devolve connId 0x1122334455667788; announce devolve
    // peers compactos 127.8.9.11:7000 (a partir do byte 20, BEP 15).
    int ufd = socket(AF_INET, SOCK_DGRAM, 0);
    assert(ufd >= 0);
    struct sockaddr_in b {};
    b.sin_family = AF_INET;
    b.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    b.sin_port = 0;
    assert(bind(ufd, (sockaddr*)&b, sizeof b) == 0);
    socklen_t blen = sizeof b;
    assert(getsockname(ufd, (sockaddr*)&b, &blen) == 0);
    const unsigned uport = ntohs(b.sin_port);
    struct UdpSeen {
        uint8_t magic[8] = {};
        uint8_t action[4] = {};
        uint8_t announce[98] = {};
        ssize_t size = 0;
    } udpSeen;
    std::thread udpServer([ufd, &udpSeen] {
        uint8_t req[98];
        struct sockaddr_in from {};
        socklen_t fl = sizeof from;
        ssize_t n = recvfrom(ufd, req, sizeof req, 0, (sockaddr*)&from, &fl);
        if (n < 16) { close(ufd); return; }
        memcpy(udpSeen.magic, req, 8); // magic BE64 do connect
        uint8_t resp[16];
        memset(resp, 0, sizeof resp);
        memcpy(resp + 4, req + 12, 4); // ecoa o tid (connect: tid em 12..15)
        const uint64_t cid = 0x1122334455667788ULL;
        for (int i = 0; i < 8; ++i) resp[8 + i] = uint8_t(cid >> (56 - 8 * i));
        sendto(ufd, resp, 16, 0, (sockaddr*)&from, fl);
        n = recvfrom(ufd, req, sizeof req, 0, (sockaddr*)&from, &fl);
        if (n < 20) { close(ufd); return; }
        memcpy(udpSeen.action, req + 8, 4); // action announce (u32 em 8..11)
        memcpy(udpSeen.announce, req, 98);
        udpSeen.size = n;
        uint8_t r2[26];
        memset(r2, 0, sizeof r2);
        r2[3] = 1; // action announce na resposta (BE em 0..3)
        memcpy(r2 + 4, req + 12, 4); // ecoa o tid do announce (12..15)
        r2[11] = 60; r2[15] = 3; r2[19] = 9; // intervalo, leechers, seeders
        memcpy(r2 + 20, "\x7f\x08\x09\x0b\x1b\x58", 6); // 127.8.9.11:7000 (0x1b58)
        uint8_t stale[20];
        memcpy(stale, r2, 20);
        stale[7] ^= 1; // transação de outro pedido: tem de ser ignorada
        sendto(ufd, stale, 20, 0, (sockaddr*)&from, fl);
        sendto(ufd, r2, 26, 0, (sockaddr*)&from, fl);
        close(ufd);
    });
    MetaInfo m2;
    m2.infoHashHex = std::string(40, 'a');
    m2.announceList = {"udp://127.0.0.1:" + std::to_string(uport)};
    err.clear();
    AnnounceResult udp;
    assert(announceTracker(m2.announceList[0], m2, "-SF0001-testpeer1234", 3000, udp, err));
    auto& peers2 = udp.peers;
    assert(udp.seeds == 9 && udp.leechers == 3);
    udpServer.join();
    if (!(err.empty() && peers2.size() == 1 &&
          peers2[0].ip == "127.8.9.11" && peers2[0].port == 7000)) {
        fprintf(stderr, "UDP FALHOU: err=%s peers=%zu", err.c_str(), peers2.size());
        for (const auto& pp : peers2) fprintf(stderr, " [%s:%u]", pp.ip.c_str(), pp.port);
        fprintf(stderr, " magic=%02x%02x%02x%02x%02x%02x%02x%02x action=%02x%02x%02x%02x\n",
                udpSeen.magic[0], udpSeen.magic[1], udpSeen.magic[2], udpSeen.magic[3],
                udpSeen.magic[4], udpSeen.magic[5], udpSeen.magic[6], udpSeen.magic[7],
                udpSeen.action[0], udpSeen.action[1], udpSeen.action[2], udpSeen.action[3]);
        assert(false);
    }
    // O connect saiu com o magic 0x41727101980 (BE64, BEP 15) e o announce com action=1.
    static const uint8_t kMagic[8] = {0x00, 0x00, 0x04, 0x17, 0x27, 0x10, 0x19, 0x80};
    for (int i = 0; i < 8; ++i) assert(udpSeen.magic[i] == kMagic[i]);
    assert(udpSeen.action[0] == 0 && udpSeen.action[1] == 0 &&
           udpSeen.action[2] == 0 && udpSeen.action[3] == 1);
    // Campos do announce nas posições do BEP 15.
    const uint8_t* q = udpSeen.announce;
    auto at = [&](int i) { return (uint32_t(q[i]) << 24) | (uint32_t(q[i + 1]) << 16) | (uint32_t(q[i + 2]) << 8) | q[i + 3]; };
    assert(udpSeen.size == 98 && at(0) == 0x11223344 && q[16] == 0xaa && q[35] == 0xaa && q[36] == '-');
    assert(at(60) == 0 && at(68) == 16384 && at(76) == 0 && at(80) == 2 && at(92) == 100 && (q[96] << 8 | q[97]) == 6881);
    // Corpo HTTP: contagens, lista de dicionários e recusa explícita.
    AnnounceResult r;
    assert(parseAnnounceBody("d8:completei12e10:incompletei4e5:peersld2:ip9:10.0.0.254:porti51413eed2:ip4:lixo4:porti1eeee", r, err));
    assert(r.seeds == 12 && r.leechers == 4 && r.peers.size() == 1 && r.peers[0].ip == "10.0.0.25" && r.peers[0].port == 51413);
    err.clear();
    assert(!parseAnnounceBody("d14:failure reason12:unregisterede", r, err) && err.find("unregistered") != std::string::npos);
    assert(!parseAnnounceBody("<html>", r, err));
    puts("announce trackers ok");
}

int main() {
    setvbuf(stdout, nullptr, _IOLBF, 0);
    char pattern[] = "/tmp/sfm-torrent-XXXXXX";
    assert(mkdtemp(pattern));
    g_tmp = pattern;
    testSha1();
    testBencode();
    testParseTorrent();
    testParseMultiFile();
    testParseMagnet();
    testMessages();
    testScheduler();
    testMetadataExchange();
    testAnnounceTrackers();
    testDownloadSingleFile();
    testDownloadMagnet();
    testDownloadMultiFile();
    testDownloadCorruptPiece();
    testDownloadSwarm();
    testHostilePeers();
    testFailures();
    testTcpSessionKeepsNetworkUp();
    testLeases();
    assert(system(("rm -rf '" + g_tmp + "'").c_str()) == 0);
    puts("torrent host tests OK");
    return 0;
}