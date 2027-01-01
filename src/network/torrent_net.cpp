// Switch File Manager — sessão de rede do cliente BitTorrent (ver torrent.h).
// Single-threaded e cooperativa (mesmo padrão do gd::downloads): round-robin
// de peers com recv por prazo, arquivos grandes via storage/big_file e
// progresso/cancelamento pelo Observer — a UI pumpa com tickProgress().
#include "network/torrent.h"

#include "network/socket_runtime.h"
#include "storage/big_file.h"

#include <arpa/inet.h>
#include <cerrno>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>

#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <tuple>

namespace sfm::net::torrent {

namespace {

uint64_t nowMs() {
    timespec ts {};
    clock_gettime(CLOCK_MONOTONIC, &ts);
    // uint64 sem wrap: a subtração de prazos nunca estoura (o "% 100000"
    // antigo voltava a zero a cada ~27.8 h e podia falsificar estagnação).
    return uint64_t(ts.tv_sec) * 1000 + uint64_t(ts.tv_nsec / 1000000);
}

std::string makePeerId(const std::string& prefix) {
    std::string id = prefix.size() >= 8 ? prefix.substr(0, 8) : prefix;
    while (id.size() < 8) id += '0';
    static bool seeded = false;
    if (!seeded) { std::srand(unsigned(std::time(nullptr))); seeded = true; }
    static const char* alpha = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    for (size_t i = id.size(); i < 20; ++i) id += alpha[std::rand() % 62];
    return id;
}

// Primeiros bytes de um buffer em hex (minúsculo) — diagnóstico de estouro.
std::string hexHead(const std::string& s, size_t maxBytes) {
    static const char* H = "0123456789abcdef";
    std::string out;
    for (size_t i = 0; i < s.size() && i < maxBytes; ++i) {
        out += H[(uint8_t(s[i]) >> 4) & 15];
        out += H[uint8_t(s[i]) & 15];
    }
    if (s.size() > maxBytes) out += "..";
    return out;
}

// Resolve host (IP literal ou nome) → sockaddr_in; getaddrinfo é o padrão
// já usado em gdrive.cpp/update_http.cpp (provado no build do NRO).
bool resolveHost(const std::string& host, unsigned port, struct sockaddr_in& addr) {
    addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(uint16_t(port));
    const uint32_t literal = inet_addr(host.c_str());
    if (literal != INADDR_NONE) { addr.sin_addr.s_addr = literal; return true; }
    struct addrinfo hints {};
    hints.ai_family = AF_INET;
    hints.ai_socktype = 0;
    struct addrinfo* res = nullptr;
    const std::string portS = std::to_string(port);
    if (getaddrinfo(host.c_str(), portS.c_str(), &hints, &res) != 0 || !res) return false;
    addr = *reinterpret_cast<struct sockaddr_in*>(res->ai_addr);
    freeaddrinfo(res);
    return true;
}

std::string urlEncodeBytes(const std::string& raw) {
    static const char* hex = "0123456789ABCDEF";
    std::string out;
    out.reserve(raw.size() * 3);
    for (unsigned char c : raw) {
        out += '%';
        out += hex[c >> 4];
        out += hex[c & 15];
    }
    return out;
}

std::string infoHashFromHex(const std::string& hex40) {
    std::string raw(20, '\0');
    auto nib = [](char c) { return c >= '0' && c <= '9' ? c - '0' : ((c | 32) - 'a' + 10); };
    for (int i = 0; i < 20 && 2 * i + 1 < int(hex40.size()); ++i)
        raw[i] = char(nib(hex40[2 * i]) * 16 + nib(hex40[2 * i + 1]));
    return raw;
}

// ---- peer TCP concreto ----
class TcpPeer final : public PeerConn {
public:
    explicit TcpPeer(int fd) : fd_(fd) {}
    // Destrutor fecha o socket: peers são descartados em reconexões,
    // cancelamentos e erros sem chamar close() explicitamente.
    ~TcpPeer() override { close(); }
    bool send(const std::string& bytes) override {
        size_t off = 0;
        while (off < bytes.size()) {
            const ssize_t n = write(fd_, bytes.data() + off, bytes.size() - off);
            if (n <= 0) {
                if (n < 0 && (errno == EINTR || errno == EAGAIN)) continue;
                return false;
            }
            off += size_t(n);
        }
        return true;
    }
    bool recv(std::string& out, int timeoutMs) override {
        fd_set rf;
        FD_ZERO(&rf);
        FD_SET(fd_, &rf);
        timeval tv {timeoutMs / 1000, (timeoutMs % 1000) * 1000};
        const int r = select(fd_ + 1, &rf, nullptr, nullptr, &tv);
        if (r <= 0) return false; // timeout: a sessão segue o round-robin
        char chunk[8192];
        const ssize_t n = read(fd_, chunk, sizeof chunk);
        if (n <= 0) return false;
        out.append(chunk, size_t(n));
        return true;
    }
    void close() override { if (fd_ >= 0) { ::close(fd_); fd_ = -1; } }

private:
    int fd_ = -1;
};

// ---- announce HTTP via sockets BSD (sem libcurl: os testes de host não
// dependem de cabeçalhos de desenvolvimento; redirects 301/302 não são
// seguidos nesta v1 — announce de tracker raramente redireciona) ----
bool httpAnnounce(const std::string& url, const std::string& infoHash20,
                  const std::string& peerId, uint64_t left, int timeoutMs,
                  std::vector<Peer>& out, std::string& err) {
    // url: http://host[:port]/path[?query]
    const std::string rest = url.compare(0, 7, "http://") == 0 ? url.substr(7) : url;
    const size_t slash = rest.find('/');
    const std::string hostPort = slash == std::string::npos ? rest : rest.substr(0, slash);
    std::string host = hostPort, portS = "80";
    const size_t colon = hostPort.find(':');
    if (colon != std::string::npos) { host = hostPort.substr(0, colon); portS = hostPort.substr(colon + 1); }
    const unsigned port = unsigned(atoi(portS.c_str()));
    if (host.empty() || port == 0) { err = "tracker http: URL inválida"; return false; }
    struct sockaddr_in addr {};
    if (!resolveHost(host, port, addr)) { err = "tracker http: DNS falhou para " + host; return false; }
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) { err = strerror(errno); return false; }
    fcntl(fd, F_SETFL, O_NONBLOCK);
    if (connect(fd, (sockaddr*)&addr, sizeof addr) < 0 && errno != EINPROGRESS) {
        err = "tracker http: connect falhou";
        close(fd);
        return false;
    }
    {
        fd_set wf;
        FD_ZERO(&wf);
        FD_SET(fd, &wf);
        timeval tv {timeoutMs / 1000, (timeoutMs % 1000) * 1000};
        if (select(fd + 1, nullptr, &wf, nullptr, &tv) <= 0) {
            err = "tracker http: connect timeout";
            close(fd);
            return false;
        }
    }
    fcntl(fd, F_SETFL, 0);
    // Caminho da requisição = path do URL + parâmetros de announce.
    std::string reqPath = slash == std::string::npos ? "/" : rest.substr(slash);
    if (url.find("info_hash=") == std::string::npos) {
        reqPath += (reqPath.find('?') == std::string::npos) ? '?' : '&';
        reqPath += "info_hash=" + urlEncodeBytes(infoHash20) +
                   "&peer_id=" + urlEncodeBytes(peerId) +
                   "&port=6881&uploaded=0&downloaded=0&left=" + std::to_string(left) +
                   "&compact=1&numwant=50";
    }
    const std::string hostHeader = port == 80 ? host : host + ":" + portS;
    const std::string req = "GET " + reqPath + " HTTP/1.1\r\nHost: " + hostHeader +
                            "\r\nUser-Agent: SwitchFileManager/1.0\r\nAccept: */*\r\n"
                            "Connection: close\r\n\r\n";
    if (write(fd, req.data(), req.size()) != ssize_t(req.size())) {
        err = "tracker http: write falhou";
        close(fd);
        return false;
    }
    std::string body;
    char chunk[4096];
    for (;;) {
        fd_set rf;
        FD_ZERO(&rf);
        FD_SET(fd, &rf);
        timeval tv {timeoutMs / 1000, (timeoutMs % 1000) * 1000};
        const int r = select(fd + 1, &rf, nullptr, nullptr, &tv);
        if (r < 0) { err = "tracker http: select falhou"; close(fd); return false; }
        if (r == 0) { err = "tracker http: timeout lendo resposta"; close(fd); return false; }
        const ssize_t n = read(fd, chunk, sizeof chunk);
        if (n <= 0) break;
        body.append(chunk, size_t(n));
        if (body.size() > (16u << 20)) { err = "tracker http: resposta grande demais"; close(fd); return false; }
    }
    close(fd);
    // Separa cabeçalhos do corpo.
    const size_t hdrEnd = body.find("\r\n\r\n");
    if (hdrEnd == std::string::npos) { err = "tracker http: resposta sem cabeçalhos"; return false; }
    const std::string headers = body.substr(0, hdrEnd);
    body = body.substr(hdrEnd + 4);
    if (headers.find(" 200") == std::string::npos) {
        err = "tracker http: HTTP inesperado (" + headers.substr(0, 40) + ")";
        return false;
    }
    size_t pos = 0;
    Bencode root;
    if (!bencodeParse(body, pos, root, err)) return false;
    if (const Bencode* fail = root.find("failure reason")) {
        err = "tracker: " + (fail->kind == Bencode::Kind::Str ? fail->s : std::string("falha"));
        return false;
    }
    const Bencode* peers = root.find("peers");
    if (!peers) return true; // announce válido sem peers (ainda)
    if (peers->kind == Bencode::Kind::Str) {
        for (size_t i = 0; i + 6 <= peers->s.size(); i += 6) {
            char ip[16];
            snprintf(ip, sizeof ip, "%u.%u.%u.%u",
                     uint8_t(peers->s[i]), uint8_t(peers->s[i + 1]),
                     uint8_t(peers->s[i + 2]), uint8_t(peers->s[i + 3]));
            const unsigned port = uint16_t((uint8_t(peers->s[i + 4]) << 8) | uint8_t(peers->s[i + 5]));
            if (port) out.push_back({ip, port});
        }
    } else if (peers->kind == Bencode::Kind::List) {
        for (const Bencode& p : peers->list) {
            const Bencode* ip = p.find("ip");
            const Bencode* port = p.find("port");
            if (ip && ip->kind == Bencode::Kind::Str && port && port->kind == Bencode::Kind::Int && port->i > 0)
                out.push_back({ip->s, uint16_t(port->i)});
        }
    }
    return true;
}

// ---- announce UDP tracker (connect + announce, peers compactos) ----
bool udpAnnounce(const std::string& url, const std::string& infoHash20,
                 const std::string& peerId, uint64_t left, int timeoutMs,
                 std::vector<Peer>& out, std::string& err) {
    // udp://host:port/announce
    std::string hostPort = url.substr(6);
    const size_t slash = hostPort.find('/');
    if (slash != std::string::npos) hostPort = hostPort.substr(0, slash);
    std::string portS = "6969";
    const size_t colon = hostPort.find(':');
    if (colon != std::string::npos) { portS = hostPort.substr(colon + 1); hostPort = hostPort.substr(0, colon); }
    struct sockaddr_in addr {};
    if (!resolveHost(hostPort, unsigned(atoi(portS.c_str())), addr)) { err = "tracker udp: DNS falhou para " + hostPort; return false; }
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) { err = strerror(errno); return false; }
    timeval tv {timeoutMs / 1000, (timeoutMs % 1000) * 1000};
    setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, (const char*)&tv, sizeof tv);
    const uint32_t tid = uint32_t(std::rand()) ^ uint32_t(std::time(nullptr));
    auto put32 = [&](uint8_t* p, uint32_t v) {
        p[0] = uint8_t(v >> 24); p[1] = uint8_t(v >> 16); p[2] = uint8_t(v >> 8); p[3] = uint8_t(v);
    };
    auto put64 = [&](uint8_t* p, uint64_t v) {
        for (int i = 0; i < 8; ++i) p[i] = uint8_t(v >> (56 - 8 * i));
    };
    bool ok = true;
    // connect: magic(8) action=0(8) tid(4)
    uint64_t connId = 0;
    {
        uint8_t pkt[16];
        put64(pkt, 0x4172710198ULL);
        put64(pkt + 8, 0);
        put32(pkt + 12, tid);
        if (sendto(fd, pkt, 16, 0, (sockaddr*)&addr, sizeof addr) < 0) { err = strerror(errno); ok = false; }
        else {
            uint8_t resp[16];
            if (recv(fd, resp, 16, 0) < 16) { err = "tracker udp: connect timeout"; ok = false; }
            else {
                connId = 0;
                for (int i = 8; i < 16; ++i) connId = (connId << 8) | resp[i];
            }
        }
    }
    // announce (98 bytes): connId(8) action=1(4) tid(4) infoHash(20) peerId(20)
    //   downloaded(8) left(8) events(8) ip(4) key(4) numWant(4) port(2)
    if (ok) {
        uint8_t pkt[98];
        memset(pkt, 0, sizeof pkt);
        put64(pkt, connId);                    // 0..7
        put32(pkt + 8, 1);                     // action announce: 8..11
        put32(pkt + 12, tid);                  // transaction id: 12..15
        if (infoHash20.size() == 20) memcpy(pkt + 16, infoHash20.data(), 20); // 16..35
        if (peerId.size() == 20) memcpy(pkt + 36, peerId.data(), 20);         // 36..55
        put64(pkt + 56, 0);                    // downloaded: 56..63
        put64(pkt + 64, left);                 // left: 64..71
        put64(pkt + 72, 0);                    // events: started 72..79
        put32(pkt + 80, 0);                    // ip: 0 = do pacote 80..83
        put32(pkt + 84, uint32_t(std::rand())); // key: 84..87
        put32(pkt + 88, uint32_t(int32_t(-1))); // num_want padrão: 88..91
        pkt[92] = uint8_t(6881 >> 8);          // port: 92..93
        pkt[93] = uint8_t(6881 & 0xFF);
        if (sendto(fd, pkt, sizeof pkt, 0, (sockaddr*)&addr, sizeof addr) < 0) { err = strerror(errno); ok = false; }
        else {
            uint8_t resp[1500];
            const ssize_t n = recv(fd, resp, sizeof resp, 0);
            if (n < 8) { err = "tracker udp: announce timeout"; ok = false; }
            else {
                // action(4) tid(4) peers compactos a partir de 8
                for (size_t i = 8; i + 6 <= size_t(n); i += 6) {
                    char ip[16];
                    snprintf(ip, sizeof ip, "%u.%u.%u.%u", resp[i], resp[i + 1], resp[i + 2], resp[i + 3]);
                    const unsigned port = uint16_t((resp[i + 4] << 8) | resp[i + 5]);
                    if (port) out.push_back({ip, port});
                }
            }
        }
    }
    close(fd);
    return ok;
}

} // namespace

