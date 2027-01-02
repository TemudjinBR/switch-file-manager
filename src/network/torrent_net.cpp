// Switch File Manager — sessão de rede do cliente BitTorrent (ver torrent.h).
// Uma thread só, orientada a eventos: poll() sobre todos os peers, conexões em
// paralelo sem bloqueio e pedidos em blocos de 16 KiB (BEP 3). A UI roda a
// sessão numa thread própria e lê o andamento pelo Observer.
// O app é compilado com -fno-exceptions: nada que venha da rede pode definir o
// tamanho de uma alocação sem passar por um teto.
#include "network/torrent.h"

#include "network/socket_runtime.h"
#include "sfm_diag.h"
#include "storage/big_file.h"

#include <arpa/inet.h>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/types.h>
#include <unistd.h>

#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <new>
#include <set>
#include <tuple>

namespace sfm::net::torrent {

const char* phaseName(Phase phase) {
    switch (phase) {
        case Phase::Trackers: return "trackers";
        case Phase::Connecting: return "conectando";
        case Phase::Metadata: return "metadados";
        case Phase::Verifying: return "verificando";
        case Phase::Downloading: return "baixando";
        case Phase::Complete: return "concluido";
    }
    return "";
}

const char* failureCode(Failure failure) {
    static const char* codes[] = {"TOR-00", "TOR-01", "TOR-02", "TOR-03", "TOR-04", "TOR-05",
                                  "TOR-06", "TOR-07", "TOR-08", "TOR-09", "TOR-10"};
    return codes[static_cast<int>(failure)];
}

namespace {

#ifdef __SWITCH__
constexpr int kSendFlags = 0;
#else
constexpr int kSendFlags = MSG_NOSIGNAL; // no host, peer fechado geraria SIGPIPE
#endif

uint64_t nowMs() {
    timespec ts {};
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return uint64_t(ts.tv_sec) * 1000 + uint64_t(ts.tv_nsec / 1000000);
}
void sleepMs(int ms) {
    timespec ts {ms / 1000, (ms % 1000) * 1000000L};
    nanosleep(&ts, nullptr);
}
uint32_t be32At(const std::string& s, size_t at) {
    return (uint32_t(uint8_t(s[at])) << 24) | (uint32_t(uint8_t(s[at + 1])) << 16) |
           (uint32_t(uint8_t(s[at + 2])) << 8) | uint32_t(uint8_t(s[at + 3]));
}
std::string text(const std::vector<uint8_t>& v) { return std::string(v.begin(), v.end()); }

std::string makePeerId(const std::string& prefix) {
    std::string id = prefix.size() >= 8 ? prefix.substr(0, 8) : prefix;
    while (id.size() < 8) id += '0';
    static bool seeded = false;
    if (!seeded) { std::srand(unsigned(std::time(nullptr))); seeded = true; }
    static const char* alpha = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    for (size_t i = id.size(); i < 20; ++i) id += alpha[std::rand() % 62];
    return id;
}

// Resolve host (IP literal ou nome) → sockaddr_in.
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

// Espera o descritor em fatias curtas, para o cancelamento responder logo.
// 1 = pronto, 0 = prazo esgotado ou cancelado.
using Alive = std::function<bool()>;
bool waitFd(int fd, short events, uint64_t deadline, const Alive& alive) {
    for (;;) {
        const uint64_t now = nowMs();
        if (now >= deadline || (alive && !alive())) return false;
        pollfd p {fd, events, 0};
        const int r = poll(&p, 1, int(std::min<uint64_t>(200, deadline - now)));
        if (r > 0) return true;
        if (r < 0 && errno != EINTR) return false;
    }
}
struct Fd {
    int value = -1;
    explicit Fd(int fd) : value(fd) {}
    ~Fd() { if (value >= 0) ::close(value); }
    Fd(const Fd&) = delete;
    Fd& operator=(const Fd&) = delete;
};

// ---- peer TCP concreto ----
class TcpPeer final : public PeerConn {
public:
    TcpPeer(int fd, bool connected) : fd_(fd), link_(connected ? Link::Ready : Link::Connecting) {}
    ~TcpPeer() override { close(); }
    bool send(const std::string& bytes) override {
        if (link_ == Link::Dead) return false;
        out_ += bytes;
        return link_ == Link::Connecting || flush();
    }
    bool flush() override {
        if (link_ == Link::Dead) return false;
        if (link_ == Link::Connecting) {
            int error = 0;
            socklen_t len = sizeof error;
            if (getsockopt(fd_, SOL_SOCKET, SO_ERROR, &error, &len) != 0 || error) { close(); return false; }
            link_ = Link::Ready;
        }
        while (!out_.empty()) {
            const ssize_t n = ::send(fd_, out_.data(), out_.size(), kSendFlags);
            if (n > 0) { out_.erase(0, size_t(n)); continue; }
            if (n < 0 && errno == EINTR) continue;
            if (n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) return true; // o poll avisa quando couber
            close();
            return false;
        }
        return true;
    }
    bool recv(std::string& out, int timeoutMs) override {
        if (link_ != Link::Ready) return false;
        if (timeoutMs > 0 && !waitFd(fd_, POLLIN, nowMs() + uint64_t(timeoutMs), {})) return false;
        const ssize_t n = ::recv(fd_, chunk_, sizeof chunk_, 0);
        if (n > 0) { out.append(chunk_, size_t(n)); return true; }
        if (n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)) return false;
        close(); // 0 = o peer encerrou; o resto é erro de conexão
        return false;
    }
    void close() override {
        if (fd_ >= 0) { ::close(fd_); fd_ = -1; }
        link_ = Link::Dead;
        out_.clear();
    }
    Link link() override { return link_; }
    int fd() const override { return fd_; }
    bool wantsWrite() const override { return link_ == Link::Connecting || !out_.empty(); }

private:
    int fd_ = -1;
    Link link_;
    std::string out_;
    char chunk_[16384];
};

// ---- announce ----
struct HttpUrl { std::string host, path; unsigned port = 80; };
HttpUrl splitHttp(const std::string& url) {
    HttpUrl out;
    const std::string rest = url.substr(url.find("://") + 3);
    const size_t slash = rest.find('/');
    const std::string hostPort = rest.substr(0, slash);
    const size_t colon = hostPort.find(':');
    out.host = hostPort.substr(0, colon);
    if (colon != std::string::npos) out.port = unsigned(atoi(hostPort.c_str() + colon + 1));
    out.path = slash == std::string::npos ? "/" : rest.substr(slash);
    return out;
}
// Magnet sem metadados não sabe o tamanho. left=0 diria ao tracker "já tenho
// tudo" e ele deixaria de mandar seeds.
uint64_t leftFor(const MetaInfo& meta) { return meta.totalSize ? meta.totalSize : kBlockLen; }
std::string announceQuery(const std::string& base, const MetaInfo& meta, const std::string& peerId) {
    if (base.find("info_hash=") != std::string::npos) return base;
    return base + (base.find('?') == std::string::npos ? '?' : '&') +
           "info_hash=" + urlEncodeBytes(infoHashFromHex(meta.infoHashHex)) +
           "&peer_id=" + urlEncodeBytes(peerId) +
           "&port=6881&uploaded=0&downloaded=0&left=" + std::to_string(leftFor(meta)) +
           "&compact=1&numwant=100&event=started";
}

bool httpAnnounce(const std::string& url, const MetaInfo& meta, const std::string& peerId, int timeoutMs,
                  AnnounceResult& out, std::string& err, const Alive& alive) {
    const HttpUrl u = splitHttp(url);
    if (u.host.empty() || u.port == 0) { err = "endereço de tracker inválido"; return false; }
    struct sockaddr_in addr {};
    if (!resolveHost(u.host, u.port, addr)) { err = "o endereço do tracker não foi encontrado (DNS)"; return false; }
    Fd sock(socket(AF_INET, SOCK_STREAM, 0));
    const int fd = sock.value;
    if (fd < 0) { err = std::string("socket: ") + strerror(errno); return false; }
    const uint64_t deadline = nowMs() + uint64_t(timeoutMs);
    fcntl(fd, F_SETFL, O_NONBLOCK);
    if (connect(fd, (sockaddr*)&addr, sizeof addr) < 0 && errno != EINPROGRESS) { err = "o tracker recusou a conexão"; return false; }
    if (!waitFd(fd, POLLOUT, deadline, alive)) { err = "o tracker não respondeu"; return false; }
    int soerr = 0;
    socklen_t len = sizeof soerr;
    getsockopt(fd, SOL_SOCKET, SO_ERROR, &soerr, &len);
    if (soerr) { err = "o tracker recusou a conexão"; return false; }
    // HTTP/1.0: a resposta vem inteira, sem "chunked", e termina no fechamento.
    const std::string req = "GET " + announceQuery(u.path, meta, peerId) + " HTTP/1.0\r\nHost: " + u.host +
                            (u.port == 80 ? std::string() : ":" + std::to_string(u.port)) +
                            "\r\nUser-Agent: SwitchFileManager/1.0\r\nAccept: */*\r\nConnection: close\r\n\r\n";
    for (size_t off = 0; off < req.size();) {
        const ssize_t n = ::send(fd, req.data() + off, req.size() - off, kSendFlags);
        if (n > 0) { off += size_t(n); continue; }
        if (n < 0 && errno == EINTR) continue;
        if (n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK) && waitFd(fd, POLLOUT, deadline, alive)) continue;
        err = "o tracker fechou a conexão";
        return false;
    }
    std::string raw;
    char chunk[4096];
    for (;;) {
        if (!waitFd(fd, POLLIN, deadline, alive)) { err = "o tracker não respondeu"; return false; }
        const ssize_t n = ::recv(fd, chunk, sizeof chunk, 0);
        if (n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)) continue;
        if (n <= 0) break;
        raw.append(chunk, size_t(n));
        if (raw.size() > (1u << 20)) { err = "resposta do tracker grande demais"; return false; }
        const size_t head = raw.find("\r\n\r\n");
        if (head == std::string::npos) continue;
        // Servidor que ignora o "close": encerra quando o corpo declarado chegou.
        std::string headers = raw.substr(0, head);
        for (char& c : headers) c = char(tolower(uint8_t(c)));
        const size_t cl = headers.find("content-length:");
        if (cl != std::string::npos && raw.size() - head - 4 >= size_t(strtoull(headers.c_str() + cl + 15, nullptr, 10))) break;
    }
    const size_t head = raw.find("\r\n\r\n");
    if (head == std::string::npos) { err = "resposta do tracker incompleta"; return false; }
    const int status = raw.size() > 12 ? atoi(raw.c_str() + 9) : 0;
    if (status != 200) { err = "o tracker respondeu HTTP " + std::to_string(status); return false; }
    return parseAnnounceBody(raw.substr(head + 4), out, err);
}

