// Switch File Manager — camada de rede da loja (ver store/catalog_net.h).
// Sockets simples no host e no NRO (mesmo padrão do torrent_net.cpp); para
// https no NRO, o serviço SSL do libnx (sslInitialize/sslCreateContext/
// sslContextCreateConnection...) igual ao gdrive.cpp.
#include "store/catalog_net.h"

#include "network/io_wait.h"
#include "network/socket_runtime.h"
#include "security/sha256.h"

#include "sfm_diag.h"

#include <arpa/inet.h>
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/stat.h>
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

bool readWholeFile(const std::string& path, std::string& text, std::string& err) {
    std::ifstream f(path, std::ios::binary);
    if (!f.is_open()) { err = "arquivo: não dá para ler " + path; return false; }
    text.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
    return true;
}

bool writeWholeFile(const std::string& path, const std::string& text, std::string& err) {
    std::ofstream f(path, std::ios::binary | std::ios::trunc);
    if (!f.is_open()) { err = "arquivo: não dá para gravar " + path; return false; }
    f.write(text.data(), std::streamsize(text.size()));
    if (!f) { err = "arquivo: gravação incompleta em " + path; return false; }
    return true;
}

void ensureDir(const std::string& dir) {
    if (!dir.empty()) ::mkdir(dir.c_str(), 0777); // EEXIST é ok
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

bool sslInitOnce(std::string& err) {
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
bool socketGet(const UrlParts& p, HttpResp& resp, std::string& err, int timeoutMs) {
    // No NRO o socket() só funciona depois do socketInitialize() do libnx —
    // sfm::net::acquire faz isso no primeiro dono (repetir é seguro).
    std::string netErr;
    if (!sfm::net::acquire(sfm::net::Client::Store, netErr)) {
        err = "loja: rede não inicializou (" + netErr + ")";
        return false;
    }
    struct NetRelease {
        ~NetRelease() { sfm::net::release(sfm::net::Client::Store); }
    } netRelease;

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
    if (connect(fd, res->ai_addr, res->ai_addrlen) < 0) {
        freeaddrinfo(res);
        close(fd);
        err = "loja: conexão falhou com " + p.host;
        return false;
    }
    freeaddrinfo(res);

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
                              [] { return true; }, 15000);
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
                [] { return true; }, 5000);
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
                                          [] { return true; }, 5000);
            if (R_FAILED(rrc)) {
                ok = false;
                err = "loja: leitura SSL falhou (" + rcHex(rrc) + ")";
                sfm_diag::write("REDE", "etapa=loja-ssl-read " + rcHex(rrc));
                break;
            }
            if (out > 0) {
                raw.append(buf, out);
                if (raw.size() > (32u << 20)) { err = "loja: resposta grande demais"; ok = false; break; }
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
    security::Sha256 h;
    h.update(reinterpret_cast<const uint8_t*>(data.data()), data.size());
    return h.finish();
}