std::unique_ptr<PeerConn> tcpPeerConnect(const std::string& ip, unsigned port, int timeoutMs, std::string& err) {
    // No NRO o socket() exige o socketInitialize() do libnx — sfm::net::acquire
    // faz isso no primeiro dono (repetir acquire/release é seguro).
    std::string netErr;
    if (!sfm::net::acquire(sfm::net::Client::Torrent, netErr)) { err = netErr; return nullptr; }
    struct NetRelease { ~NetRelease() { sfm::net::release(sfm::net::Client::Torrent); } } netRelease;

    struct sockaddr_in addr {};
    if (!resolveHost(ip, port, addr)) { err = "peer: DNS falhou para " + ip; return nullptr; }
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) { err = strerror(errno); return nullptr; }
    fcntl(fd, F_SETFL, O_NONBLOCK);
    const int cr = connect(fd, (sockaddr*)&addr, sizeof addr);
    if (cr < 0 && errno != EINPROGRESS) { err = "peer: connect falhou"; close(fd); return nullptr; }
    if (cr < 0) {
        fd_set wf;
        FD_ZERO(&wf);
        FD_SET(fd, &wf);
        timeval tv {timeoutMs / 1000, (timeoutMs % 1000) * 1000};
        if (select(fd + 1, nullptr, &wf, nullptr, &tv) <= 0) { err = "peer: connect timeout"; close(fd); return nullptr; }
        int soerr = 0;
        socklen_t len = sizeof soerr;
        getsockopt(fd, SOL_SOCKET, SO_ERROR, &soerr, &len);
        if (soerr) { err = strerror(soerr); close(fd); return nullptr; }
    }
    fcntl(fd, F_SETFL, 0);
    const int one = 1;
    setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &one, sizeof one);
    return std::unique_ptr<PeerConn>(new TcpPeer(fd));
}

