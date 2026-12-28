// Switch File Manager — origem HTTP(S) para instalar jogos por link (libcurl
// do devkitPro, TLS pelo serviço SSL nativo). Sem exceções.
#include "games/game_install.h"

#include <cctype>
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
    bool confirmed = false; // aviso do Google Drive já confirmado
    bool lastRetryable = false; // última falha foi de rede (vale tentar de novo)
    std::string fileName;       // nome informado pelo servidor (Content-Disposition)
    bool probeSize(std::uint64_t& size, std::string& error);

    ~HttpState() {
        if (curl) curl_easy_cleanup(curl);
        if (socketsHeld) sfm::net::release(sfm::net::Client::Install);
    }

    bool open(std::string& error) {
        if (curl) return true;
        if (!sfm::net::acquire(sfm::net::Client::Install, error)) {
            error = "Sem rede. Confira o Wi-Fi do Switch.";
            lastRetryable = true;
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
    std::string disposition;
    size_t body = 0;
};
size_t onHeader(char* data, size_t size, size_t count, void* user) {
    auto* probe = static_cast<SizeProbe*>(user);
    std::string line(data, size * count);
    std::string lower = line;
    for (auto& c : lower) c = char(std::tolower(static_cast<unsigned char>(c)));
    if (lower.compare(0, 5, "http/") == 0) { probe->contentRange.clear(); probe->contentType.clear(); probe->disposition.clear(); }
    if (lower.compare(0, 14, "content-range:") == 0) probe->contentRange = line.substr(14);
    if (lower.compare(0, 13, "content-type:") == 0) probe->contentType = lower.substr(13);
    if (lower.compare(0, 20, "content-disposition:") == 0) probe->disposition = line.substr(20);
    return size * count;
}
// O teste de tamanho pede 1 byte; mais que isso é um servidor sem intervalos.
size_t collectPage(char* data, size_t size, size_t count, void* user) {
    auto* page = static_cast<std::string*>(user);
    const size_t length = size * count;
    if (page->size() + length > 512 * 1024) return 0;
    page->append(data, length);
    return length;
}

std::string decodeEntities(std::string s) {
    const char* names[][2] = {{"&amp;", "&"}, {"&quot;", "\""}, {"&#39;", "'"}, {"&lt;", "<"}, {"&gt;", ">"}};
    for (auto& entity : names)
        for (size_t pos; (pos = s.find(entity[0])) != std::string::npos;) s.replace(pos, strlen(entity[0]), entity[1]);
    return s;
}
std::string attribute(const std::string& tag, const std::string& name) {
    const std::string key = name + "=\"";
    const size_t start = tag.find(key);
    if (start == std::string::npos) return {};
    const size_t end = tag.find('"', start + key.size());
    return end == std::string::npos ? std::string() : decodeEntities(tag.substr(start + key.size(), end - start - key.size()));
}
std::string encode(const std::string& value) {
    static const char hex[] = "0123456789ABCDEF";
    std::string out;
    for (unsigned char c : value) {
        if (std::isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') out += char(c);
        else { out += '%'; out += hex[c >> 4]; out += hex[c & 15]; }
    }
    return out;
}
} // namespace

// Página de aviso do Google Drive para arquivos grandes ("não foi possível
// verificar se há vírus"): formulário download-form com campos ocultos
// (id, export, confirm, uuid...). Devolve o endereço que o botão "Fazer o
// download mesmo assim" abriria, ou vazio se a página não é esse aviso.
std::string confirmationLink(const std::string& page, const std::string& base) {
    const size_t form = page.find("id=\"download-form\"");
    if (form == std::string::npos) return {};
    const size_t open = page.rfind("<form", form);
    const size_t close = page.find("</form>", form);
    if (open == std::string::npos || close == std::string::npos) return {};
    const std::string formTag = page.substr(open, page.find('>', open) - open);
    std::string action = attribute(formTag, "action");
    if (action.empty()) return {};
    if (action[0] == '/') {
        const size_t scheme = base.find("://");
        const size_t pathStart = scheme == std::string::npos ? std::string::npos : base.find('/', scheme + 3);
        action = (pathStart == std::string::npos ? base : base.substr(0, pathStart)) + action;
    } else if (action.compare(0, 8, "https://") != 0 && action.compare(0, 7, "http://") != 0) {
        return {};
    }
    std::string query;
    for (size_t pos = open; (pos = page.find("<input", pos)) != std::string::npos && pos < close; ++pos) {
        const std::string input = page.substr(pos, page.find('>', pos) - pos);
        if (attribute(input, "type") != "hidden") continue;
        const std::string name = attribute(input, "name");
        if (name.empty()) continue;
        query += (query.empty() ? "" : "&") + encode(name) + "=" + encode(attribute(input, "value"));
    }
    if (query.empty()) return {};
    return action + (action.find('?') == std::string::npos ? "?" : "&") + query;
}

namespace {
// Nome do arquivo em Content-Disposition (filename*=UTF-8''... ou filename="...").
std::string dispositionName(const std::string& header) {
    std::string name;
    size_t pos = header.find("filename*=");
    if (pos != std::string::npos) {
        std::string value = header.substr(pos + 10);
        const size_t quote = value.find("''");
        if (quote != std::string::npos) value = value.substr(quote + 2);
        value = value.substr(0, value.find_first_of("; \r\n"));
        for (size_t i = 0; i < value.size(); ++i) {
            if (value[i] == '%' && i + 2 < value.size() && std::isxdigit((unsigned char)value[i + 1]) &&
                std::isxdigit((unsigned char)value[i + 2])) {
                name += char(strtol(value.substr(i + 1, 2).c_str(), nullptr, 16));
                i += 2;
            } else name += value[i];
        }
    } else if ((pos = header.find("filename=")) != std::string::npos) {
        std::string value = header.substr(pos + 9);
        if (!value.empty() && value[0] == '"') value = value.substr(1, value.find('"', 1) - 1);
        else value = value.substr(0, value.find_first_of("; \r\n"));
        name = value;
    }
    // Só o nome, sem pastas nem caracteres de controle.
    const size_t slash = name.find_last_of("/\\");
    if (slash != std::string::npos) name = name.substr(slash + 1);
    std::string clean;
    for (unsigned char c : name) if (c >= 0x20 && c != 0x7f) clean += char(c);
    return clean.size() > 200 ? std::string() : clean;
}

size_t discard(char*, size_t size, size_t count, void* user) {
    auto* probe = static_cast<SizeProbe*>(user);
    probe->body += size * count;
    return probe->body > 16 ? 0 : size * count;
}
} // namespace

bool HttpState::probeSize(std::uint64_t& size, std::string& error) {
        if (!this->open(error)) return false;
        this->prepare(0, 0);
        SizeProbe probe;
        curl_easy_setopt(this->curl, CURLOPT_HEADERFUNCTION, onHeader);
        curl_easy_setopt(this->curl, CURLOPT_HEADERDATA, &probe);
        curl_easy_setopt(this->curl, CURLOPT_WRITEFUNCTION, discard);
        curl_easy_setopt(this->curl, CURLOPT_WRITEDATA, &probe);
        const CURLcode code = curl_easy_perform(this->curl);
        long status = 0;
        curl_easy_getinfo(this->curl, CURLINFO_RESPONSE_CODE, &status);
        if (probe.contentType.find("text/html") != std::string::npos) {
            // Ler a página: pode ser o aviso de arquivo grande do Google Drive
            // (seguir o botão de confirmação uma vez) ou o limite de downloads.
            std::string page;
            this->prepare(0, 0);
            curl_easy_setopt(this->curl, CURLOPT_RANGE, nullptr);
            curl_easy_setopt(this->curl, CURLOPT_WRITEFUNCTION, collectPage);
            curl_easy_setopt(this->curl, CURLOPT_WRITEDATA, &page);
            curl_easy_perform(this->curl);
            char* effective = nullptr;
            curl_easy_getinfo(this->curl, CURLINFO_EFFECTIVE_URL, &effective);
            const std::string next = confirmationLink(page, effective ? effective : this->url);
            if (!next.empty() && !this->confirmed) {
                this->confirmed = true;
                this->url = next;
                return this->probeSize(size, error);
            }
            if (page.find("Quota exceeded") != std::string::npos ||
                page.find("Too many users") != std::string::npos) {
                error = "O Google Drive bloqueou downloads deste arquivo por hoje (limite de downloads). "
                        "Tente mais tarde ou use o painel do Drive no app.";
                return false;
            }
            error = "O link abriu uma página, não o arquivo. No Google Drive, compartilhe como \"Qualquer pessoa com o link\".";
            return false;
        }
        if (status == 200) { error = "O servidor do link não permite baixar por partes. Use outro link."; return false; }
        if (status == 401 || status == 403) { error = "Acesso negado pelo servidor do link."; return false; }
        if (status == 404) { error = "Arquivo não encontrado no link."; return false; }
        if (status != 206) {
            error = code != CURLE_OK && status == 0 ? this->describe(code) : "Resposta inesperada do servidor (HTTP " + std::to_string(status) + ").";
            return false;
        }
        const size_t slashPos = probe.contentRange.find('/');
        const std::string total = slashPos == std::string::npos ? "" : probe.contentRange.substr(slashPos + 1);
        char* end = nullptr;
        const unsigned long long value = strtoull(total.c_str(), &end, 10);
        if (!value || end == total.c_str()) { error = "O servidor não informou o tamanho do arquivo."; return false; }
        this->size = value;
        size = value;
        const std::string fromHeader = dispositionName(probe.disposition);
        if (!fromHeader.empty()) fileName = fromHeader;
        return true;
    }

RemoteSource httpSource(const std::string& url) {
    auto state = std::make_shared<HttpState>();
    state->url = url;
    RemoteSource source;
    const size_t slash = url.find_last_of('/');
    std::string name = slash == std::string::npos ? url : url.substr(slash + 1);
    const size_t query = name.find_first_of("?#");
    if (query != std::string::npos) name = name.substr(0, query);
    source.name = name.empty() || name.size() > 80 ? "Jogo pelo link" : name;

    source.size = [state](std::uint64_t& size, std::string& error) { return state->probeSize(size, error); };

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
        state->lastRetryable = false;
        if (transfer.stopped) { error = "Interrompido."; return false; }
        if (transfer.html) { error = "O link abriu uma página, não o arquivo."; return false; }
        if (transfer.badResponse) { error = "O servidor respondeu de forma inesperada durante o download."; return false; }
        if (code != CURLE_OK) {
            error = state->describe(code);
            state->lastRetryable = code != CURLE_SSL_CACERT && code != CURLE_PEER_FAILED_VERIFICATION &&
                                   code != CURLE_URL_MALFORMAT && code != CURLE_UNSUPPORTED_PROTOCOL;
            return false;
        }
        if (transfer.received != transfer.expected) { error = "Download incompleto."; state->lastRetryable = true; return false; }
        return true;
    };
    source.retryable = [state]() { return state->lastRetryable; };
    source.fileName = [state]() { return state->fileName; };
    return source;
}

bool fetchListing(const std::string& url, std::vector<std::string>& links, std::string& error) {
    links.clear();
    HttpState state;
    state.url = url;
    if (!state.open(error)) return false;
    state.prepare(0, 0);
    curl_easy_setopt(state.curl, CURLOPT_RANGE, nullptr);
    std::string page;
    curl_easy_setopt(state.curl, CURLOPT_WRITEFUNCTION, collectPage);
    curl_easy_setopt(state.curl, CURLOPT_WRITEDATA, &page);
    const CURLcode code = curl_easy_perform(state.curl);
    long status = 0;
    curl_easy_getinfo(state.curl, CURLINFO_RESPONSE_CODE, &status);
    if (code != CURLE_OK && page.empty()) { error = state.describe(code); return false; }
    if (status != 200) { error = "O servidor recusou o pedido (código " + std::to_string(status) + ")."; return false; }
    char* effective = nullptr;
    curl_easy_getinfo(state.curl, CURLINFO_EFFECTIVE_URL, &effective);
    links = parseListing(page, effective ? effective : url);
    if (links.empty()) { error = "Nenhum jogo NSP, NSZ, XCI ou XCZ nesse endereço."; return false; }
    return true;
}
} // namespace sfm::games