bool httpFetch(const std::string& url, std::string& body, std::string& err, int timeoutMs,
               int* statusOut) {
    if (statusOut) *statusOut = 0;
    std::string current = url;
    for (int hop = 0; hop <= 3; ++hop) {
        UrlParts p;
        if (!splitUrl(current, p, err)) return false;
        HttpResp resp;
        if (!socketGet(p, resp, err, timeoutMs > 0 ? timeoutMs : 15000)) return false;
        if (statusOut) *statusOut = resp.status;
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

bool refreshCatalog(const NetOptions& opts, CatalogState& state, std::string& err) {
    state = CatalogState{};
    state.catalogFile = catalogFileForLanguage(opts.language);
    const std::string dir = opts.cacheDir.empty()
        ? std::string("sdmc:/switch/SwitchFileManager/cache/store") : opts.cacheDir;
    ensureDir(dir);
    const std::string manPath = dir + "/manifest.json";
    const std::string catPath = dir + "/" + state.catalogFile;
    const int timeoutMs = opts.timeoutMs > 0 ? opts.timeoutMs : 15000;
    FetchFn fetch = opts.fetch ? opts.fetch
        : [timeoutMs](const std::string& url, std::string& body, std::string& e) {
              return httpFetch(url, body, e, timeoutMs);
          };
    // Bases dos espelhos: opts.mirrors (URLs base terminando em '/') ou os
    // dois padrão (GitLab/GitVerse). Cada base gera as urls dos arquivos.
    const std::vector<std::string> bases = opts.mirrors.empty()
        ? std::vector<std::string>{mirrorBaseUrl(0), mirrorBaseUrl(1)}
        : opts.mirrors;
    std::vector<std::string> manMirrors, catMirrors;
    for (const std::string& base : bases) {
        std::string b = base;
        if (!b.empty() && b.back() != '/') b += '/';
        manMirrors.push_back(b + "manifest.json");
        catMirrors.push_back(b + state.catalogFile);
    }

    // Cache local (manifest anterior + arquivo do catálogo)
    CatalogManifest localMan;
    std::string manText, catText;
    std::string manErr, catErr;
    const bool haveLocalMan = readWholeFile(manPath, manText, manErr) &&
                              parseCatalogManifest(manText, localMan, manErr);
    bool haveCache = opts.needGames ? readWholeFile(catPath, catText, catErr)
                                    : std::ifstream(catPath, std::ios::binary | std::ios::ate).tellg() > 0;

    auto fromCache = [&](const std::string& version) {
        std::string e;
        const bool parsed = !opts.needGames || parseCatalogJson(catText, state.games, e);
        if (!haveCache) return false;
        if (!parsed && !opts.needGames) {
            // Só manifest/arquivos: sem parse dos jogos (caminho rápido).
            state.fromCache = true;
            state.manifestVersion = version;
            const auto lit = localMan.files.find(state.catalogFile);
            if (lit != localMan.files.end()) state.catalogHash = lit->second;
            return true;
        }
        if (parsed) {
            state.fromCache = true;
            state.manifestVersion = version;
            const auto lit = localMan.files.find(state.catalogFile);
            if (lit != localMan.files.end()) state.catalogHash = lit->second;
            return true;
        }
        return false;
    };

    std::string lastErr;
    if (opts.allowNetwork) {
        // 1) manifest remoto (espelhos em ordem)
        CatalogManifest remoteMan;
        std::string manBody;
        bool gotMan = false;
        for (const std::string& url : manMirrors) {
            std::string e;
            if (fetch(url, manBody, e)) {
                CatalogManifest m;
                if (parseCatalogManifest(manBody, m, e)) {
                    remoteMan = m;
                    gotMan = true;
                    state.sourceUrl = url;
                    break;
                }
            }
            if (!e.empty()) lastErr = e;
        }
        if (gotMan) {
            // 2) baixa o catálogo só quando o hash do manifest mudou
            const auto it = remoteMan.files.find(state.catalogFile);
            const std::string wantHash = it != remoteMan.files.end() ? it->second : std::string();
            std::string haveHash;
            if (haveLocalMan) {
                const auto lit = localMan.files.find(state.catalogFile);
                if (lit != localMan.files.end()) haveHash = lit->second;
            }
            if (!haveCache || haveHash != wantHash) {
                std::string body;
                bool got = false;
                for (const std::string& url : catMirrors) {
                    std::string e;
                    if (fetch(url, body, e)) { got = true; break; }
                    if (!e.empty()) lastErr = e;
                }
                if (!got) {
                    err = "loja: não deu para baixar " + state.catalogFile +
                          (lastErr.empty() ? std::string() : " (" + lastErr + ")");
                    return false;
                }
                if (!wantHash.empty() && sha256Hex(body) != wantHash) {
                    err = "loja: sha256 de " + state.catalogFile + " não confere com o manifest";
                    return false;
                }
                std::string werr;
                if (!writeWholeFile(catPath, body, werr)) { err = werr; return false; }
                catText = body;
                haveCache = true;
            }
            // 3) cacheia o manifest bruto (melhor esforço)
            std::string werr;
            writeWholeFile(manPath, manBody, werr);
            // 4) hash do catálogo (invalidação do índice) + parse opcional
            state.catalogHash = wantHash;
            if (opts.needGames) {
                std::string e;
                if (!parseCatalogJson(catText, state.games, e)) { err = e; return false; }
            }
            state.manifestVersion = remoteMan.version;
            return true;
        }
        // Manifest inalcançável: cache resolve?
        if (fromCache(localMan.version)) return true;
        err = "loja: não deu para atualizar o catálogo" +
              (lastErr.empty() ? std::string() : " (" + lastErr + ")") + " e não há cache válido";
        return false;
    }
    // Modo offline: só cache
    if (fromCache(localMan.version)) return true;
    err = "loja: sem rede e sem catálogo em cache (" + state.catalogFile + ")";
    return false;
}

} // namespace sfm::store