std::vector<Peer> announceTrackers(const MetaInfo& meta, const std::string& peerId,
                                   int timeoutMs, std::string& err) {
    // Mesma posse de rede de tcpPeerConnect (Client::Torrent).
    std::string netErr;
    if (!sfm::net::acquire(sfm::net::Client::Torrent, netErr)) { err = netErr; return {}; }
    struct NetRelease { ~NetRelease() { sfm::net::release(sfm::net::Client::Torrent); } } netRelease;

    std::vector<Peer> peers;
    std::string lastErr;
    const std::string infoHash = infoHashFromHex(meta.infoHashHex);
    for (const std::string& url : meta.announceList) {
        std::string e;
        bool ok = false;
        if (url.compare(0, 7, "http://") == 0 || url.compare(0, 8, "https://") == 0)
            ok = httpAnnounce(url, infoHash, peerId, meta.totalSize, timeoutMs, peers, e);
        else if (url.compare(0, 6, "udp://") == 0)
            ok = udpAnnounce(url, infoHash, peerId, meta.totalSize, timeoutMs, peers, e);
        if (!ok && !e.empty()) lastErr = e;
    }
    std::sort(peers.begin(), peers.end(), [](const Peer& a, const Peer& b) {
        return std::make_tuple(a.ip, a.port) < std::make_tuple(b.ip, b.port);
    });
    peers.erase(std::unique(peers.begin(), peers.end(), [](const Peer& a, const Peer& b) {
        return a.ip == b.ip && a.port == b.port;
    }), peers.end());
    if (peers.empty() && !lastErr.empty()) err = lastErr;
    return peers;
}

