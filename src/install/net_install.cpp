// Switch File Manager — instalação pela rede local: protocolo de rede do
// Tinfoil/Awoo (porta 2000). O remetente (NS-USBloader, NS-USBloader Mobile)
// conecta, manda um u32 big-endian com o tamanho e a lista de links separada
// por '\n'; os jogos são baixados por HTTP do servidor do remetente. No fim,
// o Switch manda 1 byte para o remetente encerrar. Sem exceções.
#include "games/game_install.h"

#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <netinet/in.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>

#include "network/socket_runtime.h"

namespace sfm::games {
namespace {
constexpr int kPort = 2000;
constexpr uint32_t kMaxList = 1u << 20; // 1 MiB de links
int g_client = -1;
bool g_held = false;

bool receiveAll(int fd, void* buf, size_t size, const std::function<bool(const std::string&)>& keepWaiting) {
    auto* out = static_cast<uint8_t*>(buf);
    for (size_t done = 0; done < size;) {
        pollfd p{fd, POLLIN, 0};
        const int ready = poll(&p, 1, 200);
        if (ready < 0 && errno != EINTR) return false;
        if (ready <= 0) { if (!keepWaiting("Recebendo a lista de jogos...")) return false; continue; }
        const ssize_t n = recv(fd, out + done, size - done, 0);
        if (n <= 0) { if (n < 0 && (errno == EINTR || errno == EAGAIN)) continue; return false; }
        done += size_t(n);
    }
    return true;
}
} // namespace

bool netWaitUrls(std::vector<std::string>& urls, const std::function<bool(const std::string&)>& keepWaiting,
                 std::string& error) {
    urls.clear();
    netFinish();
    if (!sfm::net::acquire(sfm::net::Client::InstallServer, error)) { error = "Sem rede. Confira o Wi-Fi do Switch."; return false; }
    g_held = true;
    unsigned address = 0;
    std::string detail;
    if (!sfm::net::localAddress(address, detail)) { error = "O Switch não está conectado ao Wi-Fi."; netFinish(); return false; }
    char ip[INET_ADDRSTRLEN] = {};
    in_addr in{}; in.s_addr = address;
    inet_ntop(AF_INET, &in, ip, sizeof ip);

    const int server = socket(AF_INET, SOCK_STREAM, 0);
    if (server < 0) { error = "Falha ao abrir a porta de rede (" + std::string(strerror(errno)) + ")."; netFinish(); return false; }
    int yes = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);
    sockaddr_in local{};
    local.sin_family = AF_INET;
    local.sin_port = htons(kPort);
    local.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(server, reinterpret_cast<sockaddr*>(&local), sizeof local) < 0 || listen(server, 1) < 0) {
        error = "A porta 2000 do Switch está ocupada (" + std::string(strerror(errno)) + ").";
        close(server); netFinish(); return false;
    }
    const std::string status = std::string("Endereço do Switch: ") + ip + "\nNo celular, abra o NS-USBloader Mobile, escolha a "
        "rede (Awoo/Tinfoil), digite esse endereço e envie os jogos.\nB cancela.";
    bool ok = false;
    for (;;) {
        pollfd p{server, POLLIN, 0};
        const int ready = poll(&p, 1, 200);
        if (ready < 0 && errno != EINTR) { error = "Falha na espera pela rede."; break; }
        if (ready <= 0) { if (!keepWaiting(status)) { error = "Cancelado."; break; } continue; }
        g_client = accept(server, nullptr, nullptr);
        if (g_client < 0) continue;
        uint32_t size = 0;
        if (!receiveAll(g_client, &size, sizeof size, keepWaiting)) { error = "A conexão caiu antes de receber a lista."; break; }
        size = ntohl(size);
        if (size == 0 || size > kMaxList) { error = "Lista de jogos inválida."; break; }
        std::string list(size, '\0');
        if (!receiveAll(g_client, &list[0], size, keepWaiting)) { error = "A conexão caiu antes de receber a lista."; break; }
        size_t start = 0;
        while (start <= list.size()) {
            size_t end = list.find('\n', start);
            if (end == std::string::npos) end = list.size();
            std::string line = list.substr(start, end - start);
            while (!line.empty() && (line.back() == '\r' || line.back() == '\0' || line.back() == ' ')) line.pop_back();
            if (!line.empty()) urls.push_back(line);
            start = end + 1;
        }
        ok = !urls.empty();
        if (!ok) error = "A lista de jogos veio vazia.";
        break;
    }
    close(server);
    if (!ok) netFinish();
    return ok;
}

void netFinish() {
    if (g_client >= 0) {
        const uint8_t ack = 0;
        send(g_client, &ack, 1, 0);
        close(g_client);
        g_client = -1;
    }
    if (g_held) { sfm::net::release(sfm::net::Client::InstallServer); g_held = false; }
}
} // namespace sfm::games