std::string dotted(const uint8_t* p) {
    char ip[16];
    snprintf(ip, sizeof ip, "%u.%u.%u.%u", p[0], p[1], p[2], p[3]);
    return ip;
}
void compactPeers(const uint8_t* p, size_t size, std::vector<Peer>& out) {
    for (size_t i = 0; i + 6 <= size; i += 6) {
        const unsigned port = unsigned(p[i + 4] << 8) | p[i + 5];
        if (port) out.push_back({dotted(p + i), port});
    }
}

// BEP 15: connect (16 bytes) → connection_id; announce (98 bytes) → peers a
// partir do byte 20. Duas tentativas por etapa: UDP perde pacote.
bool udpAnnounce(const std::string& url, const MetaInfo& meta, const std::string& peerId, int timeoutMs,
                 AnnounceResult& out, std::string& err, const Alive& alive) {
    const HttpUrl u = splitHttp(url);
    const unsigned port = url.find(':', 6) == std::string::npos ? 6969u : u.port;
    struct sockaddr_in addr {};
    if (u.host.empty() || port == 0 || !resolveHost(u.host, port, addr)) {
        err = "o endereço do tracker não foi encontrado (DNS)";
        return false;
    }
    Fd sock(socket(AF_INET, SOCK_DGRAM, 0));
    const int fd = sock.value;
    if (fd < 0) { err = std::string("socket: ") + strerror(errno); return false; }
    fcntl(fd, F_SETFL, O_NONBLOCK);
    auto put32 = [](uint8_t* p, uint32_t v) { for (int i = 0; i < 4; ++i) p[i] = uint8_t(v >> (24 - 8 * i)); };
    auto put64 = [](uint8_t* p, uint64_t v) { for (int i = 0; i < 8; ++i) p[i] = uint8_t(v >> (56 - 8 * i)); };
    auto get32 = [](const uint8_t* p) {
        return (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | uint32_t(p[3]);
    };
    uint8_t resp[2048];
    // Envia e espera a resposta com a mesma ação e a mesma transação.
    auto exchange = [&](const uint8_t* pkt, size_t size, uint32_t action, uint32_t tid, size_t least) -> ssize_t {
        for (int attempt = 0; attempt < 2; ++attempt) {
            if (sendto(fd, pkt, size, 0, (sockaddr*)&addr, sizeof addr) < 0) { err = strerror(errno); return -1; }
            const uint64_t deadline = nowMs() + uint64_t(timeoutMs) / 4;
            while (waitFd(fd, POLLIN, deadline, alive)) {
                const ssize_t n = ::recv(fd, resp, sizeof resp, 0);
                if (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR) break;
                if (n < 8 || get32(resp + 4) != tid) continue;
                if (get32(resp) == 3) { err = "tracker: " + std::string(reinterpret_cast<char*>(resp) + 8, size_t(n) - 8); return -1; }
                if (get32(resp) == action && size_t(n) >= least) return n;
            }
        }
        err = "o tracker não respondeu";
        return -1;
    };
    uint32_t tid = uint32_t(std::rand()) ^ uint32_t(nowMs());
    uint8_t hello[16];
    put64(hello, 0x41727101980ULL); // identificador fixo do protocolo
    put32(hello + 8, 0);
    put32(hello + 12, tid);
    if (exchange(hello, sizeof hello, 0, tid, 16) < 0) return false;
    uint8_t connection[8];
    memcpy(connection, resp + 8, 8);
    ++tid;
    uint8_t pkt[98] = {};
    memcpy(pkt, connection, 8);
    put32(pkt + 8, 1);
    put32(pkt + 12, tid);
    memcpy(pkt + 16, infoHashFromHex(meta.infoHashHex).data(), 20);
    if (peerId.size() == 20) memcpy(pkt + 36, peerId.data(), 20);
    put64(pkt + 56, 0);              // downloaded
    put64(pkt + 64, leftFor(meta));  // left
    put64(pkt + 72, 0);              // uploaded
    put32(pkt + 80, 2);              // event = started
    put32(pkt + 84, 0);              // ip = o do pacote
    put32(pkt + 88, uint32_t(std::rand()));
    put32(pkt + 92, 100);            // num_want
    pkt[96] = uint8_t(6881 >> 8);
    pkt[97] = uint8_t(6881 & 0xFF);
    const ssize_t n = exchange(pkt, sizeof pkt, 1, tid, 20);
    if (n < 0) return false;
    out.leechers = int(std::min<uint32_t>(get32(resp + 12), 1000000));
    out.seeds = int(std::min<uint32_t>(get32(resp + 16), 1000000));
    compactPeers(resp + 20, size_t(n) - 20, out.peers);
    return true;
}

bool announceAny(const std::string& url, const MetaInfo& meta, const std::string& peerId, int timeoutMs,
                 const Options* opts, AnnounceResult& out, std::string& err, const Alive& alive) {
    if (url.compare(0, 7, "http://") == 0) return httpAnnounce(url, meta, peerId, timeoutMs, out, err, alive);
    if (url.compare(0, 6, "udp://") == 0) return udpAnnounce(url, meta, peerId, timeoutMs, out, err, alive);
    if (url.compare(0, 8, "https://") == 0 && opts && opts->httpsFetch) {
        std::string body;
        return opts->httpsFetch(announceQuery(url, meta, peerId), body, err) && parseAnnounceBody(body, out, err);
    }
    err = "tipo de tracker não suportado";
    return false;
}
void uniquePeers(std::vector<Peer>& peers) {
    auto key = [](const Peer& p) { return std::make_tuple(p.ip, p.port); };
    std::sort(peers.begin(), peers.end(), [&](const Peer& a, const Peer& b) { return key(a) < key(b); });
    peers.erase(std::unique(peers.begin(), peers.end(), [&](const Peer& a, const Peer& b) { return key(a) == key(b); }),
                peers.end());
}

} // namespace