// ---- estado por peer na sessão ----
namespace {
struct SessPeer {
    std::unique_ptr<PeerConn> conn;
    std::string rx;              // bytes não consumidos
    bool handshaked = false;
    bool sentInterested = false;
    int utMetaId = 0;            // sub-id do peer p/ ut_metadata (0 = desconhecido)
    std::vector<char> haveSet;   // disponibilidade por peça (bitfield/have)
    std::vector<std::string> pieceBufs; // assembly por peça
    std::vector<int> inFlight;   // peças pedidas e ainda não completas
    unsigned seen = 0;           // rotação de reconexão
};

struct OutFile {
    std::string relPath;
    int fd = -1;
    uint64_t flatOffset = 0;
    uint64_t size = 0;
};

// Fecha todos os arquivos de saída quando a sessão sai (qualquer caminho:
// sucesso, cancelamento ou erro) — sem vazamento de descritores.
struct FileGuard {
    std::vector<OutFile>& files;
    explicit FileGuard(std::vector<OutFile>& f) : files(f) {}
    ~FileGuard() {
        for (OutFile& o : files)
            if (o.fd >= 0) { ::close(o.fd); o.fd = -1; }
    }
};
} // namespace

bool download(const MetaInfo& metaIn, const Options& opts, Observer* obs, std::string& err) {
    if (metaIn.infoHashHex.size() != 40) { err = "torrent: info hash inválido"; return false; }
    if (metaIn.pieceLength == 0 && metaIn.announceList.empty()) {
        err = "torrent: magnet sem trackers para buscar metadados";
        return false;
    }
    if (opts.destination.empty()) { err = "torrent: destino vazio"; return false; }
    const std::string infoHash20 = infoHashFromHex(metaIn.infoHashHex);
    const std::string peerId = makePeerId(opts.peerIdPrefix);
    MetaInfo meta = metaIn;
    const int maxPeers = std::max(1, opts.maxPeers);
    const int ioTimeout = std::max(1000, opts.timeoutMs);

    auto report = [&](const Status& s) {
        return !(obs && !obs->update(s));
    };
    auto doAnnounce = [&](std::vector<Peer>& peers) {
        std::string annErr;
        peers = opts.announceFn ? opts.announceFn(meta) : announceTrackers(meta, peerId, ioTimeout, annErr);
        if (peers.size() > size_t(maxPeers) * 4) peers.resize(size_t(maxPeers) * 4);
        return annErr;
    };

    std::vector<SessPeer> sessionPeers;
    auto connectPeers = [&](const std::vector<Peer>& peers, size_t want) {
        size_t made = 0;
        for (const Peer& p : peers) {
            if (made >= want) break;
            std::string e;
            auto conn = opts.peerFactory ? opts.peerFactory(p.ip, p.port, ioTimeout, e)
                                         : tcpPeerConnect(p.ip, p.port, ioTimeout, e);
            if (!conn) continue;
            SessPeer sp;
            sp.conn = std::move(conn);
            sessionPeers.push_back(std::move(sp));
            ++made;
        }
        return made;
    };
    auto sendHandshake = [&](SessPeer& sp) {
        const auto hs = encodeHandshake(infoHash20, peerId);
        return sp.conn->send(std::string(hs.begin(), hs.end()));
    };
    // Lê o handshake do peer (68 bytes) e valida protocolo + info hash.
    auto completeHandshake = [&](SessPeer& sp) {
        while (sp.rx.size() < 68) {
            if (!sp.conn->recv(sp.rx, ioTimeout)) return false;
        }
        if (sp.rx[0] != 19 || sp.rx.compare(1, 19, "BitTorrent protocol", 19) != 0 ||
            sp.rx.compare(28, 20, infoHash20, 0, 20) != 0)
            return false;
        // O handshake cru não é mensagem com prefixo de tamanho: consome os
        // 68 bytes para não sujar o rx (o decodeMessage seguinte leria o
        // handshake como length prefixado e descartaria mensagens válidas).
        sp.rx.erase(0, 68);
        sp.handshaked = true;
        return true;
    };

    // ---------- fase 1: metadados BEP 9 (só para magnets sem .torrent) ----------
    if (meta.pieceLength == 0) {
        Status st;
        st.phase = "metadados";
        st.totalBytes = 0;
        if (!report(st)) { err = "cancelado pelo usuário"; return false; }
        std::vector<Peer> peers;
        const std::string annErr = doAnnounce(peers);
        if (peers.empty()) {
            err = "metadados: nenhum peer dos trackers" + (annErr.empty() ? std::string() : " (" + annErr + ")");
            return false;
        }
        connectPeers(peers, size_t(std::min<int>(maxPeers, 6)));
        if (sessionPeers.empty()) { err = "metadados: nenhum peer conectou"; return false; }
        MetadataExchange ex;
        const uint64_t deadline = nowMs() + uint64_t(ioTimeout) * 4;
        while (!ex.complete() && nowMs() < deadline) {
            for (SessPeer& sp : sessionPeers) {
                if (!sp.conn) continue;
                if (!sp.handshaked) {
                    if (!sendHandshake(sp) || !completeHandshake(sp)) { sp.conn.reset(); continue; }
                    const auto ext = MetadataExchange::encodeExtendedHandshake();
                    sp.conn->send(std::string(ext.begin(), ext.end()));
                    continue;
                }
                // recv por prazo: timeout não interrompe o ciclo (o decode
                // lida com rx vazio/parcial e o request segue abaixo).
                sp.conn->recv(sp.rx, 120);
                for (;;) {
                    size_t consumed = 0;
                    Message msg;
                    std::string derr;
                    if (!decodeMessage(sp.rx, consumed, msg, derr)) {
                        if (derr == "incompleta") {
                            if (sp.rx.size() > (4u << 20)) sp.rx.clear(); // sanity
                            break;
                        }
                        sp.rx.clear();
                        break;
                    }
                    sp.rx.erase(0, consumed);
                    if (msg.id != 20 || msg.payload.empty()) continue;
                    const int sub = uint8_t(msg.payload[0]);
                    const std::string body = msg.payload.substr(1);
                    if (sub == 0) {
                        // extended handshake do peer: m.ut_metadata + metadata_size
                        size_t pos = 0;
                        Bencode d;
                        std::string berr;
                        if (bencodeParse(body, pos, d, berr) && d.kind == Bencode::Kind::Dict) {
                            if (const Bencode* m = d.find("m"))
                                if (const Bencode* um = m->find("ut_metadata"))
                                    if (um->kind == Bencode::Kind::Int && um->i > 0) sp.utMetaId = int(um->i);
                            if (const Bencode* ms = d.find("metadata_size"))
                                if (ms->kind == Bencode::Kind::Int && ms->i > 0) ex.setTotalSize(long(ms->i));
                        }
                    } else if (sp.utMetaId && sub == sp.utMetaId) {
                        int msgType = 0, piece = 0;
                        long total = -1;
                        std::string data;
                        if (MetadataExchange::decode(body, msgType, piece, total, data, derr)) {
                            if (msgType == 1 && piece >= 0) {
                                if (total > 0) ex.setTotalSize(total);
                                ex.addPiece(piece, data);
                            }
                        }
                    }
                }
                if (sp.utMetaId && !ex.complete()) {
                    const auto req = MetadataExchange::encodeRequest(sp.utMetaId, ex.nextRequest());
                    sp.conn->send(std::string(req.begin(), req.end()));
                }
            }
            Status st2;
            st2.phase = "metadados";
            st2.peersConnected = unsigned(std::count_if(sessionPeers.begin(), sessionPeers.end(),
                                                        [](const SessPeer& s) { return bool(s.conn); }));
            st2.peersSeen = unsigned(sessionPeers.size());
            if (!report(st2)) { err = "cancelado pelo usuário"; return false; }
        }
        if (!ex.complete()) { err = "metadados: peers não completaram o dict info (tente um .torrent)"; return false; }
        if (sha1Hex(ex.infoDict()) != meta.infoHashHex) {
            err = "metadados: info hash não confere com o magnet";
            return false;
        }
        size_t pos = 0;
        Bencode info;
        if (!bencodeParse(ex.infoDict(), pos, info, err) || info.kind != Bencode::Kind::Dict) {
            err = "metadados: dict info inválido";
            return false;
        }
        MetaInfo filled;
        if (!fillMetaFromInfo(info, filled, err)) return false;
        filled.infoHashHex = meta.infoHashHex; // mantém o xt do magnet
        if (filled.announceList.empty()) filled.announceList = meta.announceList;
        meta = filled;
        // Reusa as conexões: handshakes já valem para a fase de download.
        for (SessPeer& sp : sessionPeers) {
            sp.handshaked = true;
            sp.sentInterested = false;
            sp.rx.clear();
            sp.haveSet.clear();
            sp.pieceBufs.clear();
            sp.inFlight.clear();
        }
    }

    if (opts.resolved) *opts.resolved = meta;
    // ---------- fase 2: download das peças ----------
    const size_t pieceCount = meta.pieceLength ? (meta.totalSize + meta.pieceLength - 1) / meta.pieceLength : 0;
    if (meta.pieceLength == 0) { err = "torrent: piece length ausente após metadados"; return false; }
    Scheduler sched;
    sched.setPieceCount(pieceCount);
    std::vector<bool> done(pieceCount, false);

    // abre os destinos (single: arquivo completo; multi: pasta base)
    std::vector<OutFile> files;
    FileGuard fileGuard(files); // fecha os descritores em qualquer saída da sessão
    auto openOut = [&](const std::string& path, uint64_t size, uint64_t flat) {
        OutFile f;
        f.relPath = path;
        f.fd = -1;
        f.flatOffset = flat;
        f.size = size;
        // mkdir -p para subpastas (multi-arquivo)
        std::string dir;
        const size_t slash = path.find_last_of('/');
        if (slash != std::string::npos) dir = path.substr(0, slash);
        if (!dir.empty()) {
            std::string acc = opts.destination;
            if (!acc.empty() && acc.back() != '/') acc += '/';
            size_t at = 0;
            while (at <= dir.size()) {
                const size_t s2 = dir.find('/', at);
                const std::string part = dir.substr(at, s2 == std::string::npos ? std::string::npos : s2 - at);
                if (!part.empty()) { acc += part; mkdir(acc.c_str(), 0777); acc += '/'; }
                if (s2 == std::string::npos) break;
                at = s2 + 1;
            }
        }
        const std::string full = opts.destination.back() == '/'
                                     ? opts.destination + path
                                     : opts.destination + "/" + path;
        int fd = sfm::storage::createLargeFile(full.c_str(), O_RDWR);
        if (fd < 0 && errno == EEXIST) fd = open(full.c_str(), O_RDWR);
        if (fd < 0) { err = "arquivo: não dá para criar " + full + " (" + strerror(errno) + ")"; return false; }
        if (size && ftruncate(fd, int64_t(size)) < 0) { /* pwrite estende mesmo assim */ }
        f.fd = fd;
        files.push_back(std::move(f));
        return true;
    };
    if (meta.multiFile) {
        mkdir(opts.destination.c_str(), 0777); // pasta base (EEXIST ok)
        uint64_t flat = 0;
        for (size_t i = 0; i < meta.filePaths.size(); ++i) {
            const uint64_t sz = i < meta.fileSizes.size() ? meta.fileSizes[i] : 0;
            if (!openOut(meta.filePaths[i], sz, flat)) return false;
            flat += sz;
        }
    } else {
        // single-file: destination É o caminho do arquivo
        OutFile f;
        f.relPath = "";
        f.flatOffset = 0;
        f.size = meta.totalSize;
        int fd = sfm::storage::createLargeFile(opts.destination.c_str(), O_RDWR);
        if (fd < 0 && errno == EEXIST) fd = open(opts.destination.c_str(), O_RDWR);
        if (fd < 0) { err = "arquivo: não dá para criar " + opts.destination + " (" + strerror(errno) + ")"; return false; }
        f.fd = fd;
        files.push_back(std::move(f));
    }
    auto writePiece = [&](size_t index, const std::string& data) {
        const uint64_t off = uint64_t(index) * meta.pieceLength;
        uint64_t covered = 0;
        for (const OutFile& f : files) {
            const uint64_t fileStart = f.flatOffset;
            const uint64_t fileEnd = f.flatOffset + f.size;
            const uint64_t lo = std::max(off, fileStart);
            const uint64_t hi = std::min(off + data.size(), fileEnd);
            if (hi <= lo) continue;
            const uint64_t n = hi - lo;
            // libnx/newlib (aarch64-none-elf) não tem pwrite: lseek + write em
            // laço (seguro: download() é single-threaded e cooperativa; cada
            // OutFile tem o próprio fd/posição). Lida short write do write().
            if (::lseek(f.fd, int64_t(lo - fileStart), SEEK_SET) < 0) {
                err = std::string("disco: seek falhou (") + strerror(errno) + ")";
                return false;
            }
            uint64_t written = 0;
            while (written < n) {
                const ssize_t w = ::write(f.fd, data.data() + (lo - off) + written, size_t(n - written));
                if (w < 0) { err = std::string("disco: write falhou (") + strerror(errno) + ")"; return false; }
                if (w == 0) { err = "disco: write devolveu 0"; return false; }
                written += uint64_t(w);
            }
            covered += n;
            if (covered >= data.size()) break;
        }
        if (covered < data.size()) { err = "disco: peça não coube no layout dos arquivos"; return false; }
        return true;
    };

    // garante peers conectados com handshake para a fase de download
    if (sessionPeers.empty() ||
        std::none_of(sessionPeers.begin(), sessionPeers.end(),
                     [](const SessPeer& s) { return bool(s.conn); })) {
        std::vector<Peer> peers;
        doAnnounce(peers);
        if (peers.empty()) { err = "trackers não devolveram peers"; return false; }
        if (connectPeers(peers, size_t(std::min<int>(maxPeers, int(peers.size())))) == 0) {
            err = "nenhum peer conectou para baixar";
            return false;
        }
    }
    for (SessPeer& sp : sessionPeers) {
        if (!sp.conn) continue;
        if (!sp.handshaked) {
            if (!sendHandshake(sp) || !completeHandshake(sp)) { sp.conn.reset(); continue; }
        }
        // Peers reusados da fase de metadados vêm com haveSet vazio:
        // (re)assigna para o bitfield/have desta fase contarem.
        if (sp.haveSet.size() != pieceCount) sp.haveSet.assign(pieceCount, 0);
        if (!sp.sentInterested) {
            const auto intr = encodeInterested();
            sp.conn->send(std::string(intr.begin(), intr.end()));
            sp.sentInterested = true;
        }
    }

    Status st;
    st.phase = "peers";
    st.totalBytes = meta.totalSize;
    if (!report(st)) { err = "cancelado pelo usuário"; return false; }
    st.phase = "download";

    uint64_t lastProgressMs = nowMs();
    uint64_t lastDoneBytes = 0;
    // Contadores de diagnóstico: quando a sessão estoura por estagnação, a
    // mensagem diz onde o fluxo parou (decode, request, sha1, escrita).
    uint64_t nMsgs = 0, nRequests = 0, nPiecesDone = 0, nSha1Bad = 0;
    uint64_t nRecvs = 0, nPieceMsgs = 0, nDecodeFails = 0, cycles = 0;
    int lastMsgId = -1;
    std::string lastDecodeErr;
    uint64_t speedWinBytes = 0;
    uint64_t speedWinMs = nowMs();
    double speedBps = 0;
    const uint64_t stallLimit = uint64_t(ioTimeout) * 6;
    int reconnectRetries = 0;
    bool allDone = pieceCount == 0;
    // Trace opcional (SFM_TORRENT_TRACE=1): comportamento do ciclo a ciclo.
    const bool trace = getenv("SFM_TORRENT_TRACE") != nullptr;
    while (!allDone) {
        ++cycles;
        bool anyLive = false;
        for (SessPeer& sp : sessionPeers) {
            if (!sp.conn) continue;
            anyLive = true;
            // recv por prazo: timeout não interrompe o ciclo (decode vazio
            // sai rápido e o dispatch de requests roda abaixo de qualquer jeito).
            const size_t rxBefore = sp.rx.size();
            sp.conn->recv(sp.rx, 60);
            if (sp.rx.size() > rxBefore) ++nRecvs;
            if (trace) fprintf(stderr, "[c%llu] recv rx %zu->%zu head=%s\n",
                               (unsigned long long)cycles, rxBefore, sp.rx.size(),
                               hexHead(sp.rx, 16).c_str());
            for (;;) {
                size_t consumed = 0;
                Message msg;
                std::string derr;
                if (!decodeMessage(sp.rx, consumed, msg, derr)) {
                    ++nDecodeFails;
                    if (trace) fprintf(stderr, "[c%llu] decode FAIL '%s' rx=%zu\n",
                                       (unsigned long long)cycles, derr.c_str(), sp.rx.size());
                    if (derr != "incompleta") sp.rx.clear();
                    lastDecodeErr = derr;
                    break;
                }
                sp.rx.erase(0, consumed);
                ++nMsgs;
                lastMsgId = msg.id;
                if (msg.id == 17) ++nPieceMsgs;
                if (trace) fprintf(stderr, "[c%llu] msg id=%d payload=%zu consumed=%zu rx=%zu\n",
                                   (unsigned long long)cycles, int(msg.id), msg.payload.size(),
                                   consumed, sp.rx.size());
                if (msg.id == 255) continue; // keepalive
                if (msg.id == 4 && !msg.payload.empty()) { // bitfield
                    for (size_t i = 0; i < msg.payload.size() && i < pieceCount; ++i) {
                        const uint8_t byte = uint8_t(msg.payload[i]);
                        for (int bit = 0; bit < 8 && i * 8 + size_t(bit) < pieceCount; ++bit) {
                            const size_t piece = i * 8 + bit;
                            if ((byte & (1 << (7 - bit))) && piece < sp.haveSet.size() && !sp.haveSet[piece]) {
                                sp.haveSet[piece] = 1;
                                sched.addAvailability(piece, +1);
                            }
                        }
                    }
                    continue;
                }
                if (msg.id == 5 && msg.payload.size() >= 4) { // have
                    const uint32_t idx = (uint32_t(uint8_t(msg.payload[0])) << 24) |
                                         (uint32_t(uint8_t(msg.payload[1])) << 16) |
                                         (uint32_t(uint8_t(msg.payload[2])) << 8) |
                                         uint32_t(uint8_t(msg.payload[3]));
                    if (idx < pieceCount && idx < sp.haveSet.size() && !sp.haveSet[idx]) {
                        sp.haveSet[idx] = 1;
                        sched.addAvailability(idx, +1);
                    }
                    continue;
                }
                if (msg.id == 17 && msg.payload.size() >= 9) { // piece
                    const uint32_t idx = (uint32_t(uint8_t(msg.payload[0])) << 24) |
                                         (uint32_t(uint8_t(msg.payload[1])) << 16) |
                                         (uint32_t(uint8_t(msg.payload[2])) << 8) |
                                         uint32_t(uint8_t(msg.payload[3]));
                    const uint32_t begin = (uint32_t(uint8_t(msg.payload[4])) << 24) |
                                           (uint32_t(uint8_t(msg.payload[5])) << 16) |
                                           (uint32_t(uint8_t(msg.payload[6])) << 8) |
                                           uint32_t(uint8_t(msg.payload[7]));
                    if (idx >= pieceCount) continue;
                    const uint32_t want = uint32_t(std::min<uint64_t>(
                        meta.pieceLength, meta.totalSize - uint64_t(idx) * meta.pieceLength));
                    // payload = index(4) + begin(4) + bloco: o bloco tem
                    // payload.size()-8 bytes e começa em payload.data()+8.
                    const uint32_t blockSize = uint32_t(msg.payload.size() - 8);
                    if (begin + blockSize > want) continue; // bloco fora do lugar
                    if (sp.pieceBufs.size() <= idx) sp.pieceBufs.resize(idx + 1);
                    if (sp.pieceBufs[idx].size() < begin + blockSize)
                        sp.pieceBufs[idx].resize(begin + blockSize, 0);
                    memcpy(&sp.pieceBufs[idx][begin], msg.payload.data() + 8, blockSize);
                    if (sp.pieceBufs[idx].size() >= want) {
                        const std::string piece = sp.pieceBufs[idx].substr(0, want);
                        sp.pieceBufs[idx].clear();
                        sp.inFlight.erase(std::remove(sp.inFlight.begin(), sp.inFlight.end(), int(idx)),
                                          sp.inFlight.end());
                        if (sha1Raw(piece) == meta.pieceHashes[idx]) {
                            if (!writePiece(idx, piece)) {
                                return false;
                            }
                            done[idx] = true;
                            ++nPiecesDone;
                            lastProgressMs = nowMs();
                            if (trace) fprintf(stderr, "[c%llu] piece %u DONE (%zu bytes)\n",
                                               (unsigned long long)cycles, idx, piece.size());
                        } else {
                            // peça corrompida: volta para a fila (será pedida de novo)
                            ++nSha1Bad;
                        }
                    }
                    continue;
                }
                // ids 0/1 (choke/unchoke) e 20 (extended): sem ação extra na v1
            }
            // pede peças raras até 3 em voo por peer
            while (sp.inFlight.size() < 3) {
                std::vector<bool> selDone = done;
                for (int idx : sp.inFlight)
                    if (idx >= 0 && size_t(idx) < selDone.size()) selDone[size_t(idx)] = true;
                const int pick = sched.pickRarest(selDone, sp.seen * 31u + nowMs());
                if (pick < 0) break;
                const uint32_t want = uint32_t(std::min<uint64_t>(
                    meta.pieceLength, meta.totalSize - uint64_t(pick) * meta.pieceLength));
                const auto req = encodeRequest(uint32_t(pick), 0, want);
                if (trace) fprintf(stderr, "[c%llu] request piece=%d want=%u\n",
                                   (unsigned long long)cycles, pick, want);
                if (!sp.conn->send(std::string(req.begin(), req.end()))) {
                    sp.conn.reset();
                    break;
                }
                sp.inFlight.push_back(pick);
                ++nRequests;
                ++sp.seen;
            }
        }
        // progresso/velocidade/estouro
        uint64_t totalDone = 0;
        for (size_t i = 0; i < pieceCount; ++i)
            if (done[i]) totalDone += std::min<uint64_t>(meta.pieceLength, meta.totalSize - i * meta.pieceLength);
        allDone = totalDone >= meta.totalSize;
        const uint64_t now = nowMs();
        if (now - speedWinMs >= 1000) {
            speedBps = double(totalDone - speedWinBytes) * 1000.0 / double(now - speedWinMs);
            speedWinBytes = totalDone;
            speedWinMs = now;
        }
        st.doneBytes = totalDone;
        st.speedBps = speedBps;
        st.peersConnected = unsigned(std::count_if(sessionPeers.begin(), sessionPeers.end(),
                                                    [](const SessPeer& s) { return bool(s.conn); }));
        st.peersSeen = unsigned(sessionPeers.size());
        st.complete = allDone;
        if (!report(st)) {
            err = "cancelado pelo usuário";
            for (SessPeer& sp : sessionPeers) if (sp.conn) sp.conn->close();
            return false;
        }
        if (totalDone != lastDoneBytes) { lastDoneBytes = totalDone; lastProgressMs = now; }
        if (!allDone) {
            if (!anyLive) {
                // todos os peers morreram: re-announce e reconecta (2 tentativas)
                if (reconnectRetries < 2) {
                    ++reconnectRetries;
                    std::vector<Peer> peers;
                    doAnnounce(peers);
                    sessionPeers.clear();
                    if (connectPeers(peers, size_t(std::min<int>(maxPeers, int(peers.size())))) == 0) {
                        err = "nenhum peer conectou (reconexão)";
                        return false;
                    }
                    for (SessPeer& sp : sessionPeers) {
                        if (!sp.conn) continue;
                        if (!sendHandshake(sp) || !completeHandshake(sp)) { sp.conn.reset(); continue; }
                        sp.haveSet.assign(pieceCount, 0);
                        const auto intr = encodeInterested();
                        sp.conn->send(std::string(intr.begin(), intr.end()));
                        sp.sentInterested = true;
                    }
                    lastProgressMs = nowMs();
                    continue;
                }
                err = "todas as conexões de peer caíram";
                return false;
            }
            if (now - lastProgressMs > stallLimit) {
                // Dump do estado vivo: rx cru por peer (hex), peças em voo e
                // contadores — mostra se a mensagem travou no buffer, foi
                // consumida sem completar a peça ou nunca chegou.
                std::string peersDump;
                for (size_t pi = 0; pi < sessionPeers.size(); ++pi) {
                    const SessPeer& sp = sessionPeers[pi];
                    peersDump += " p" + std::to_string(pi);
                    if (!sp.conn) { peersDump += "=morto"; continue; }
                    peersDump += ":rx=" + std::to_string(sp.rx.size()) + "=" + hexHead(sp.rx, 40);
                    peersDump += ":voo=";
                    for (int idx : sp.inFlight) peersDump += std::to_string(idx) + ",";
                    peersDump += ":hs=" + std::to_string(int(sp.handshaked));
                }
                err = "download sem progresso por muito tempo (peers mudos): msgs=" +
                      std::to_string(nMsgs) + " reqs=" + std::to_string(nRequests) +
                      " pecas=" + std::to_string(nPiecesDone) +
                      " sha1ruins=" + std::to_string(nSha1Bad) +
                      " recvs=" + std::to_string(nRecvs) +
                      " piecemsgs=" + std::to_string(nPieceMsgs) +
                      " decodafail=" + std::to_string(nDecodeFails) +
                      " ciclos=" + std::to_string(cycles) +
                      " ultimo_id=" + std::to_string(lastMsgId) +
                      " ultimo_decode=" + lastDecodeErr +
                      " peers:" + peersDump;
                for (SessPeer& sp : sessionPeers) if (sp.conn) sp.conn->close();
                return false;
            }
        }
    }
    st.complete = true;
    st.doneBytes = meta.totalSize;
    report(st);
    return true;
}

} // namespace sfm::net::torrent