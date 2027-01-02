// Switch File Manager — camada de rede da loja (ver store/catalog_net.h).
// Sockets simples no host e no NRO (mesmo padrão do torrent_net.cpp); para
// https no NRO, o serviço SSL do libnx (sslInitialize/sslCreateContext/
// sslContextCreateConnection...) igual ao gdrive.cpp.
#include "store/catalog_net.h"

#include "network/io_wait.h"
#include "network/socket_runtime.h"
#include "security/sha256.h"

#include "sfm_diag.h"

#include <algorithm>
#include <arpa/inet.h>
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fcntl.h>
#include <functional>
#include <mutex>
#include <netdb.h>
#include <netinet/in.h>
#include <poll.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#if defined(__SWITCH__) && !defined(HOST_TEST)
#include <switch.h>
#endif

namespace sfm::store {
namespace {

#ifndef HOST_TEST
// Só o ramo SSL do NRO usa relógio (deadline de leitura).
uint64_t nowMs() {
    timespec ts{};
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return uint64_t(ts.tv_sec) * 1000 + uint64_t(ts.tv_nsec / 1000000);
}
#endif

std::string lower(std::string s) {
    for (char& c : s) c = char(std::tolower((unsigned char)(c)));
    return s;
}

std::string trim(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && std::isspace((unsigned char)(s[a]))) ++a;
    while (b > a && std::isspace((unsigned char)(s[b - 1]))) --b;
    return s.substr(a, b - a);
}

// ---- URL mínima (http/https)
struct UrlParts {
    std::string scheme, host, path;
    unsigned port = 0;
};

bool splitUrl(const std::string& url, UrlParts& p, std::string& err) {
    const size_t sep = url.find("://");
    if (sep == std::string::npos) { err = "loja: url inválida: " + url; return false; }
    p = UrlParts{};
    p.scheme = url.substr(0, sep);
    if (p.scheme != "http" && p.scheme != "https") {
        err = "loja: esquema não suportado: " + p.scheme;
        return false;
    }
    const size_t rest = sep + 3;
    const size_t slash = url.find('/', rest);
    const std::string hostport = url.substr(rest, slash == std::string::npos ? std::string::npos : slash - rest);
    p.path = slash == std::string::npos ? "/" : url.substr(slash);
    const size_t colon = hostport.find(':');
    if (colon != std::string::npos) {
        p.host = hostport.substr(0, colon);
        p.port = unsigned(strtoul(hostport.c_str() + colon + 1, nullptr, 10));
    } else {
        p.host = hostport;
    }
    if (p.port == 0) p.port = p.scheme == "https" ? 443u : 80u;
    if (p.host.empty()) { err = "loja: url sem host: " + url; return false; }
    return true;
}

std::string headerValue(const std::string& headers, const std::string& name) {
    const std::string key = lower(name);
    size_t pos = 0;
    while (pos < headers.size()) {
        size_t lineEnd = headers.find("\r\n", pos);
        if (lineEnd == std::string::npos) lineEnd = headers.size();
        const std::string line = headers.substr(pos, lineEnd - pos);
        const size_t colon = line.find(':');
        if (colon != std::string::npos) {
            std::string k = lower(line.substr(0, colon));
            k = trim(k);
            if (k == key) return trim(line.substr(colon + 1));
        }
        pos = lineEnd + 2;
    }
    return "";
}

// Valor inteiro de um cabeçalho HTTP (case-insensitive); -1 quando ausente/parseável.
long long headerNumber(const std::string& headers, const std::string& name) {
    size_t pos = 0;
    while (pos < headers.size()) {
        size_t lineEnd = headers.find("\r\n", pos);
        if (lineEnd == std::string::npos) lineEnd = headers.size();
        const std::string line = headers.substr(pos, lineEnd - pos);
        const size_t colon = line.find(':');
        if (colon != std::string::npos) {
            if (lower(trim(line.substr(0, colon))) == name) {
                const std::string v = trim(line.substr(colon + 1));
                char* end = nullptr;
                const long long n = strtoll(v.c_str(), &end, 10);
                if (end != v.c_str() && !v.empty()) return n;
            }
        }
        pos = lineEnd + 2;
    }
    return -1;
}

// Corpo chunked completo quando todos os chunks foram recebidos até o 0 final.
bool chunkedComplete(const std::string& raw) {
    const size_t hdrEnd = raw.find("\r\n\r\n");
    if (hdrEnd == std::string::npos) return false;
    size_t pos = hdrEnd + 4;
    for (;;) {
        const size_t crlf = raw.find("\r\n", pos);
        if (crlf == std::string::npos) return false;
        std::string sizeLine = raw.substr(pos, crlf - pos);
        const size_t semi = sizeLine.find(';');
        if (semi != std::string::npos) sizeLine = sizeLine.substr(0, semi);
        char* end = nullptr;
        const unsigned long n = strtoul(sizeLine.c_str(), &end, 16);
        if (end == sizeLine.c_str() || sizeLine.empty()) return false;
        if (n == 0) {
            // Chunk final: depois dele tem de vir "\r\n" (sem trailers) ou
            // "\r\n<trailers>\r\n" — qualquer um dos dois encerra o corpo.
            const size_t after = crlf + 2;
            return raw.size() >= after + 2 &&
                   (raw.compare(after, 2, "\r\n") == 0 || raw.find("\r\n\r\n", after) != std::string::npos);
        }
        const size_t bodyStart = crlf + 2;
        if (raw.size() < bodyStart + n + 2) return false; // corpo + CRLF faltando
        pos = bodyStart + n + 2;
    }
}

// Tira as marcações de tamanho do corpo chunked. Se não parsear, devolve como veio.
std::string dechunk(const std::string& body) {
    std::string out;
    size_t pos = 0;
    for (;;) {
        const size_t crlf = body.find("\r\n", pos);
        if (crlf == std::string::npos) return out.empty() ? body : out;
        std::string sizeLine = body.substr(pos, crlf - pos);
        const size_t semi = sizeLine.find(';');
        if (semi != std::string::npos) sizeLine = sizeLine.substr(0, semi);
        char* end = nullptr;
        const unsigned long n = strtoul(sizeLine.c_str(), &end, 16);
        if (end == sizeLine.c_str() || sizeLine.empty()) return out.empty() ? body : out;
        if (n == 0) break;
        const size_t bodyStart = crlf + 2;
        if (body.size() < bodyStart + n) return out.empty() ? body : out;
        out.append(body, bodyStart, n);
        pos = bodyStart + n + 2; // pula dados + CRLF do chunk
    }
    return out;
}

// Critério de término que não depende do fechamento: cabeçalhos completos e
// (Content-Length atingido ou chunked terminando no chunk 0). Sem informação
// de tamanho devolve false — aí o ramo encerra no EOF (read 0 / out 0).
bool responseComplete(const std::string& raw) {
    const size_t hdrEnd = raw.find("\r\n\r\n");
    if (hdrEnd == std::string::npos) return false;
    const std::string headers = raw.substr(0, hdrEnd);
    const long long cl = headerNumber(headers, "content-length");
    if (cl >= 0) return raw.size() >= size_t(hdrEnd + 4 + size_t(cl));
    const std::string te = lower(headerValue(headers, "Transfer-Encoding"));
    if (te.find("chunked") != std::string::npos) return chunkedComplete(raw);
    return false;
}

int statusCode(const std::string& firstLine) {
    const size_t sp = firstLine.find(' ');
    if (sp == std::string::npos) return 0;
    return atoi(firstLine.c_str() + sp + 1);
}

struct HttpResp {
    int status = 0;
    std::string headers, body;
};

// Divide "cabeçalhos\r\n\r\ncorpo" e extrai status + cabeçalhos + corpo.
bool splitResponse(const std::string& raw, HttpResp& resp, std::string& err) {
    const size_t hdrEnd = raw.find("\r\n\r\n");
    if (hdrEnd == std::string::npos) { err = "loja: resposta sem cabeçalhos"; return false; }
    resp.headers = raw.substr(0, hdrEnd);
    const size_t lineEnd = resp.headers.find("\r\n");
    resp.status = statusCode(lineEnd == std::string::npos ? resp.headers : resp.headers.substr(0, lineEnd));
    resp.body = raw.substr(hdrEnd + 4);
    // Conexão encerrada antes da hora: uma capa pela metade iria para o cartão.
    const long long declared = headerNumber(resp.headers, "content-length");
    if (declared >= 0 && resp.body.size() < size_t(declared)) { err = "loja: resposta incompleta"; return false; }
    // chunked: remove as marcações de tamanho para o corpo virar o JSON puro.
    if (lower(headerValue(resp.headers, "Transfer-Encoding")).find("chunked") != std::string::npos)
        resp.body = dechunk(resp.body);
    return true;
}

#ifndef HOST_TEST
std::string rcHex(Result rc) {
    char code[16];
    snprintf(code, sizeof code, "0x%08X", unsigned(rc));
    return code;
}

bool g_storeSslUp = false;
SslContext g_storeSslCtx{};
std::mutex g_storeSslLock; // catálogo e capas pedem ao mesmo tempo

bool sslInitOnce(std::string& err) {
    std::lock_guard<std::mutex> guard(g_storeSslLock);
    if (g_storeSslUp) return true;
    Result rc = sslInitialize(3);
    if (R_FAILED(rc)) { err = "loja: falha ao iniciar SSL (" + rcHex(rc) + ")"; return false; }
    rc = sslCreateContext(&g_storeSslCtx, SslVersion_Auto);
    if (R_FAILED(rc)) {
        sslExit();
        err = "loja: falha ao criar contexto SSL (" + rcHex(rc) + ")";
        return false;
    }
    g_storeSslUp = true;
    return true;
}
#endif

// GET via socket simples; no NRO, https usa o SSL do libnx (NonBlocking +
// polling curto, mesmo serviço do gdrive.cpp).
bool socketGet(const UrlParts& p, HttpResp& resp, std::string& err, int timeoutMs, const FetchHooks& hooks) {
    // No NRO o socket() só funciona depois do socketInitialize() do libnx. A
    // posse é contada: a tela e as capas usam a rede ao mesmo tempo, e o fim de
    // um pedido não pode desligar a rede do outro.
    const sfm::net::Lease lease(sfm::net::Client::Store);
    if (!lease.ok()) {
        err = "loja: rede não inicializou (" + lease.error() + ")";
        return false;
    }
    uint64_t expected = 0; // corpo declarado; 0 = ainda não se sabe
    auto advance = [&](const std::string& raw) {
        if (!hooks.progress) return true;
        const size_t head = expected ? 0 : raw.substr(0, 16384).find("\r\n\r\n");
        if (!expected && head != std::string::npos)
            expected = uint64_t(std::max(0LL, headerNumber(raw.substr(0, head), "content-length")));
        if (hooks.progress(raw.size(), expected)) return true;
        err = "cancelado";
        return false;
    };

    struct addrinfo hints{};
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    addrinfo* res = nullptr;
    char ps[16];
    snprintf(ps, sizeof ps, "%u", p.port);
    if (getaddrinfo(p.host.c_str(), ps, &hints, &res) != 0 || !res) {
        err = "loja: DNS falhou para " + p.host;
        return false;
    }
    int fd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (fd < 0) {
        freeaddrinfo(res);
        err = "loja: socket falhou (" + std::string(strerror(errno)) + ")";
        return false;
    }
    struct timeval tv{};
    tv.tv_sec = timeoutMs / 1000;
    tv.tv_usec = (timeoutMs % 1000) * 1000;
    setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof tv);
    setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof tv);
    // Conexão com prazo: um espelho mudo não pode segurar o cancelamento nem a
    // saída do aplicativo. Depois o socket volta ao modo normal.
    const int flags = fcntl(fd, F_GETFL, 0);
    fcntl(fd, F_SETFL, flags | O_NONBLOCK);
    bool connected = connect(fd, res->ai_addr, res->ai_addrlen) == 0;
    const bool pending = !connected && errno == EINPROGRESS;
    freeaddrinfo(res);
    for (int waited = 0; pending && !connected && waited < timeoutMs; waited += 200) {
        if (!advance({})) { close(fd); return false; }
        pollfd p1{fd, POLLOUT, 0};
        if (poll(&p1, 1, 200) <= 0) continue;
        int error = 0;
        socklen_t size = sizeof error;
        if (getsockopt(fd, SOL_SOCKET, SO_ERROR, &error, &size) != 0 || error) break;
        connected = true;
    }
    fcntl(fd, F_SETFL, flags);
    if (!connected) {
        close(fd);
        err = "loja: conexão falhou com " + p.host;
        return false;
    }

    std::string portSuffix = (p.port == 80 || p.port == 443)
        ? std::string() : ":" + std::to_string(p.port);
    const std::string req = "GET " + p.path + " HTTP/1.1\r\nHost: " + p.host + portSuffix +
        "\r\nUser-Agent: SwitchFileManager/0.18 (loja)"
        "\r\nAccept: */*\r\nConnection: close\r\n\r\n";

    std::string raw;