bool parseAnnounceBody(const std::string& body, AnnounceResult& out, std::string& err) {
    size_t pos = 0;
    Bencode root;
    std::string why;
    if (!bencodeParse(body, pos, root, why) || root.kind != Bencode::Kind::Dict) {
        err = "resposta do tracker não reconhecida";
        return false;
    }
    if (const Bencode* fail = root.find("failure reason")) {
        err = "tracker: " + (fail->kind == Bencode::Kind::Str ? fail->s.substr(0, 120) : std::string("recusado"));
        return false;
    }
    auto count = [&](const char* name) {
        const Bencode* v = root.find(name);
        return v && v->kind == Bencode::Kind::Int && v->i >= 0 ? int(std::min<int64_t>(v->i, 1000000)) : -1;
    };
    out.seeds = count("complete");
    out.leechers = count("incomplete");
    const Bencode* peers = root.find("peers");
    if (!peers) return true; // resposta válida, ainda sem peers
    if (peers->kind == Bencode::Kind::Str) {
        compactPeers(reinterpret_cast<const uint8_t*>(peers->s.data()), peers->s.size(), out.peers);
    } else if (peers->kind == Bencode::Kind::List) {
        for (const Bencode& p : peers->list) {
            const Bencode* ip = p.find("ip");
            const Bencode* port = p.find("port");
            if (ip && ip->kind == Bencode::Kind::Str && inet_addr(ip->s.c_str()) != INADDR_NONE &&
                port && port->kind == Bencode::Kind::Int && port->i > 0 && port->i < 65536)
                out.peers.push_back({ip->s, unsigned(port->i)});
        }
    }
    return true;
}

bool announceTracker(const std::string& url, const MetaInfo& meta, const std::string& peerId,
                     int timeoutMs, AnnounceResult& out, std::string& err) {
    sfm::net::Lease lease(sfm::net::Client::Torrent);
    if (!lease.ok()) { err = lease.error(); return false; }
    return announceAny(url, meta, peerId, timeoutMs, nullptr, out, err, {});
}

std::vector<Peer> announceTrackers(const MetaInfo& meta, const std::string& peerId, int timeoutMs, std::string& err) {
    AnnounceResult all;
    std::string last;
    for (const std::string& url : meta.announceList) {
        std::string why;
        if (!announceTracker(url, meta, peerId, timeoutMs, all, why)) last = why;
    }
    uniquePeers(all.peers);
    if (all.peers.empty()) err = last;
    return all.peers;
}

std::unique_ptr<PeerConn> tcpPeerConnect(const std::string& ip, unsigned port, int, std::string& err) {
    struct sockaddr_in addr {};
    if (!resolveHost(ip, port, addr)) { err = "endereço de peer inválido"; return nullptr; }
    const int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) { err = strerror(errno); return nullptr; }
    fcntl(fd, F_SETFL, O_NONBLOCK);
    const int r = connect(fd, (sockaddr*)&addr, sizeof addr);
    if (r < 0 && errno != EINPROGRESS) { err = strerror(errno); ::close(fd); return nullptr; }
    const int one = 1;
    setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &one, sizeof one);
    TcpPeer* peer = new (std::nothrow) TcpPeer(fd, r == 0);
    if (!peer) { err = "memória insuficiente"; ::close(fd); }
    return std::unique_ptr<PeerConn>(peer);
}

// ---------------------------------------------------------------- sessão
namespace {

constexpr size_t kMaxRx = 1u << 20;       // nenhuma mensagem legítima passa disso
constexpr size_t kPipeline = 32;          // blocos pedidos por peer (512 KiB em voo)
constexpr size_t kMaxConnecting = 8;
constexpr size_t kMaxCandidates = 400;
constexpr uint64_t kSnubMs = 30000;       // pediu blocos e nada chegou: troca de peer
constexpr uint64_t kDuplicateMs = 6000;   // fim do download: pede também a outro peer
constexpr uint64_t kReannounceMs = 120000;
constexpr uint64_t kKeepAliveMs = 90000;
constexpr uint64_t kLogMs = 15000;

struct Asked { uint32_t piece, block; };

struct SessPeer {
    std::unique_ptr<PeerConn> conn;
    Peer address;
    int attempts = 0;
    std::string rx;
    size_t rxAt = 0;
    bool helloSent = false, handshaked = false, choked = true, seed = false;
    int utMetaId = 0;            // id que ESTE peer usa para receber ut_metadata
    int metaPiece = -1;          // peça de metadados pedida a ele
    uint64_t metaAt = 0;
    std::string have;            // bitfield cru (1 bit por peça)
    std::vector<Asked> asked;
    uint64_t since = 0, lastBlock = 0, lastSend = 0;
    int bad = 0;                 // peças corrompidas de que participou
    bool has(size_t piece) const {
        return piece / 8 < have.size() && (uint8_t(have[piece / 8]) >> (7 - piece % 8) & 1);
    }
};

struct ActivePiece {
    uint32_t index = 0, size = 0, received = 0;
    std::unique_ptr<uint8_t[]> data;
    enum : uint8_t { Missing, Requested, Done };
    std::vector<uint8_t> state;
    std::vector<uint64_t> at;
    std::set<const SessPeer*> from;
    uint32_t blockSize(uint32_t block) const { return std::min(kBlockLen, size - block * kBlockLen); }
};

struct OutFile {
    std::string path;
    int fd = -1;
    uint64_t start = 0, size = 0;
};

struct Candidate {
    Peer address;
    uint64_t notBefore = 0;
    int attempts = 0;
};

std::string sizeText(uint64_t bytes) {
    char out[32];
    if (bytes >= (1ull << 30)) snprintf(out, sizeof out, "%.2f GB", double(bytes) / double(1ull << 30));
    else snprintf(out, sizeof out, "%.1f MB", double(bytes) / double(1u << 20));
    return out;
}

class Session {
public:
    Session(const MetaInfo& meta, const Options& opts, Observer* obs, std::string& err)
        : opts_(opts), obs_(obs), err_(err), meta_(meta), infoHash_(infoHashFromHex(meta.infoHashHex)),
          peerId_(makePeerId(opts.peerIdPrefix)), maxPeers_(size_t(std::max(1, opts.maxPeers))),
          connectMs_(uint64_t(std::max(1000, opts.timeoutMs))) {}
    ~Session() {
        peers_.clear(); // sockets antes da posse da rede (que é do chamador)
        for (OutFile& f : files_)
            if (f.fd >= 0) ::close(f.fd);
    }

