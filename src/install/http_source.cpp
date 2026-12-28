// Switch File Manager — origem HTTP(S) para instalar jogos por link (libcurl
// do devkitPro, TLS pelo serviço SSL nativo). Sem exceções.
#include "games/game_install.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>

#include <curl/curl.h>

#include "network/socket_runtime.h"
#include "version.h"

namespace sfm::games {
namespace {
std::once_flag g_curlOnce;

struct HttpState {
    std::string url;
    CURL* curl = nullptr;
    bool socketsHeld = false;
    std::uint64_t size = 0;
    char errorBuffer[CURL_ERROR_SIZE] = {};

    ~HttpState() {
        if (curl) curl_easy_cleanup(curl);
        if (socketsHeld) sfm::net::release(sfm::net::Client::Install);
    }

    bool open(std::string& error) {
        if (curl) return true;
        if (!sfm::net::acquire(sfm::net::Client::Install, error)) {
            error = "Sem rede. Confira o Wi-Fi do Switch.";
            return false;
        }
        socketsHeld = true;
        std::call_once(g_curlOnce, [] { curl_global_init(CURL_GLOBAL_DEFAULT); });
        curl = curl_easy_init();
        if (!curl) { error = "Falha ao iniciar a conexão."; return false; }
        return true;
    }

    // Prepara uma requisição GET do intervalo [first, last].
    void prepare(std::uint64_t first, std::uint64_t last) {
        curl_easy_reset(curl);
        char range[64];
        snprintf(range, sizeof range, "%llu-%llu", (unsigned long long)first, (unsigned long long)last);
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_RANGE, range);
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
        curl_easy_setopt(curl, CURLOPT_MAXREDIRS, 10L);
        curl_easy_setopt(curl, CURLOPT_PROTOCOLS, long(CURLPROTO_HTTP | CURLPROTO_HTTPS));
        curl_easy_setopt(curl, CURLOPT_REDIR_PROTOCOLS, long(CURLPROTO_HTTP | CURLPROTO_HTTPS));
        curl_easy_setopt(curl, CURLOPT_USERAGENT, "SwitchFileManager/" SFM_VERSION);
        curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 20L);
        curl_easy_setopt(curl, CURLOPT_LOW_SPEED_LIMIT, 1L);
        curl_easy_setopt(curl, CURLOPT_LOW_SPEED_TIME, 60L);
        curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
        curl_easy_setopt(curl, CURLOPT_ERRORBUFFER, errorBuffer);
        curl_easy_setopt(curl, CURLOPT_BUFFERSIZE, 256L * 1024L);
        errorBuffer[0] = 0;
    }

    std::string describe(CURLcode code) const {
        std::string text = errorBuffer[0] ? errorBuffer : curl_easy_strerror(code);
        switch (code) {
            case CURLE_COULDNT_RESOLVE_HOST: return "Endereço não encontrado. Confira o link e o Wi-Fi.";
            case CURLE_COULDNT_CONNECT: return "Não foi possível conectar ao servidor do link.";
            case CURLE_OPERATION_TIMEDOUT: return "A conexão ficou parada por tempo demais.";
            case CURLE_PEER_FAILED_VERIFICATION: return "O certificado do site não foi aceito. Confira a data e a hora do Switch.";
            default: return "Falha de rede: " + text;
        }
    }
};

struct Transfer {
    HttpState* state;
    std::uint64_t expected;
    std::uint64_t received = 0;
    bool badResponse = false, stopped = false, html = false;
    const std::function<bool(const std::uint8_t*, std::size_t)>* sink;
};

size_t onData(char* data, size_t size, size_t count, void* user) {
    auto* t = static_cast<Transfer*>(user);
    const size_t length = size * count;
    long status = 0;
    curl_easy_getinfo(t->state->curl, CURLINFO_RESPONSE_CODE, &status);
    char* type = nullptr;
    curl_easy_getinfo(t->state->curl, CURLINFO_CONTENT_TYPE, &type);
    if (type && strncmp(type, "text/html", 9) == 0) { t->html = true; return 0; }
    // 206 = intervalo pedido. 200 só serve quando o pedido era o arquivo inteiro.
    if (status != 206 && !(status == 200 && t->expected == t->state->size && t->state->size)) {
        t->badResponse = true;
        return 0;
    }
    if (length > t->expected - t->received) { t->badResponse = true; return 0; }
    if (!(*t->sink)(reinterpret_cast<const std::uint8_t*>(data), length)) { t->stopped = true; return 0; }
    t->received += length;
    return length;
}