#ifndef HOST_TEST
    if (p.scheme == "https") {
        // Padrão do gdrive.cpp/update_http.cpp: NoNonBlocking, o libnx devolve
        // WouldBlock (0x1987B) enquanto negocia — sfm::net::waitIo repete só
        // WouldBlock até o Result final (handshake 15 s; leitura/escrita 5 s).
        if (!sslInitOnce(err)) {
            sfm_diag::write("REDE", "etapa=loja-ssl-init falhou: " + err);
            close(fd);
            return false;
        }
        SslConnection ssl;
        Result rc = sslContextCreateConnection(&g_storeSslCtx, &ssl);
        if (R_FAILED(rc)) {
            close(fd);
            err = "loja: conexão SSL falhou (" + rcHex(rc) + ")";
            sfm_diag::write("REDE", "etapa=loja-contexto " + rcHex(rc));
            return false;
        }
        const int sslfd = socketSslConnectionSetSocketDescriptor(&ssl, fd);
        if (sslfd < 0 && errno != ENOENT) {
            err = "loja: socket SSL (" + std::string(strerror(errno)) + ")";
            sfm_diag::write("REDE", "etapa=loja-socket-ssl errno=" + std::to_string(errno));
            sslConnectionClose(&ssl);
            close(fd);
            return false;
        }
        rc = sslConnectionSetHostName(&ssl, p.host.c_str(), u32(p.host.size()));
        if (R_FAILED(rc)) {
            err = "loja: SSL hostname (" + rcHex(rc) + ")";
            sfm_diag::write("REDE", "etapa=loja-ssl-hostname " + rcHex(rc));
            sslConnectionClose(&ssl);
            if (sslfd >= 0) close(sslfd);
            close(fd);
            return false;
        }
        rc = sslConnectionSetVerifyOption(&ssl, SslVerifyOption_PeerCa | SslVerifyOption_HostName |
                                                      SslVerifyOption_DateCheck);
        if (R_FAILED(rc)) {
            err = "loja: SSL verificação (" + rcHex(rc) + ")";
            sfm_diag::write("REDE", "etapa=loja-ssl-verify " + rcHex(rc));
            sslConnectionClose(&ssl);
            if (sslfd >= 0) close(sslfd);
            close(fd);
            return false;
        }
        rc = sslConnectionSetIoMode(&ssl, SslIoMode_NonBlocking);
        if (R_FAILED(rc)) {
            err = "loja: SSL modo (" + rcHex(rc) + ")";
            sfm_diag::write("REDE", "etapa=loja-ssl-iomode " + rcHex(rc));
            sslConnectionClose(&ssl);
            if (sslfd >= 0) close(sslfd);
            close(fd);
            return false;
        }
        // certs é u32 (mesmo tipo/chamada do gdrive.cpp).
        u32 sz = 0, certs = 0;
        rc = sfm::net::waitIo([&] { return sslConnectionDoHandshake(&ssl, &sz, &certs, NULL, 0); },
                              [&] { return advance(raw); }, 15000);
        if (R_FAILED(rc)) {
            err = "loja: handshake SSL falhou (" + rcHex(rc) + ")";
            sfm_diag::write("REDE", "etapa=loja-handshake " + rcHex(rc) + " host=" + p.host);
            sslConnectionClose(&ssl);
            if (sslfd >= 0) close(sslfd);
            close(fd);
            return false;
        }
        // Escreve o pedido em pedaços via waitIo (5 s por chamada).
        size_t sent = 0;
        bool ok = true;
        while (sent < req.size()) {
            u32 out = 0;
            const size_t chunk = (std::min)(req.size() - sent, size_t(1 << 20));
            Result wrc = sfm::net::waitIo(
                [&] { return sslConnectionWrite(&ssl, req.data() + sent, u32(chunk), &out); },
                [&] { return advance(raw); }, 5000);
            if (R_FAILED(wrc)) {
                ok = false;
                err = "loja: escrita SSL falhou (" + rcHex(wrc) + ")";
                sfm_diag::write("REDE", "etapa=loja-ssl-write " + rcHex(wrc));
                break;
            }
            if (out == 0) {
                ok = false;
                err = "loja: escrita SSL devolveu 0";
                sfm_diag::write("REDE", "etapa=loja-ssl-write out=0");
                break;
            }
            sent += out;
        }
        // Lê até o fim: waitIo por chamada (5 s). Términos válidos:
        // resposta completa (Content-Length/chunked), EOF (out=0 de sucesso
        // com dados já recebidos — peer fechou, pedido vai com Connection:
        // close) ou deadline geral. Caminho sem dados dorme 5 ms (sem spin seco).
        const uint64_t deadline = nowMs() + timeoutMs;
        while (ok) {
            char buf[16384];
            u32 out = 0;
            Result rrc = sfm::net::waitIo([&] { return sslConnectionRead(&ssl, buf, u32(sizeof buf), &out); },
                                          [&] { return advance(raw); }, 5000);
            if (R_FAILED(rrc)) {
                ok = false;
                err = "loja: leitura SSL falhou (" + rcHex(rrc) + ")";
                sfm_diag::write("REDE", "etapa=loja-ssl-read " + rcHex(rrc));
                break;
            }
            if (out > 0) {
                raw.append(buf, out);
                if (raw.size() > (32u << 20)) { err = "loja: resposta grande demais"; ok = false; break; }
                if (!advance(raw)) { ok = false; break; }
                if (responseComplete(raw)) break; // resposta inteira em raw: sucesso
            } else if (!raw.empty()) {
                break; // out=0 de sucesso com dados = EOF (peer fechou a conexão)
            } else if (nowMs() > deadline) {
                // Diagnóstico: bytes já recebidos + primeira linha HTTP servem
                // para separar "servidor não mandou nada" de "resposta chegou".
                std::string firstLine = raw;
                const size_t nl = raw.find("\r\n");
                if (nl != std::string::npos) firstLine = raw.substr(0, nl);
                if (firstLine.size() > 48) firstLine.resize(48);
                err = "loja: timeout SSL em " + p.host;
                sfm_diag::write("REDE", "etapa=loja-ssl-timeout host=" + p.host +
                                        " bytes=" + std::to_string(raw.size()) +
                                        " primeira=" + firstLine);
                ok = false;
                break;
            } else {
                usleep(5000); // ainda sem dados: espera um pouco e tenta de novo
            }
        }
        sslConnectionClose(&ssl);
        if (sslfd >= 0) close(sslfd);
        close(fd);
        if (!ok) {
            if (err.empty()) err = "loja: leitura SSL falhou em " + p.host;
            return false;
        }
    } else