    bool run() {
        started_ = nowMs();
        status_.totalBytes = meta_.totalSize;
        status_.rounds = unsigned(std::max(1, opts_.announceRounds));
        log("etapa=inicio tipo=" + std::string(meta_.pieceLength ? "torrent" : "magnet") +
            " trackers=" + std::to_string(meta_.announceList.size()) + " bytes=" + std::to_string(meta_.totalSize));
        if (!report()) return cancelled();
        if (meta_.pieceLength && !prepare()) return false;
        lastUseful_ = nowMs();
        while (!finished()) {
            const uint64_t now = nowMs();
            if (!report()) return cancelled();
            if (!findPeers(now)) return false;
            openConnections(now);
            waitAndRead();
            if (failure_ != Failure::None) return false;
            if (!metadataStep(nowMs())) return false;
            requestBlocks(nowMs());
            dropDead(nowMs());
            progress(nowMs());
            if (nowMs() - lastUseful_ > uint64_t(std::max(1000, opts_.stallMs)) && ready() > 0)
                return fail(prepared_ ? Failure::Stalled : Failure::Metadata,
                            prepared_ ? "Os peers pararam de enviar dados. Tente de novo mais tarde."
                                      : "Os peers não enviaram as informações do torrente. Tente um arquivo .torrent.");
        }
        for (OutFile& f : files_)
            if (fsync(f.fd) != 0) return diskError("gravar");
        status_.phase = Phase::Complete;
        status_.complete = true;
        status_.doneBytes = meta_.totalSize;
        status_.etaSeconds = 0;
        report();
        log("etapa=concluido bytes=" + std::to_string(meta_.totalSize) + " ms=" + std::to_string(nowMs() - started_) +
            " corrompidas=" + std::to_string(corrupt_));
        return true;
    }
    Failure failure() const { return failure_; }
    const MetaInfo& meta() const { return meta_; }

private:
    const Options& opts_;
    Observer* obs_;
    std::string& err_;
    MetaInfo meta_;
    const std::string infoHash_, peerId_;
    const size_t maxPeers_;
    const uint64_t connectMs_;
    Status status_;
    Failure failure_ = Failure::None;
    uint64_t started_ = 0, lastUseful_ = 0, lastLog_ = 0;
    // peers
    std::vector<std::unique_ptr<SessPeer>> peers_;
    std::vector<Candidate> candidates_;
    std::set<std::string> known_, banned_;
    size_t trackerAt_ = 0;
    uint64_t lastAnnounce_ = 0;
    unsigned handshakes_ = 0, connectFails_ = 0;
    std::string trackerError_;
    // metadados
    MetadataExchange exchange_;
    std::set<const SessPeer*> metaFrom_;
    int metaBad_ = 0;
    // peças
    bool prepared_ = false;
    size_t pieceCount_ = 0, doneCount_ = 0;
    std::vector<bool> done_;
    Scheduler sched_;
    std::vector<std::unique_ptr<ActivePiece>> active_;
    size_t activeBytes_ = 0;
    std::vector<OutFile> files_;
    uint64_t verified_ = 0, sinceSync_ = 0, corrupt_ = 0;
    // velocidade
    uint64_t windowAt_ = 0, windowBytes_ = 0;
    bool haveSpeed_ = false;

    void log(const std::string& textLine) const {
        sfm_diag::write("TORRENTE", textLine + " hash=" + meta_.infoHashHex.substr(0, 8));
    }
    bool fail(Failure why, const std::string& message) {
        failure_ = why;
        err_ = message;
        log("etapa=erro codigo=" + std::string(failureCode(why)) + " fase=" + phaseName(status_.phase) +
            " bytes=" + std::to_string(status_.doneBytes) + "/" + std::to_string(status_.totalBytes) +
            " peers=" + std::to_string(ready()) + " enderecos=" + std::to_string(known_.size()) +
            " handshakes=" + std::to_string(handshakes_) + " falhas_conexao=" + std::to_string(connectFails_) +
            " ms=" + std::to_string(nowMs() - started_) + " motivo=" + message);
        return false;
    }
    bool cancelled() {
        failure_ = Failure::Cancelled;
        err_ = "cancelado pelo usuário";
        log("etapa=cancelado fase=" + std::string(phaseName(status_.phase)) + " bytes=" +
            std::to_string(status_.doneBytes) + "/" + std::to_string(status_.totalBytes));
        return false;
    }
    bool diskError(const char* action) {
        const int code = errno;
        return fail(code == ENOSPC ? Failure::Space : Failure::Disk,
                    std::string("Não foi possível ") + action + " no microSD (" + strerror(code) + ").");
    }
    bool report() { return !obs_ || obs_->update(status_); }
    bool finished() const { return prepared_ && doneCount_ == pieceCount_; }
    size_t ready() const {
        return size_t(std::count_if(peers_.begin(), peers_.end(), [](const auto& p) { return p->handshaked; }));
    }

