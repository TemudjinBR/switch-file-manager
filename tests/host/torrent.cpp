// Testes de host do cliente BitTorrent do SFM (ver include/network/torrent.h).
// Cobre a lógica pura (sha1, bencode, parsers, codec, agendador, BEP 9) e a
// sessão download() de ponta a ponta com peers falsos injetados (sem rede).
#include "network/torrent.h"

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
static std::string hexToRaw(const std::string& hex40) {
    std::string raw(20, '\0');
    auto nib = [](char c) { return c >= '0' && c <= '9' ? c - '0' : ((c | 32) - 'a' + 10); };
    for (int i = 0; i < 20; ++i) raw[i] = char(nib(hex40[2 * i]) * 16 + nib(hex40[2 * i + 1]));
    return raw;
}
// Lê um arquivo inteiro; aborta se não existir (fixtures de teste).
static std::string slurp(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    assert(f.is_open());
    return std::string((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
}

// ---- peer falso: responde handshake/bitfield/request/piece/ut_metadata ----
struct FakePeer : PeerConn {
    std::string content;       // conteúdo completo do torrent
    uint32_t pieceLength = 0;
    std::string infoHash20;    // hash cru para responder ao handshake
    std::string metadata;      // dict info bencode (caso magnet/BEP 9)
    bool serveMetadata = false;
    int corruptFirst = 0;      // corrompe as primeiras respostas da peça 0

    std::string pending;       // bytes enviados ainda não interpretados
    std::vector<std::string> outQ; // respostas prontas para recv()
    bool handshaked = false;
    bool closedFlag = false;

    bool send(const std::string& bytes) override {
        pending += bytes;
        if (!handshaked) {
            if (pending.size() >= 68 && pending[0] == 19 &&
                pending.compare(1, 19, "BitTorrent protocol", 19) == 0) {
                std::string hs(68, '\0');
                hs[0] = 19;
                memcpy(&hs[1], "BitTorrent protocol", 19);
                hs[25] = 0x10; // BEP 10
                hs[27] = 0x01; // BEP 5
                if (infoHash20.size() == 20) memcpy(&hs[28], infoHash20.data(), 20);
                // 19 chars + NUL = exatamente 20 bytes (memcpy sem overread)
                const char* pid = "-FK0001-fakepeer000";
                memcpy(&hs[48], pid, 20);
                outQ.push_back(hs);
                handshaked = true;
                pending.erase(0, 68);
            }
            return true;
        }
        for (;;) {
            size_t consumed = 0;
            Message msg;
            std::string err;
            if (!decodeMessage(pending, consumed, msg, err)) {
                if (err != "incompleta") pending.clear();
                break;
            }
            pending.erase(0, consumed);
            react(msg);
        }
        return true;
    }
    void react(const Message& msg) {
        if (msg.id == 2) { // interested → bitfield com todas as peças
            const size_t np = (content.size() + pieceLength - 1) / pieceLength;
            std::string bf((np + 7) / 8, '\0');
            for (size_t i = 0; i < np; ++i) bf[i / 8] |= char(1 << (7 - i % 8));
            outQ.push_back(toStr(encodeMessage(4, bf)));
        } else if (msg.id == 13 && msg.payload.size() >= 12) { // request
            const uint32_t index = be32Of(msg.payload, 0);
            const uint32_t begin = be32Of(msg.payload, 4);
            const uint32_t length = be32Of(msg.payload, 8);
            std::string block = content.substr(size_t(index) * pieceLength + begin, length);
            if (corruptFirst > 0 && index == 0 && !block.empty()) {
                --corruptFirst;
                block[0] = char(uint8_t(block[0]) ^ 0xFF); // dado corrompido de propósito
            }
            std::string pl;
            pl += char(index >> 24); pl += char(index >> 16); pl += char(index >> 8); pl += char(index);
            pl += char(begin >> 24); pl += char(begin >> 16); pl += char(begin >> 8); pl += char(begin);
            pl += block;
            outQ.push_back(toStr(encodeMessage(17, pl)));
        } else if (msg.id == 20 && msg.payload.size() >= 1) { // extended
            const int sub = uint8_t(msg.payload[0]);
            const std::string body = msg.payload.substr(1);
            if (sub == 0) {
                // Extended handshake: anuncia ut_metadata e (se magnet) metadata_size.
                // {"m":{"ut_metadata":1}} — "i1e" fecha o inteiro e o primeiro
                // "e" fecha o dict interno; metadata_size entra no dict externo.
                std::string ext = "d1:md11:ut_metadatai1ee";
                if (serveMetadata && !metadata.empty())
                    ext += "13:metadata_sizei" + std::to_string(metadata.size()) + "ee";
                else
                    ext += "e"; // fecha o dict externo
                std::string pl;
                pl += char(0);
                pl += ext;
                outQ.push_back(toStr(encodeMessage(20, pl)));
            } else if (serveMetadata && sub == 1) {
                int msgType = 0, piece = 0;
                long total = 0;
                std::string data, err;
                if (MetadataExchange::decode(body, msgType, piece, total, data, err) &&
                    msgType == 0 && piece >= 0) {
                    const size_t plen = MetadataExchange::kPieceLen;
                    const std::string mdPiece = metadata.substr(size_t(piece) * plen, plen);
                    outQ.push_back(toStr(MetadataExchange::encodeData(1, piece, mdPiece, long(metadata.size()))));
                }
            }
        }
    }
    bool recv(std::string& out, int) override {
        if (closedFlag || outQ.empty()) return false; // sem dados = timeout
        out += outQ.front();
        outQ.erase(outQ.begin());
        return true;
    }
    void close() override { closedFlag = true; }
};

// Observer que grava os statuses vistos pela UI.
struct RecordingObs : Observer {
    std::vector<Status> seen;
    int cancelAfter = -1; // update nº N devolve false (cancela)
    bool update(const Status& s) override {
        seen.push_back(s);
        return cancelAfter < 0 || seen.size() <= size_t(cancelAfter);
    }
};

static Options baseOpts(const std::string& dest, FakePeer* peer) {
    Options opts;
    opts.destination = dest;
    opts.maxPeers = 4;
    opts.timeoutMs = 3000;
    opts.announceFn = [](const MetaInfo&) { return std::vector<Peer>{Peer{"127.0.0.1", 6881}}; };
    opts.peerFactory = [peer](const std::string&, unsigned, int, std::string&) -> std::unique_ptr<PeerConn> {
        return std::unique_ptr<PeerConn>(new FakePeer(*peer)); // cópia: cada sessão tem a sua
    };
    return opts;
}

// ---------------------------------------------------------------- testes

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
    int value = 0;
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
    // request: id 13, payload index/begin/length BE32
    const auto req = encodeRequest(7, 4096, 1024);
    size_t consumed;
    Message msg;
    std::string err;
    assert(decodeMessage(toStr(req), consumed, msg, err));
    assert(msg.id == 13 && msg.payload.size() == 12);
    assert(be32Of(msg.payload, 0) == 7 && be32Of(msg.payload, 4) == 4096 && be32Of(msg.payload, 8) == 1024);
    // have: id 5
    const auto hv = encodeHave(42);
    assert(decodeMessage(toStr(hv), consumed, msg, err));
    assert(msg.id == 5 && be32Of(msg.payload, 0) == 42);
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
    ex.addPiece(2, std::string(MetadataExchange::kPieceLen, 'C'));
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
    puts("metadata exchange ok");
}

static void testDownloadSingleFile() {
    const std::string content = makeContent(5000);
    const uint32_t pl = 2048;
    std::string hashes;
    for (size_t off = 0; off < content.size(); off += pl)
        hashes += sha1Raw(content.substr(off, std::min<size_t>(pl, content.size() - off)));
    const std::string info = "d" + beStr("name") + beStr("JogoTeste") +
                             beStr("piece length") + beInt(pl) +
                             beStr("pieces") + beStr(hashes) +
                             beStr("length") + beInt(5000) + "e";
    MetaInfo m;
    std::string err;
    assert(parseTorrentBytes("d8:announce20:http://fake/announce4:info" + info + "e", m, err));

    FakePeer peer;
    peer.content = content;
    peer.pieceLength = pl;
    peer.infoHash20 = hexToRaw(m.infoHashHex);
    const std::string dest = "/tmp/sfm-torrent-test-single.bin";
    ::remove(dest.c_str());
    RecordingObs obs;
    Options opts = baseOpts(dest, &peer);
    if (!download(m, opts, &obs, err)) {
        fprintf(stderr, "FALHOU download single-file: %s\n", err.c_str());
        assert(false);
    }
    assert(err.empty());
    assert(slurp(dest) == content);
    // Statuses: viu as fases e terminou completo com os bytes certos.
    bool sawDownloadPhase = false, sawComplete = false;
    for (const Status& s : obs.seen) {
        if (s.phase == "download") sawDownloadPhase = true;
        if (s.complete) { sawComplete = true; assert(s.doneBytes == 5000 && s.totalBytes == 5000); }
    }
    assert(sawDownloadPhase && sawComplete);
    // Segunda execução sobre o arquivo existente (caminho EEXIST → open O_RDWR).
    assert(download(m, opts, &obs, err));
    assert(slurp(dest) == content);
    // Cancelamento: observer devolve false → sessão para com erro de cancelamento.
    RecordingObs cancels;
    cancels.cancelAfter = 1; // cancela no segundo update
    Options opts2 = baseOpts("/tmp/sfm-torrent-test-cancel.bin", &peer);
    ::remove("/tmp/sfm-torrent-test-cancel.bin");
    assert(!download(m, opts2, &cancels, err));
    assert(err == "cancelado pelo usuário");
    puts("download single ok");
}

static void testDownloadMagnet() {
    const std::string content = makeContent(9000);
    const uint32_t pl = 4096; // 3 peças: 4096+4096+808
    std::string hashes;
    for (size_t off = 0; off < content.size(); off += pl)
        hashes += sha1Raw(content.substr(off, std::min<size_t>(pl, content.size() - off)));
    const std::string info = "d" + beStr("name") + beStr("MagnetTeste") +
                             beStr("piece length") + beInt(pl) +
                             beStr("pieces") + beStr(hashes) +
                             beStr("length") + beInt(9000) + "e";
    const std::string magnet = "magnet:?xt=urn:btih:" + sha1Hex(info) +
                               "&dn=MagnetTeste&tr=http://fake/announce";
    MetaInfo m;
    std::string err;
    assert(parseMagnet(magnet, m, err));
    assert(m.pieceLength == 0); // magnet puro: a sessão busca metadados (BEP 9)

    FakePeer peer;
    peer.content = content;
    peer.pieceLength = pl;
    peer.infoHash20 = hexToRaw(sha1Hex(info));
    peer.serveMetadata = true;
    peer.metadata = info;
    const std::string dest = "/tmp/sfm-torrent-test-magnet.bin";
    ::remove(dest.c_str());
    RecordingObs obs;
    Options opts = baseOpts(dest, &peer);
    MetaInfo resolved;
    opts.resolved = &resolved;
    if (!download(m, opts, &obs, err)) {
        fprintf(stderr, "FALHOU download magnet: %s\n", err.c_str());
        assert(false);
    }
    assert(slurp(dest) == content);
    assert(resolved.name == "MagnetTeste" && resolved.totalSize == 9000 && !resolved.multiFile);
    // Viu a fase de metadados antes do download.
    bool sawMetadata = false;
    for (const Status& s : obs.seen)
        if (s.phase == "metadados") sawMetadata = true;
    assert(sawMetadata);
    puts("download magnet ok");
}

static void testDownloadMultiFile() {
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
    assert(parseTorrentBytes("d8:announce20:http://fake/announce4:info" + info + "e", m, err));

    FakePeer peer;
    peer.content = content;
    peer.pieceLength = pl;
    peer.infoHash20 = hexToRaw(m.infoHashHex);
    const std::string dir = "/tmp/sfm-torrent-test-multi";
    std::string rm = "rm -rf '" + dir + "' && mkdir -p '" + dir + "'";
    assert(system(rm.c_str()) == 0);
    RecordingObs obs;
    Options opts = baseOpts(dir, &peer);
    if (!download(m, opts, &obs, err)) {
        fprintf(stderr, "FALHOU download multi-file: %s\n", err.c_str());
        assert(false);
    }
    // Peças atravessam a fronteira dos arquivos (a.bin 0-3000, b.bin 3000-5000).
    assert(slurp(dir + "/pasta/a.bin") == content.substr(0, 3000));
    assert(slurp(dir + "/b.bin") == content.substr(3000, 2000));
    puts("download multi-file ok");
}

static void testDownloadCorruptPiece() {
    const std::string content = makeContent(4096);
    const uint32_t pl = 2048; // 2 peças
    std::string hashes;
    for (size_t off = 0; off < content.size(); off += pl)
        hashes += sha1Raw(content.substr(off, std::min<size_t>(pl, content.size() - off)));
    const std::string info = "d" + beStr("name") + beStr("CorruptTeste") +
                             beStr("piece length") + beInt(pl) +
                             beStr("pieces") + beStr(hashes) +
                             beStr("length") + beInt(4096) + "e";
    MetaInfo m;
    std::string err;
    assert(parseTorrentBytes("d8:announce20:http://fake/announce4:info" + info + "e", m, err));

    FakePeer peer;
    peer.content = content;
    peer.pieceLength = pl;
    peer.infoHash20 = hexToRaw(m.infoHashHex);
    peer.corruptFirst = 1; // primeira resposta da peça 0 vem com sha1 errado
    const std::string dest = "/tmp/sfm-torrent-test-corrupt.bin";
    ::remove(dest.c_str());
    RecordingObs obs;
    Options opts = baseOpts(dest, &peer);
    assert(download(m, opts, &obs, err)); // re-pedido completa a peça
    assert(slurp(dest) == content);
    puts("download corrupt-piece ok");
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
    // UDP: connect devolve connId 0x1122334455667788; announce devolve
    // peers compactos 127.8.9.11:7000 (a partir do offset 8).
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
        uint8_t r2[20];
        memset(r2, 0, sizeof r2);
        r2[3] = 1; // action announce na resposta (BE em 0..3)
        memcpy(r2 + 4, req + 12, 4); // ecoa o tid do announce (12..15)
        memcpy(r2 + 8, "\x7f\x08\x09\x0b\x1b\x58", 6); // 127.8.9.11:7000 (0x1b58)
        sendto(ufd, r2, 14, 0, (sockaddr*)&from, fl);
        close(ufd);
    });
    MetaInfo m2;
    m2.announceList = {"udp://127.0.0.1:" + std::to_string(uport)};
    err.clear();
    auto peers2 = announceTrackers(m2, "-SF0001-testpeer", 3000, err);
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
    // O connect saiu com o magic 0x4172710198 (BE64) e o announce com action=1.
    static const uint8_t kMagic[8] = {0x00, 0x00, 0x00, 0x41, 0x72, 0x71, 0x01, 0x98};
    for (int i = 0; i < 8; ++i) assert(udpSeen.magic[i] == kMagic[i]);
    assert(udpSeen.action[0] == 0 && udpSeen.action[1] == 0 &&
           udpSeen.action[2] == 0 && udpSeen.action[3] == 1);
    puts("announce trackers ok");
}

int main() {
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
    puts("torrent host tests OK");
    return 0;
}