#endif
    {
        if (::write(fd, req.data(), req.size()) != ssize_t(req.size())) {
            close(fd);
            err = "loja: envio falhou";
            return false;
        }
        char buf[16384];
        for (;;) {
            const ssize_t n = ::read(fd, buf, sizeof buf);
            if (n < 0) {
                close(fd);
                err = "loja: leitura falhou/timeout em " + p.host;
                return false;
            }
            if (n == 0) break; // peer fechou (Connection: close)
            raw.append(buf, size_t(n));
            if (raw.size() > (32u << 20)) {
                close(fd);
                err = "loja: resposta grande demais";
                return false;
            }
            if (!advance(raw)) { close(fd); return false; }
            if (responseComplete(raw)) break; // Content-Length/chunked satisfeito
        }
        close(fd);
    }
    return splitResponse(raw, resp, err);
}

// Resolve Location absoluto ou relativo ("/caminho") contra a url atual —
// preservando porta não padrão (espelhos locais usam porta efêmera).
std::string resolveLocation(const std::string& current, const std::string& loc) {
    if (loc.compare(0, 7, "http://") == 0 || loc.compare(0, 8, "https://") == 0) return loc;
    UrlParts p;
    std::string err;
    if (!splitUrl(current, p, err)) return loc; // best effort
    if (!loc.empty() && loc[0] == '/') {
        const unsigned defaultPort = p.scheme == "https" ? 443u : 80u;
        std::string base = p.scheme + "://" + p.host;
        if (p.port != defaultPort) base += ":" + std::to_string(p.port);
        return base + loc;
    }
    return current;
}

} // namespace