    // ---- busca de peers
    void addCandidates(const std::vector<Peer>& found) {
        for (const Peer& p : found) {
            const std::string key = p.ip + ":" + std::to_string(p.port);
            if (banned_.count(key)) continue;
            known_.insert(key);
            const auto same = [&](const Peer& o) { return o.ip == p.ip && o.port == p.port; };
            if (std::any_of(peers_.begin(), peers_.end(), [&](const auto& s) { return same(s->address); }) ||
                std::any_of(candidates_.begin(), candidates_.end(), [&](const Candidate& c) { return same(c.address); }) ||
                candidates_.size() >= kMaxCandidates)
                continue;
            candidates_.push_back({p, 0, 0});
        }
        status_.peersSeen = unsigned(known_.size());
    }
    // Consulta UM tracker por volta, só quando faltam peers.
    bool findPeers(uint64_t now) {
        if (!candidates_.empty() || ready() >= std::max<size_t>(1, maxPeers_ / 2)) return true;
        const size_t trackers = opts_.announceFn ? 1 : meta_.announceList.size();
        if (trackers == 0) return fail(Failure::Invalid, "Este torrente não informa nenhum tracker.");
        if (trackerAt_ >= trackers) {
            if (!peers_.empty()) { // ainda há conexões: renova a lista com calma
                if (now - lastAnnounce_ >= kReannounceMs) trackerAt_ = 0;
                else return true;
            } else if (status_.round >= status_.rounds) {
                if (known_.empty())
                    return fail(Failure::NoPeers, "Nenhum peer disponível para este torrente." +
                                (trackerError_.empty() ? std::string() : " Último erro: " + trackerError_ + "."));
                return fail(Failure::NoConnection, handshakes_ ? "Todos os peers encerraram a conexão. Tente de novo mais tarde."
                                                               : "Nenhum peer aceitou a conexão. Tente de novo mais tarde.");
            } else {
                status_.phase = prepared_ && verified_ ? Phase::Downloading : Phase::Trackers;
                if (now - lastAnnounce_ < uint64_t(std::max(0, opts_.announceRetryMs))) { sleepMs(50); return true; }
                ++status_.round;
                trackerAt_ = 0;
            }
        }
        if (!prepared_ || !verified_) status_.phase = Phase::Trackers;
        if (!report()) return cancelled();
        AnnounceResult found;
        std::string why;
        bool ok = true;
        const uint64_t begin = nowMs();
        std::string host = "injetado";
        if (opts_.announceFn) found.peers = opts_.announceFn(meta_);
        else {
            const std::string& url = meta_.announceList[trackerAt_];
            host = url.find("://") == std::string::npos ? "invalido" : splitHttp(url).host;
            ok = announceAny(url, meta_, peerId_, std::max(1000, opts_.trackerTimeoutMs), &opts_, found, why,
                             [this] { return report(); });
            if (!report()) return cancelled();
        }
        ++trackerAt_;
        lastAnnounce_ = nowMs();
        if (!ok) trackerError_ = why;
        uniquePeers(found.peers);
        status_.seedsTracker = std::max(status_.seedsTracker, found.seeds);
        status_.leechersTracker = std::max(status_.leechersTracker, found.leechers);
        log("etapa=tracker host=" + host + " resultado=" + (ok ? "ok" : "erro") + " peers=" + std::to_string(found.peers.size()) +
            " seeds=" + std::to_string(found.seeds) + " ms=" + std::to_string(lastAnnounce_ - begin) +
            (why.empty() ? "" : " motivo=" + why));
        // Embaralha: a ordem do tracker concentra todos nos mesmos endereços.
        for (size_t i = found.peers.size(); i > 1; --i) std::swap(found.peers[i - 1], found.peers[size_t(std::rand()) % i]);
        addCandidates(found.peers);
        return true;
    }
    void openConnections(uint64_t now) {
        size_t connecting = peers_.size() - ready();
        for (size_t i = 0; i < candidates_.size() && peers_.size() < maxPeers_ && connecting < kMaxConnecting;) {
            if (candidates_[i].notBefore > now) { ++i; continue; }
            const Candidate next = candidates_[i];
            candidates_.erase(candidates_.begin() + long(i));
            std::string why;
            auto conn = opts_.peerFactory ? opts_.peerFactory(next.address.ip, next.address.port, int(connectMs_), why)
                                          : tcpPeerConnect(next.address.ip, next.address.port, int(connectMs_), why);
            if (!conn) { ++connectFails_; continue; }
            auto peer = std::make_unique<SessPeer>();
            peer->conn = std::move(conn);
            peer->address = next.address;
            peer->attempts = next.attempts;
            peer->since = peer->lastBlock = peer->lastSend = now;
            peers_.push_back(std::move(peer));
            ++connecting;
        }
        if (!handshakes_ && !peers_.empty() && status_.phase == Phase::Trackers) status_.phase = Phase::Connecting;
    }

    // ---- entrada e saída
    void waitAndRead() {
        std::vector<pollfd> fds;
        std::vector<SessPeer*> order;
        bool synthetic = false;
        for (auto& p : peers_) {
            const int fd = p->conn->fd();
            if (fd < 0) { synthetic = true; continue; }
            const bool connecting = p->conn->link() == PeerConn::Link::Connecting;
            fds.push_back({fd, short((connecting ? 0 : POLLIN) | (p->conn->wantsWrite() ? POLLOUT : 0)), 0});
            order.push_back(p.get());
        }
        if (!fds.empty()) {
            if (poll(fds.data(), nfds_t(fds.size()), synthetic ? 0 : 50) < 0 && errno != EINTR) sleepMs(20);
        }
        bool moved = false;
        for (size_t i = 0; i < order.size(); ++i) {
            if (fds[i].revents & (POLLOUT | POLLERR | POLLHUP)) order[i]->conn->flush();
            serve(*order[i], (fds[i].revents & (POLLIN | POLLERR | POLLHUP)) != 0);
            if (failure_ != Failure::None) return;
        }
        if (synthetic)
            for (auto& p : peers_)
                if (p->conn->fd() < 0) { moved |= serve(*p, true); if (failure_ != Failure::None) return; }
        if (fds.empty() && !moved) sleepMs(synthetic ? 2 : 20);
    }
    void send(SessPeer& p, const std::string& bytes) {
        p.conn->send(bytes);
        p.lastSend = nowMs();
    }
    bool serve(SessPeer& p, bool readable) {
        if (p.conn->link() != PeerConn::Link::Ready) return false;
        if (!p.helloSent) {
            p.helloSent = true;
            send(p, text(encodeHandshake(infoHash_, peerId_)));
        }
        if (!readable) return false;
        bool any = false;
        for (int i = 0; i < 16 && p.conn->recv(p.rx, 0); ++i) {
            any = true;
            if (!consume(p)) { p.conn->close(); return true; }
            if (failure_ != Failure::None) return true;
        }
        return any;
    }
    // Lê as mensagens completas do buffer. false = peer fora do protocolo.
    bool consume(SessPeer& p) {
        if (!p.handshaked) {
            if (p.rx.size() < 68) return true;
            if (p.rx[0] != 19 || p.rx.compare(1, 19, "BitTorrent protocol") != 0 || p.rx.compare(28, 20, infoHash_) != 0)
                return false;
            const bool extended = (uint8_t(p.rx[25]) & 0x10) != 0;
            p.rxAt = 68;
            p.handshaked = true;
            ++handshakes_;
            p.lastBlock = nowMs();
            if (ready() == 1) lastUseful_ = nowMs(); // o tempo sem peers não conta como "parado"
            std::string hello = text(encodeInterested());
            if (extended) hello += text(MetadataExchange::encodeExtendedHandshake());
            send(p, hello);
            if (!prepared_) status_.phase = Phase::Metadata;
            else status_.phase = Phase::Downloading;
        }
        for (;;) {
            const size_t left = p.rx.size() - p.rxAt;
            if (left < 4) break;
            const uint32_t length = be32At(p.rx, p.rxAt);
            if (length > kMaxRx) return false;
            if (left < 4 + size_t(length)) break;
            if (length) {
                const uint8_t id = uint8_t(p.rx[p.rxAt + 4]);
                if (!handle(p, id, p.rx.data() + p.rxAt + 5, length - 1)) return false;
                if (failure_ != Failure::None) return true;
            }
            p.rxAt += 4 + size_t(length);
        }
        p.rx.erase(0, p.rxAt);
        p.rxAt = 0;
        return true;
    }
    bool handle(SessPeer& p, uint8_t id, const char* data, size_t size) {
        switch (id) {
            case MsgChoke: p.choked = true; releaseAsked(p); return true;
            case MsgUnchoke: p.choked = false; p.lastBlock = nowMs(); return true;
            case MsgHave: {
                if (size != 4) return false;
                const uint32_t index = be32At(std::string(data, 4), 0);
                if (index >= (prepared_ ? pieceCount_ : size_t(MetadataExchange::kMaxTotal / 20))) return false;
                if (p.has(index)) return true;
                if (p.have.size() <= index / 8) p.have.resize(index / 8 + 1, '\0');
                p.have[index / 8] = char(uint8_t(p.have[index / 8]) | (0x80 >> (index % 8)));
                if (prepared_) { sched_.addAvailability(index, +1); updateSeed(p); }
                return true;
            }
            case MsgBitfield:
                if (size > size_t(MetadataExchange::kMaxTotal / 20 / 8 + 1)) return false;
                if (prepared_) forgetAvailability(p);
                p.have.assign(data, size);
                return !prepared_ || adoptBitfield(p);
            case MsgPiece:
                if (size < 9) return false;
                return block(p, be32At(std::string(data, 8), 0), be32At(std::string(data, 8), 4), data + 8, size - 8);
            case MsgExtended: return size == 0 || extended(p, uint8_t(data[0]), std::string(data + 1, size - 1));
            default: return true; // request/cancel/port e extensões: nada a fazer
        }
    }

