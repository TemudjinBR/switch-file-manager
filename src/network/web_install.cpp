// Switch File Manager — servidor de envio pelo navegador (HTTP simples, um
// cliente por vez, sem bibliotecas externas). A página é embutida no app.
#include "network/web_install.h"
#include "network/torrent.h"

#include <arpa/inet.h>
#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <netinet/in.h>
#include <poll.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <unistd.h>

#include "network/socket_runtime.h"
#include <random>
#include <chrono>
#ifdef __SWITCH__
#include <switch.h>
#endif
#include "storage/big_file.h"

namespace sfm::web {
namespace {

const char* kPage = R"HTML(<!doctype html>
<html lang="pt-BR"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Switch File Manager</title>
<style>
*{box-sizing:border-box}body{max-width:640px;margin:auto;font-family:sans-serif;background:#0b0f18;color:#e8edf7;padding:20px}
h1{font-size:20px}.box{background:#161d2b;border-radius:12px;padding:16px;margin:12px 0}
button,label.b{display:block;width:100%;padding:16px;border:0;border-radius:10px;background:#3eaef1;color:#0b0f18;font-size:18px;font-weight:bold;text-align:center;margin-top:10px}
progress{width:100%;height:18px}.ok{color:#54d68c}.err{color:#f46a6a}li{margin:6px 0;word-break:break-all}
</style></head><body>
<h1>@TITULO@</h1>
@LINKBOX@
<div class="box">@TEXTO@ Mantenha esta página aberta e a tela do celular ligada até terminar.
<label class="b">@BOTAO@<input id="f" type="file" multiple @ACEITA@ style="display:none"></label>
<button id="go">Enviar</button></div>
<div class="box"><div id="now">Nada enviado ainda.</div><progress id="p" max="100" value="0"></progress><ul id="list"></ul></div>
<script>
var f=document.getElementById('f'),go=document.getElementById('go'),now=document.getElementById('now'),p=document.getElementById('p'),list=document.getElementById('list');
f.onchange=function(){now.textContent=f.files.length+' arquivo(s) escolhido(s). Toque em Enviar.';};
function item(t,c){var li=document.createElement('li');li.textContent=t;li.className=c;list.appendChild(li);}
function send(i){
 if(i>=f.files.length){now.textContent='Pronto. Pode voltar ao Switch.';go.disabled=false;return;}
 var file=f.files[i],x=new XMLHttpRequest();
 now.textContent='Enviando '+(i+1)+' de '+f.files.length+': '+file.name;
 x.open('PUT','upload?name='+encodeURIComponent(file.name));
 x.upload.onprogress=function(e){if(e.lengthComputable)p.value=Math.floor(e.loaded*100/e.total);};
 x.onload=function(){if(x.status==200)item('Recebido: '+file.name,'ok');else item('Recusado: '+file.name+' ('+x.responseText+')','err');p.value=0;send(i+1);};
 x.onerror=function(){item('Falhou: '+file.name+' (conexão caiu)','err');p.value=0;send(i+1);};
 x.send(file);
}
go.onclick=function(){if(!f.files.length){now.textContent='Escolha os arquivos primeiro.';return;}go.disabled=true;send(0);};
var lk=document.getElementById('lk'),lgo=document.getElementById('lgo');
if(lgo)lgo.onclick=function(){var u=lk.value.trim();if(!/^(https?:\/\/|magnet:\?)/i.test(u)){now.textContent='Cole um endereço HTTP, HTTPS ou magnet.';return;}
 var x=new XMLHttpRequest();x.open('POST','link');x.onload=function(){if(x.status==200){item('Na fila do Switch. Acompanhe o progresso no console.','ok');lk.value='';}else item('Link recusado ('+x.responseText+')','err');};
 x.onerror=function(){item('Falhou ao mandar o link','err');};x.send(u);};
</script></body></html>
)HTML";

bool waitReadable(int fd, int ms) {
    pollfd p{fd, POLLIN, 0};
    return poll(&p, 1, ms) > 0;
}

bool sendAll(int fd, const std::string& data) {
    for (std::size_t done = 0; done < data.size();) {
        const ssize_t n = send(fd, data.data() + done, data.size() - done, 0);
        if (n <= 0) { if (n < 0 && errno == EINTR) continue; return false; }
        done += std::size_t(n);
    }
    return true;
}

void respond(int fd, int code, const char* reason, const std::string& type, const std::string& body) {
    sendAll(fd, "HTTP/1.1 " + std::to_string(code) + " " + reason + "\r\nContent-Type: " + type +
                "\r\nContent-Length: " + std::to_string(body.size()) + "\r\nConnection: close\r\nCache-Control: no-store\r\n\r\n" + body);
}

std::string lower(std::string s) {
    for (auto& c : s) if (c >= 'A' && c <= 'Z') c = char(c + 32);
    return s;
}

std::string uniquePath(const std::string& folder, const std::string& name) {
    std::string path = folder + name;
    struct stat st {};
    if (stat(path.c_str(), &st) != 0) return path;
    std::size_t dot = name.find_last_of('.');
    if (dot == std::string::npos || dot == 0) dot = name.size(); // nome sem extensão
    for (int i = 2; i < 1000; ++i) {
        path = folder + name.substr(0, dot) + " (" + std::to_string(i) + ")" + name.substr(dot);
        if (stat(path.c_str(), &st) != 0) return path;
    }
    return {};
}

} // namespace

std::string percentDecode(const std::string& raw) {
    std::string out;
    for (std::size_t i = 0; i < raw.size(); ++i) {
        if (raw[i] == '%' && i + 2 < raw.size() && std::isxdigit(static_cast<unsigned char>(raw[i + 1])) &&
            std::isxdigit(static_cast<unsigned char>(raw[i + 2]))) {
            out += char(std::stoi(raw.substr(i + 1, 2), nullptr, 16));
            i += 2;
        } else if (raw[i] == '+') {
            out += ' ';
        } else {
            out += raw[i];
        }
    }
    return out;
}

static std::string pageFor(bool gamesOnly, bool listing) {
    std::string page = kPage;
    auto put = [&](const std::string& key, const std::string& value) {
        const std::size_t at = page.find(key);
        if (at != std::string::npos) page.replace(at, key.size(), value);
    };
    put("@TITULO@", gamesOnly ? "Enviar jogos para o Switch" : "Enviar arquivos para o Switch");
    put("@TEXTO@", gamesOnly ? "Escolha um ou mais jogos (NSP, NSZ, XCI ou XCZ)."
                             : "Escolha fotos, vídeos, jogos ou qualquer arquivo.");
    put("@BOTAO@", gamesOnly ? "Escolher jogos" : "Escolher arquivos");
    put("@ACEITA@", gamesOnly ? "accept=\".nsp,.nsz,.xci,.xcz\"" : "");
    put("@LINKBOX@", listing ?
        "<div class=\"box\">Cole o endereço da pasta no celular."
        "<input id=\"lk\" type=\"url\" placeholder=\"http://\"><button id=\"lgo\">Abrir pasta</button></div>" :
        gamesOnly ? "" :
        "<div class=\"box\">Cole um magnet ou link direto por linha. Jogos serão instalados no microSD."
        "<textarea id=\"lk\" rows=\"4\" maxlength=\"4096\" placeholder=\"magnet:? ou https://\" style=\"width:100%;box-sizing:border-box;padding:14px;"
        "margin-top:10px;border-radius:10px;border:0;font-size:16px\"></textarea><button id=\"lgo\">Enviar link</button></div>");
    if (listing) {
        const auto start = page.find("<div class=\"box\">Escolha");
        if (start != std::string::npos) page.insert(start + 4, " hidden");
    }
    return page;
}

// Senha curta no caminho do endereço: só quem vê a tela do Switch (ou o QR)
// consegue enviar. Sem ela o servidor recusa tudo, mesmo na mesma rede.
static std::string newToken() {
    static const char alphabet[] = "abcdefghijkmnpqrstuvwxyz23456789";
    unsigned char raw[8] = {};
#ifdef __SWITCH__
    randomGet(raw, sizeof raw);
#else
    std::random_device device;
    for (auto& b : raw) b = static_cast<unsigned char>(device());
#endif
    std::string token;
    for (unsigned char b : raw) token += alphabet[b % (sizeof alphabet - 1)];
    return token;
}

bool safeLink(const std::string& raw) {
    if (raw.size() < 10 || raw.size() > 4096) return false;
    const std::string l = lower(raw.substr(0, 8));

    for (unsigned char c : raw)
        if (c < 0x21 || c == 0x7F) return false;
    if (l == "magnet:?") {
        sfm::net::torrent::MetaInfo meta;
        std::string error;
        return sfm::net::torrent::parseMagnet(raw, meta, error);
    }
    const size_t start = l == "https://" ? 8 : l.rfind("http://", 0) == 0 ? 7 : 0;
    return start && raw.find_first_of("/?#", start) != start;
}

bool enqueueLinks(const std::string& body, std::vector<std::string>& queue, bool listing) {
    if (body.empty() || body.size() > 4096) return false;
    std::vector<std::string> batch;
    size_t pos = 0;
    while (pos < body.size()) {
        const auto end = body.find_first_of("\r\n", pos);
        const auto link = body.substr(pos, end - pos);
        if (!link.empty()) {
            if (queue.size() + batch.size() >= (listing ? 1u : 20u) || !safeLink(link) ||
                (listing && lower(link.substr(0, 8)) == "magnet:?")) return false;
            batch.push_back(link);
        }
        if (end == std::string::npos) break;
        pos = end + 1;
    }
    queue.insert(queue.end(), batch.begin(), batch.end());
    return !batch.empty();
}

std::string safeUploadName(const std::string& raw, bool gamesOnly) {
    std::string name = raw;
    const std::size_t slash = name.find_last_of("/\\");
    if (slash != std::string::npos) name = name.substr(slash + 1);
    for (unsigned char c : name)
        if (c < 0x20 || c == 0x7F || c == ':' || c == '*' || c == '?' || c == '"' || c == '<' || c == '>' || c == '|') return {};
    if (name.empty() || name.size() > 200 || name[0] == '.') return {};
    const std::string l = lower(name);
    // Nome reservado para envios incompletos: nunca aceito de fora.
    if (l.size() >= 9 && l.compare(l.size() - 9, 9, ".sfm-part") == 0) return {};
    if (!gamesOnly) return name;
    for (const char* ext : {".nsp", ".nsz", ".xci", ".xcz"})
        if (l.size() > 4 && l.compare(l.size() - 4, 4, ext) == 0) return name;
    return {};
}

bool receiveGames(const std::string& folderIn, const std::function<bool(const ReceiveStatus&)>& keepWaiting,
                  std::vector<std::string>& received, std::string& error, bool gamesOnly,
                  std::vector<std::string>* links, bool listing) {
    const std::string page = pageFor(gamesOnly, listing);
    const std::string token = newToken();
    const std::string base = "/" + token + "/";
    if (links) links->clear();
    received.clear();
    const std::string folder = folderIn.empty() || folderIn.back() == '/' ? folderIn : folderIn + "/";
    if (!sfm::net::acquire(sfm::net::Client::InstallServer, error)) { error = "Sem rede. Confira o Wi-Fi do Switch."; return false; }
    struct Release { ~Release() { sfm::net::release(sfm::net::Client::InstallServer); } } release;
    unsigned address = 0;
    std::string detail;
    if (!sfm::net::localAddress(address, detail)) { error = "O Switch não está conectado ao Wi-Fi."; return false; }
    char ip[INET_ADDRSTRLEN] = {};
    in_addr in{};
    in.s_addr = address;
    inet_ntop(AF_INET, &in, ip, sizeof ip);
    const int server = socket(AF_INET, SOCK_STREAM, 0);
    if (server < 0) { error = "Falha ao abrir a porta de rede."; return false; }
    int yes = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);
    int port = 0;
    for (int candidate = 8080; candidate <= 8090 && !port; ++candidate) {
        sockaddr_in local{};
        local.sin_family = AF_INET;
        local.sin_port = htons(uint16_t(candidate));
        local.sin_addr.s_addr = htonl(INADDR_ANY);
        if (bind(server, reinterpret_cast<sockaddr*>(&local), sizeof local) == 0) port = candidate;
    }
    if (!port || listen(server, 4) < 0) { close(server); error = "As portas 8080 a 8090 do Switch estão ocupadas."; return false; }
    ReceiveStatus status;
    status.address = std::string("http://") + ip + (port == 80 ? "" : ":" + std::to_string(port)) + base;
    mkdir(folder.c_str(), 0777);
    std::vector<char> buffer(1 << 20);
    bool running = true;
    while (running) {
        status.current.clear();
        status.done = status.total = 0;
        if (!keepWaiting(status)) break;
        if (!waitReadable(server, 16)) continue; // ~60 leituras por segundo: o B e o toque não se perdem
        const int client = accept(server, nullptr, nullptr);
        if (client < 0) continue;
        // Espera dados do cliente sem travar a tela: fatias curtas, a tela é
        // atualizada entre elas (B e toque continuam valendo) e há um prazo
        // total. Sem isso, um aparelho na rede mandando um byte a cada 9 s
        // deixava o Switch parado por horas, antes mesmo de conferir o código.
        using Clock = std::chrono::steady_clock;
        auto waitClient = [&](Clock::time_point deadline) -> int { // 1 = dados, 0 = prazo, -1 = usuário parou
            for (;;) {
                if (!keepWaiting(status)) return -1;
                if (Clock::now() >= deadline) return 0;
                if (waitReadable(client, 50)) return 1;
            }
        };
        // Cabeçalho da requisição (até 16 KiB, 5 s no total), lido em blocos.
        std::string head;
        bool headOk = false, stopped = false;
        const auto headDeadline = Clock::now() + std::chrono::seconds(5);
        while (head.size() < 16384) {
            const int ready = waitClient(headDeadline);
            if (ready < 0) { stopped = true; break; }
            if (ready == 0) break;
            const std::size_t want = std::min<std::size_t>(4096, 16384 - head.size());
            const ssize_t peeked = recv(client, buffer.data(), want, MSG_PEEK);
            if (peeked <= 0) break;
            // Só consome até o fim do cabeçalho; o resto é o corpo do envio.
            const std::string tail = head.substr(head.size() >= 3 ? head.size() - 3 : 0);
            const std::string window = tail + std::string(buffer.data(), std::size_t(peeked));
            const std::size_t end = window.find("\r\n\r\n");
            const std::size_t take = end == std::string::npos ? std::size_t(peeked) : end + 4 - tail.size();
            const ssize_t n = recv(client, buffer.data(), take, 0);
            if (n <= 0) break;
            head.append(buffer.data(), std::size_t(n));
            if (end != std::string::npos && std::size_t(n) == take) { headOk = true; break; }
        }
        if (stopped) { close(client); running = false; break; }
        if (!headOk) { close(client); continue; }
        const std::size_t sp1 = head.find(' '), sp2 = head.find(' ', sp1 + 1);
        const std::string method = head.substr(0, sp1);
        const std::string target = sp1 == std::string::npos || sp2 == std::string::npos ? "" : head.substr(sp1 + 1, sp2 - sp1 - 1);
        const std::string lh = lower(head);
        std::uint64_t length = 0;
        bool hasLength = false;
        const std::size_t cl = lh.find("\r\ncontent-length:");
        if (cl != std::string::npos) { length = std::strtoull(lh.c_str() + cl + 17, nullptr, 10); hasLength = true; }
        const bool authorized = target.rfind(base, 0) == 0 || target == base.substr(0, base.size() - 1);
        const std::string local = authorized ? "/" + target.substr(std::min(target.size(), base.size())) : "";
        if (authorized && target.size() < base.size()) {
            // Endereço digitado sem a barra final: manda para o endereço certo,
            // senão os envios da página sairiam sem o código e seriam recusados.
            sendAll(client, "HTTP/1.1 301 Moved Permanently\r\nLocation: " + base +
                                "\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");
        } else if (!authorized) {
            respond(client, 403, "Forbidden", "text/plain; charset=utf-8",
                    "Use o endereço ou o QR code que aparece na tela do Switch.");
        } else if (method == "GET" && (local == "/" || local.rfind("/?", 0) == 0)) {
            respond(client, 200, "OK", "text/html; charset=utf-8", page.c_str());
        } else if (method == "POST" && local == "/link" && !gamesOnly) {
            std::string body;
            bool bodyOk = hasLength && length > 0 && length <= 4096;
            const auto bodyDeadline = Clock::now() + std::chrono::seconds(5);
            while (bodyOk && body.size() < length) {
                const int ready = waitClient(bodyDeadline);
                if (ready < 0) running = false;
                if (ready <= 0) { bodyOk = false; break; }
                const ssize_t n = recv(client, buffer.data(), std::size_t(length - body.size()), 0);
                if (n <= 0) { bodyOk = false; break; }
                body.append(buffer.data(), std::size_t(n));
            }
            while (!body.empty() && (body.back() == '\n' || body.back() == '\r' || body.back() == ' ')) body.pop_back();
            if (!bodyOk || !enqueueLinks(body, status.links, listing)) {
                respond(client, 400, "Bad Request", "text/plain; charset=utf-8", "link não aceito");
            } else {
                if (links) *links = status.links;
                respond(client, 200, "OK", "application/json", "{\"ok\":true}");
            }
        } else if (!listing && (method == "PUT" || method == "POST") && local.rfind("/upload?name=", 0) == 0) {
            const std::string name = safeUploadName(percentDecode(local.substr(13)), gamesOnly);
            if (name.empty()) respond(client, 400, "Bad Request", "text/plain; charset=utf-8",
                                      gamesOnly ? "só jogos NSP, NSZ, XCI ou XCZ" : "nome de arquivo não aceito");
            else if (!hasLength || length == 0) respond(client, 411, "Length Required", "text/plain; charset=utf-8", "tamanho não informado");
            else if (lh.find("transfer-encoding: chunked") != std::string::npos) respond(client, 411, "Length Required", "text/plain; charset=utf-8", "envio em partes não aceito");
            else if (struct statvfs fsInfo {}; statvfs(folder.c_str(), &fsInfo) == 0 &&
                     (length > std::uint64_t(fsInfo.f_bavail) * fsInfo.f_frsize ||
                      std::uint64_t(fsInfo.f_bavail) * fsInfo.f_frsize - length < (16ull << 20)))
                respond(client, 507, "Insufficient Storage", "text/plain; charset=utf-8", "falta espaço no cartão do Switch");
            else {
                const std::string finalPath = uniquePath(folder, name);
                const std::string part = finalPath + ".sfm-part";
                unlink(part.c_str());
                const int fd = finalPath.empty() ? -1
                    : length > sfm::storage::kSingleFileMax ? sfm::storage::createLargeFile(part.c_str(), O_WRONLY)
                                                            : open(part.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0666);
                if (fd < 0) {
                    respond(client, 500, "Internal Server Error", "text/plain; charset=utf-8", "não foi possível gravar no cartão");
                } else {
                    status.current = name;
                    status.total = length;
                    bool ok = true, cancelled = false;
                    while (status.done < length) {
                        // 30 s sem dados encerra; a tela segue respondendo enquanto espera.
                        const int ready = waitClient(Clock::now() + std::chrono::seconds(30));
                        if (ready < 0) { cancelled = true; running = false; ok = false; break; }
                        if (ready == 0) { ok = false; break; }
                        const std::size_t want = std::size_t(std::min<std::uint64_t>(buffer.size(), length - status.done));
                        const ssize_t n = recv(client, buffer.data(), want, 0);
                        if (n <= 0) { ok = false; break; }
                        for (ssize_t w = 0; w < n;) {
                            const ssize_t put = write(fd, buffer.data() + w, std::size_t(n - w));
                            if (put <= 0) { ok = false; break; }
                            w += put;
                        }
                        if (!ok) break;
                        status.done += std::uint64_t(n);
                    }
                    if (fsync(fd) != 0) ok = false;
                    close(fd);
                    if (ok && rename(part.c_str(), finalPath.c_str()) == 0) {
                        received.push_back(finalPath);
                        status.received.push_back(name);
                        respond(client, 200, "OK", "application/json", "{\"ok\":true}");
                    } else {
                        unlink(part.c_str());
                        if (!cancelled) respond(client, 500, "Internal Server Error", "text/plain; charset=utf-8", "o envio não terminou");
                    }
                }
            }
        } else {
            respond(client, 404, "Not Found", "text/plain; charset=utf-8", "não encontrado");
        }
        close(client);
    }
    close(server);
    return true;
}

} // namespace sfm::web