std::string sha256Hex(const std::string& data) {
#if defined(__SWITCH__) && !defined(HOST_TEST)
    // Instruções do processador: conferir os 22 MB do catálogo fica barato.
    uint8_t digest[32];
    sha256CalculateHash(digest, data.data(), data.size());
    static const char* hex = "0123456789abcdef";
    std::string out;
    for (uint8_t b : digest) { out += hex[b >> 4]; out += hex[b & 15]; }
    return out;
#else
    security::Sha256 h;
    h.update(reinterpret_cast<const uint8_t*>(data.data()), data.size());
    return h.finish();
#endif
}

bool httpFetch(const std::string& url, std::string& body, std::string& err, int timeoutMs,
               const FetchHooks& hooks) {
    if (hooks.status) *hooks.status = 0;
    if (hooks.retryAfter) *hooks.retryAfter = 0;
    std::string current = url;
    for (int hop = 0; hop <= 3; ++hop) {
        UrlParts p;
        if (!splitUrl(current, p, err)) return false;
        HttpResp resp;
        if (!socketGet(p, resp, err, timeoutMs > 0 ? timeoutMs : 15000, hooks)) return false;
        if (hooks.status) *hooks.status = resp.status;
        if (hooks.retryAfter)
            *hooks.retryAfter = int(std::min(86400LL, std::max(0LL, headerNumber(resp.headers, "retry-after"))));
        if (resp.status >= 300 && resp.status < 400) {
            const std::string loc = headerValue(resp.headers, "Location");
            if (loc.empty()) { err = "loja: redirecionamento sem Location"; return false; }
            current = resolveLocation(current, loc);
            continue;
        }
        if (resp.status != 200) {
            err = "loja: HTTP " + std::to_string(resp.status) + " em " + current;
            return false;
        }
        body = std::move(resp.body);
        return true;
    }
    err = "loja: redirecionamentos demais em " + url;
    return false;
}

} // namespace sfm::store