    // ---- metadados (BEP 9/10)
    bool extended(SessPeer& p, int sub, const std::string& body) {
        if (sub == 0) {
            size_t pos = 0;
            Bencode d;
            std::string why;
            if (!bencodeParse(body, pos, d, why)) return true;
            if (const Bencode* m = d.find("m"))
                if (const Bencode* um = m->find("ut_metadata"))
                    if (um->kind == Bencode::Kind::Int && um->i > 0 && um->i < 256) p.utMetaId = int(um->i);
            if (const Bencode* ms = d.find("metadata_size"))
                if (ms->kind == Bencode::Kind::Int && ms->i > 0 && ms->i <= MetadataExchange::kMaxTotal)
                    exchange_.setTotalSize(long(ms->i));
            return true;
        }
        if (sub != 1 || prepared_) return true; // 1 = o id que NÓS anunciamos
        int type = 0, piece = -1;
        long total = -1;
        std::string bytes, why;
        if (!MetadataExchange::decode(body, type, piece, total, bytes, why)) return true;
        if (type == 2) { p.metaPiece = -1; p.utMetaId = 0; return true; } // recusou: pede a outro
        if (type != 1 || piece != p.metaPiece) return true;               // só o que foi pedido
        if (total > 0) exchange_.setTotalSize(total);
        exchange_.addPiece(piece, bytes);
        if (exchange_.has(piece)) { metaFrom_.insert(&p); lastUseful_ = nowMs(); }
        p.metaPiece = -1;
        return true;
    }
    bool metadataStep(uint64_t now) {
        if (prepared_) return true;
        if (!exchange_.complete()) {
            for (auto& p : peers_) {
                if (!p->handshaked || !p->utMetaId) continue;
                if (p->metaPiece >= 0 && now - p->metaAt < 5000) continue;
                // Próxima peça que falta e que nenhum outro peer está buscando.
                const long total = exchange_.totalSize();
                const int count = total > 0 ? int((total + long(MetadataExchange::kPieceLen) - 1) / long(MetadataExchange::kPieceLen))
                                            : exchange_.nextRequest() + 1;
                for (int i = 0; i < count; ++i) {
                    if (exchange_.has(i) || std::any_of(peers_.begin(), peers_.end(), [&](const auto& o) {
                            return o != p && o->metaPiece == i && now - o->metaAt < 5000; }))
                        continue;
                    p->metaPiece = i;
                    p->metaAt = now;
                    send(*p, text(MetadataExchange::encodeRequest(p->utMetaId, i)));
                    break;
                }
            }
            return true;
        }
        Bencode info;
        size_t pos = 0;
        MetaInfo full;
        std::string why;
        if (sha1Hex(exchange_.infoDict()) != meta_.infoHashHex) {
            log("etapa=metadados-invalidos tentativa=" + std::to_string(metaBad_ + 1));
            if (++metaBad_ >= 3) return fail(Failure::Metadata, "As informações recebidas não conferem com o link.");
            for (auto& p : peers_)
                if (metaFrom_.count(p.get())) { ban(*p); p->conn->close(); }
            metaFrom_.clear();
            exchange_.reset();
            return true;
        }
        if (!bencodeParse(exchange_.infoDict(), pos, info, why) || !fillMetaFromInfo(info, full, why))
            return fail(Failure::Metadata, "As informações do torrente não são válidas (" + why + ").");
        full.infoHashHex = meta_.infoHashHex;
        full.announceList = meta_.announceList;
        meta_ = std::move(full);
        status_.totalBytes = meta_.totalSize;
        return prepare();
    }