struct SizeProbe {
    std::string contentRange;
    std::string contentType;
    size_t body = 0;
};
size_t onHeader(char* data, size_t size, size_t count, void* user) {
    auto* probe = static_cast<SizeProbe*>(user);
    std::string line(data, size * count);
    std::string lower = line;
    for (auto& c : lower) c = char(std::tolower(static_cast<unsigned char>(c)));
    if (lower.compare(0, 5, "http/") == 0) { probe->contentRange.clear(); probe->contentType.clear(); }
    if (lower.compare(0, 14, "content-range:") == 0) probe->contentRange = line.substr(14);
    if (lower.compare(0, 13, "content-type:") == 0) probe->contentType = lower.substr(13);
    return size * count;
}
// O teste de tamanho pede 1 byte; mais que isso é um servidor sem intervalos.
size_t discard(char*, size_t size, size_t count, void* user) {
    auto* probe = static_cast<SizeProbe*>(user);
    probe->body += size * count;
    return probe->body > 16 ? 0 : size * count;
}
} // namespace

RemoteSource httpSource(const std::string& url) {
    auto state = std::make_shared<HttpState>();
    state->url = url;
    RemoteSource source;
    const size_t slash = url.find_last_of('/');
    std::string name = slash == std::string::npos ? url : url.substr(slash + 1);
    const size_t query = name.find_first_of("?#");
    if (query != std::string::npos) name = name.substr(0, query);
    source.name = name.empty() || name.size() > 80 ? "Jogo pelo link" : name;

    source.size = [state](std::uint64_t& size, std::string& error) {
        if (!state->open(error)) return false;
        state->prepare(0, 0);
        SizeProbe probe;
        curl_easy_setopt(state->curl, CURLOPT_HEADERFUNCTION, onHeader);
        curl_easy_setopt(state->curl, CURLOPT_HEADERDATA, &probe);
        curl_easy_setopt(state->curl, CURLOPT_WRITEFUNCTION, discard);
        curl_easy_setopt(state->curl, CURLOPT_WRITEDATA, &probe);
        const CURLcode code = curl_easy_perform(state->curl);
        long status = 0;
        curl_easy_getinfo(state->curl, CURLINFO_RESPONSE_CODE, &status);
        if (probe.contentType.find("text/html") != std::string::npos) {
            error = "O link abriu uma página, não o arquivo. No Google Drive, compartilhe como \"Qualquer pessoa com o link\".";
            return false;
        }
        if (status == 200) { error = "O servidor do link não permite baixar por partes. Use outro link."; return false; }
        if (status == 401 || status == 403) { error = "Acesso negado pelo servidor do link."; return false; }
        if (status == 404) { error = "Arquivo não encontrado no link."; return false; }
        if (status != 206) {
            error = code != CURLE_OK && status == 0 ? state->describe(code) : "Resposta inesperada do servidor (HTTP " + std::to_string(status) + ").";
            return false;
        }
        const size_t slashPos = probe.contentRange.find('/');
        const std::string total = slashPos == std::string::npos ? "" : probe.contentRange.substr(slashPos + 1);
        char* end = nullptr;
        const unsigned long long value = strtoull(total.c_str(), &end, 10);
        if (!value || end == total.c_str()) { error = "O servidor não informou o tamanho do arquivo."; return false; }
        state->size = value;
        size = value;
        return true;
    };

    source.read = [state](std::uint64_t first, std::uint64_t last,
                          const std::function<bool(const std::uint8_t*, std::size_t)>& sink, std::string& error) {
        if (!state->open(error)) return false;
        if (last < first || (state->size && last >= state->size)) { error = "Intervalo inválido."; return false; }
        state->prepare(first, last);
        Transfer transfer{state.get(), last - first + 1};
        transfer.sink = &sink;
        curl_easy_setopt(state->curl, CURLOPT_WRITEFUNCTION, onData);
        curl_easy_setopt(state->curl, CURLOPT_WRITEDATA, &transfer);
        const CURLcode code = curl_easy_perform(state->curl);
        if (transfer.stopped) { error = "Interrompido."; return false; }
        if (transfer.html) { error = "O link abriu uma página, não o arquivo."; return false; }
        if (transfer.badResponse) { error = "O servidor respondeu de forma inesperada durante o download."; return false; }
        if (code != CURLE_OK) { error = state->describe(code); return false; }
        if (transfer.received != transfer.expected) { error = "Download incompleto."; return false; }
        return true;
    };
    return source;
}
} // namespace sfm::games