    // ---- preparação dos arquivos
    bool prepare() {
        pieceCount_ = meta_.pieceHashes.size();
        if (opts_.resolved) *opts_.resolved = meta_;
        log("etapa=metadados-ok arquivo=" + meta_.name + " bytes=" + std::to_string(meta_.totalSize) +
            " arquivos=" + std::to_string(meta_.multiFile ? meta_.filePaths.size() : 1) + " pecas=" +
            std::to_string(pieceCount_) + " peca_bytes=" + std::to_string(meta_.pieceLength) +
            " ms=" + std::to_string(nowMs() - started_));
        done_.assign(pieceCount_, false);
        sched_.setPieceCount(pieceCount_);
        bool existed = false;
        if (!openFiles(existed)) return false;
        if (existed && !verifyExisting()) return false;
        prepared_ = true;
        for (auto& p : peers_)
            if (!p->have.empty() && !adoptBitfield(*p)) p->conn->close();
        lastUseful_ = nowMs();
        status_.phase = ready() ? Phase::Downloading : verified_ ? Phase::Connecting : status_.phase;
        status_.doneBytes = verified_;
        return true;
    }
    bool openFiles(bool& existed) {
        uint64_t allocated = 0;
        auto parents = [](const std::string& path) {
            for (size_t at = path.find('/'); at != std::string::npos; at = path.find('/', at + 1))
                if (at) mkdir(path.substr(0, at).c_str(), 0777);
        };
        uint64_t start = 0;
        if (meta_.multiFile) {
            std::string base = opts_.destination;
            if (base.back() != '/') base += '/';
            for (size_t i = 0; i < meta_.filePaths.size(); ++i) {
                files_.push_back({base + meta_.filePaths[i], -1, start, meta_.fileSizes[i]});
                start += meta_.fileSizes[i];
            }
        } else files_.push_back({opts_.destination, -1, 0, meta_.totalSize});
        std::vector<bool> fresh(files_.size(), true);
        for (size_t i = 0; i < files_.size(); ++i) {
            struct stat st {};
            if (stat(files_[i].path.c_str(), &st) != 0) continue;
            if (S_ISDIR(st.st_mode)) return fail(Failure::Disk, "Já existe uma pasta com o nome do arquivo de destino.");
            fresh[i] = false;
            existed |= st.st_size > 0;
            allocated += std::min<uint64_t>(uint64_t(st.st_size), files_[i].size);
        }
        // O tamanho de um magnet só é conhecido aqui: confere o espaço antes de criar.
        const size_t slash = opts_.destination.find_last_of('/', opts_.destination.size() - 2);
        struct statvfs vfs {};
        if (slash != std::string::npos && statvfs(opts_.destination.substr(0, slash + 1).c_str(), &vfs) == 0) {
            const uint64_t available = uint64_t(vfs.f_bavail) * uint64_t(vfs.f_frsize ? vfs.f_frsize : vfs.f_bsize);
            const uint64_t need = meta_.totalSize - std::min(allocated, meta_.totalSize);
            if (available < need)
                return fail(Failure::Space, "Espaço insuficiente: faltam " + sizeText(need - available) +
                            " no microSD. O download tem " + sizeText(meta_.totalSize) + ".");
        }
        for (size_t i = 0; i < files_.size(); ++i) {
            OutFile& f = files_[i];
            parents(f.path);
            if (!fresh[i]) f.fd = open(f.path.c_str(), O_RDWR);
            else if (f.size > sfm::storage::kSingleFileMax) f.fd = sfm::storage::createLargeFile(f.path.c_str(), O_RDWR);
            else f.fd = open(f.path.c_str(), O_RDWR | O_CREAT | O_EXCL, 0600);
            if (f.fd < 0) return diskError("criar o arquivo");
            if (ftruncate(f.fd, off_t(f.size)) != 0) {
                if (errno == ENOSPC) return diskError("reservar o espaço");
                log("etapa=reserva errno=" + std::to_string(errno)); // a escrita estende o arquivo
            }
            if (i % 16 == 0 && !report()) return cancelled();
        }
        return true;
    }
    // Aplica fn(fd, posição no arquivo, posição na peça, bytes) a cada trecho.
    template <class Fn> bool spans(uint64_t offset, uint64_t size, Fn fn) {
        for (const OutFile& f : files_) {
            const uint64_t lo = std::max(offset, f.start), hi = std::min(offset + size, f.start + f.size);
            if (hi > lo && !fn(f.fd, lo - f.start, lo - offset, hi - lo)) return false;
        }
        return true;
    }
    uint32_t pieceSize(size_t index) const {
        return uint32_t(std::min<uint64_t>(meta_.pieceLength, meta_.totalSize - uint64_t(index) * meta_.pieceLength));
    }
    bool verifyExisting() {
        status_.phase = Phase::Verifying;
        std::unique_ptr<uint8_t[]> buffer(new (std::nothrow) uint8_t[meta_.pieceLength]);
        if (!buffer) return fail(Failure::Memory, "Memória insuficiente para conferir o download anterior.");
        const uint64_t begin = nowMs();
        uint64_t checked = 0;
        for (size_t i = 0; i < pieceCount_; ++i) {
            const uint32_t size = pieceSize(i);
            const bool read = spans(uint64_t(i) * meta_.pieceLength, size, [&](int fd, uint64_t at, uint64_t in, uint64_t n) {
                if (lseek(fd, off_t(at), SEEK_SET) < 0) return false;
                while (n) {
                    const ssize_t got = ::read(fd, buffer.get() + in, size_t(n));
                    if (got < 0 && errno == EINTR) continue;
                    if (got <= 0) return false;
                    in += uint64_t(got); n -= uint64_t(got);
                }
                return true;
            });
            if (read && sha1Raw(buffer.get(), size) == meta_.pieceHashes[i]) { done_[i] = true; ++doneCount_; verified_ += size; }
            checked += size;
            status_.doneBytes = checked;
            if (!report()) return cancelled();
        }
        log("etapa=verificacao aproveitados=" + std::to_string(verified_) + "/" + std::to_string(meta_.totalSize) +
            " ms=" + std::to_string(nowMs() - begin));
        return true;
    }

    // ---- disponibilidade
    void forgetAvailability(SessPeer& p) {
        for (size_t i = 0; i < pieceCount_; ++i)
            if (p.has(i)) sched_.addAvailability(i, -1);
    }
    bool adoptBitfield(SessPeer& p) {
        const size_t want = (pieceCount_ + 7) / 8;
        if (p.have.size() > want) { p.have.clear(); return false; }
        p.have.resize(want, '\0');
        for (size_t i = 0; i < pieceCount_; ++i)
            if (p.has(i)) sched_.addAvailability(i, +1);
        updateSeed(p);
        return true;
    }
    void updateSeed(SessPeer& p) {
        p.seed = true;
        for (size_t i = 0; i < pieceCount_ && p.seed; ++i) p.seed = p.has(i);
    }

    // ---- blocos
    ActivePiece* findActive(uint32_t index) {
        for (auto& a : active_)
            if (a->index == index) return a.get();
        return nullptr;
    }
    void releaseAsked(SessPeer& p) {
        for (const Asked& a : p.asked)
            if (ActivePiece* piece = findActive(a.piece))
                if (piece->state[a.block] == ActivePiece::Requested) piece->state[a.block] = ActivePiece::Missing;
        p.asked.clear();
    }
    ActivePiece* startPiece(const SessPeer& p) {
        if (!active_.empty() && activeBytes_ + meta_.pieceLength > opts_.pieceMemory) return nullptr;
        std::vector<bool> skip = done_;
        for (const auto& a : active_) skip[a->index] = true;
        bool any = false;
        for (size_t i = 0; i < pieceCount_; ++i) {
            if (!skip[i] && !p.has(i)) skip[i] = true;
            any |= !skip[i];
        }
        if (!any) return nullptr;
        const int pick = sched_.pickRarest(skip, unsigned(std::rand()));
        if (pick < 0) return nullptr;
        const uint32_t size = pieceSize(size_t(pick));
        auto piece = std::make_unique<ActivePiece>();
        piece->index = uint32_t(pick);
        piece->size = size;
        piece->data.reset(new (std::nothrow) uint8_t[size]);
        if (!piece->data) {
            if (active_.empty()) fail(Failure::Memory, "Memória insuficiente para este torrente. Feche e abra o aplicativo.");
            return nullptr;
        }
        const size_t blocks = (size + kBlockLen - 1) / kBlockLen;
        piece->state.assign(blocks, ActivePiece::Missing);
        piece->at.assign(blocks, 0);
        activeBytes_ += size;
        active_.push_back(std::move(piece));
        return active_.back().get();
    }
    void requestBlocks(uint64_t now) {
        if (!prepared_) return;
        for (auto& holder : peers_) {
            SessPeer& p = *holder;
            if (!p.handshaked || p.choked || p.have.empty() || p.conn->link() != PeerConn::Link::Ready) continue;
            std::string batch;
            auto ask = [&](ActivePiece& a, uint32_t block) {
                a.state[block] = ActivePiece::Requested;
                a.at[block] = now;
                if (p.asked.empty()) p.lastBlock = now; // o prazo conta a partir do pedido
                p.asked.push_back({a.index, block});
                batch += text(encodeRequest(a.index, block * kBlockLen, a.blockSize(block)));
            };
            auto fill = [&](ActivePiece& a) {
                for (uint32_t b = 0; b < a.state.size() && p.asked.size() < kPipeline; ++b)
                    if (a.state[b] == ActivePiece::Missing) ask(a, b);
            };
            for (auto& a : active_)
                if (p.asked.size() < kPipeline && p.has(a->index)) fill(*a);
            while (p.asked.size() < kPipeline) {
                ActivePiece* fresh = startPiece(p);
                if (!fresh) break;
                fill(*fresh);
            }
            if (failure_ != Failure::None) return;
            if (p.asked.empty()) // nada livre: repete blocos que outro peer está demorando a mandar
                for (auto& a : active_) {
                    if (!p.has(a->index)) continue;
                    for (uint32_t b = 0; b < a->state.size() && p.asked.size() < kPipeline; ++b)
                        if (a->state[b] == ActivePiece::Requested && now - a->at[b] > kDuplicateMs) ask(*a, b);
                }
            if (!batch.empty()) send(p, batch);
        }
    }
    bool block(SessPeer& p, uint32_t index, uint32_t begin, const char* data, size_t size) {
        const uint32_t at = begin / kBlockLen;
        const auto asked = std::find_if(p.asked.begin(), p.asked.end(),
                                        [&](const Asked& a) { return a.piece == index && a.block == at; });
        if (asked == p.asked.end()) return true; // não pedido, ou atrasado depois de um choke
        p.asked.erase(asked);
        ActivePiece* a = findActive(index);
        if (!a || begin % kBlockLen || size != a->blockSize(at)) return !a;
        p.lastBlock = lastUseful_ = nowMs();
        status_.phase = Phase::Downloading;
        windowBytes_ += size;
        if (a->state[at] == ActivePiece::Done) return true;
        memcpy(a->data.get() + begin, data, size);
        a->state[at] = ActivePiece::Done;
        a->received += uint32_t(size);
        a->from.insert(&p);
        if (a->received == a->size) completePiece(a);
        return true;
    }
    void completePiece(ActivePiece* a) {
        const uint32_t index = a->index;
        if (sha1Raw(a->data.get(), a->size) != meta_.pieceHashes[index]) {
            ++corrupt_;
            log("etapa=peca-corrompida indice=" + std::to_string(index) + " peers=" + std::to_string(a->from.size()));
            for (auto& p : peers_)
                if (a->from.count(p.get()) && ++p->bad >= 3) { ban(*p); p->conn->close(); }
            a->received = 0;
            a->from.clear();
            a->state.assign(a->state.size(), ActivePiece::Missing);
            return;
        }
        const bool ok = spans(uint64_t(index) * meta_.pieceLength, a->size, [&](int fd, uint64_t at, uint64_t in, uint64_t n) {
            if (lseek(fd, off_t(at), SEEK_SET) < 0) return false;
            while (n) {
                const ssize_t w = ::write(fd, a->data.get() + in, size_t(n));
                if (w < 0 && errno == EINTR) continue;
                if (w <= 0) { if (w == 0) errno = ENOSPC; return false; }
                in += uint64_t(w); n -= uint64_t(w);
            }
            return true;
        });
        if (!ok) { diskError("gravar"); return; }
        done_[index] = true;
        ++doneCount_;
        verified_ += a->size;
        status_.round = 1; // voltou a andar: as rodadas de busca recomeçam
        sinceSync_ += a->size;
        if (sinceSync_ >= (64u << 20)) {
            for (const OutFile& f : files_) fsync(f.fd);
            sinceSync_ = 0;
        }
        activeBytes_ -= a->size;
        active_.erase(std::find_if(active_.begin(), active_.end(), [&](const auto& o) { return o.get() == a; }));
    }

    // ---- manutenção
    void ban(const SessPeer& p) { banned_.insert(p.address.ip + ":" + std::to_string(p.address.port)); }
    void dropDead(uint64_t now) {
        for (size_t i = 0; i < peers_.size();) {
            SessPeer& p = *peers_[i];
            const bool dead = p.conn->link() == PeerConn::Link::Dead;
            const bool late = !p.handshaked && now - p.since > connectMs_;
            const bool snubbed = !p.asked.empty() && now - p.lastBlock > kSnubMs;
            const bool idle = p.handshaked && p.choked && !candidates_.empty() && now - p.lastBlock > 2 * kSnubMs;
            if (!dead && !late && !snubbed && !idle) {
                if (p.handshaked && now - p.lastSend > kKeepAliveMs) send(p, std::string(4, '\0'));
                ++i;
                continue;
            }
            releaseAsked(p);
            if (prepared_) forgetAvailability(p);
            for (auto& a : active_) a->from.erase(&p);
            metaFrom_.erase(&p);
            if (!p.handshaked) ++connectFails_;
            const std::string key = p.address.ip + ":" + std::to_string(p.address.port);
            if (p.handshaked && p.attempts < 5 && !banned_.count(key)) // era bom: tenta de novo depois
                candidates_.push_back({p.address, now + 5000u * unsigned(p.attempts + 1), p.attempts + 1});
            p.conn->close();
            peers_.erase(peers_.begin() + long(i));
        }
    }
    void progress(uint64_t now) {
        uint64_t partial = 0;
        for (const auto& a : active_) partial += a->received;
        if (prepared_) status_.doneBytes = verified_ + partial;
        status_.peersConnected = unsigned(ready());
        status_.seedsConnected = unsigned(std::count_if(peers_.begin(), peers_.end(),
                                                        [](const auto& p) { return p->handshaked && p->seed; }));
        if (!windowAt_) windowAt_ = now;
        if (now - windowAt_ >= 1000) {
            const double instant = double(windowBytes_) * 1000.0 / double(now - windowAt_);
            status_.speedBps = haveSpeed_ ? status_.speedBps * 0.6 + instant * 0.4 : instant;
            haveSpeed_ = haveSpeed_ || windowBytes_ > 0;
            if (status_.speedBps < 1) status_.speedBps = 0;
            windowAt_ = now;
            windowBytes_ = 0;
            status_.etaSeconds = prepared_ && status_.speedBps >= 1024
                ? int64_t(double(meta_.totalSize - status_.doneBytes) / status_.speedBps) : -1;
        }
        if (now - lastLog_ >= kLogMs) {
            lastLog_ = now;
            log("etapa=progresso fase=" + std::string(phaseName(status_.phase)) + " bytes=" + std::to_string(status_.doneBytes) +
                "/" + std::to_string(status_.totalBytes) + " pct=" +
                std::to_string(status_.totalBytes ? status_.doneBytes * 100 / status_.totalBytes : 0) +
                " bps=" + std::to_string(uint64_t(status_.speedBps)) + " peers=" + std::to_string(status_.peersConnected) +
                " seeds=" + std::to_string(status_.seedsConnected) + " enderecos=" + std::to_string(known_.size()) +
                " rodada=" + std::to_string(status_.round) + "/" + std::to_string(status_.rounds));
        }
    }
};

} // namespace

bool download(const MetaInfo& meta, const Options& opts, Observer* obs, std::string& err) {
    err.clear();
    Failure local = Failure::None;
    Failure& failure = opts.failure ? *opts.failure : local;
    failure = Failure::None;
    auto refuse = [&](Failure why, const std::string& message) {
        failure = why;
        err = message;
        sfm_diag::write("TORRENTE", "etapa=erro codigo=" + std::string(failureCode(why)) + " fase=preparo motivo=" + message);
        return false;
    };
    if (meta.infoHashHex.size() != 40) return refuse(Failure::Invalid, "O link não tem um identificador válido.");
    if (meta.announceList.empty() && !opts.announceFn) return refuse(Failure::Invalid, "Este torrente não informa nenhum tracker.");
    if (opts.destination.size() < 2) return refuse(Failure::Invalid, "Pasta de destino inválida.");
    // A posse da rede cobre a sessão inteira e só cai depois que todos os
    // sockets fecharam (a Session é destruída antes da Lease).
    sfm::net::Lease lease(sfm::net::Client::Torrent);
    if (!lease.ok()) return refuse(Failure::Network, "Sem rede. Confira o Wi-Fi do Switch.");
    Session session(meta, opts, obs, err);
    const bool ok = session.run();
    failure = session.failure();
    return ok;
}

} // namespace sfm::net::torrent
