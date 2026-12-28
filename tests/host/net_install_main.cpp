// Teste de host de src/install/net_install.cpp: simula o NS-USBloader Mobile
// mandando a lista de jogos pela porta 2000 (protocolo de rede do Tinfoil).
#include "games/game_install.h"
#include "network/socket_runtime.h"

#include <arpa/inet.h>
#include <cassert>
#include <cstdio>
#include <cstring>
#include <netinet/in.h>
#include <sys/socket.h>
#include <thread>
#include <unistd.h>

namespace sfm::net {
int held = 0;
bool acquire(Client, std::string&) { ++held; return true; }
void release(Client) { --held; }
bool localAddress(unsigned& address, std::string&) { address = htonl(INADDR_LOOPBACK); return true; }
}

static int connectSwitch() {
    for (int attempt = 0; attempt < 100; ++attempt) {
        const int fd = socket(AF_INET, SOCK_STREAM, 0);
        sockaddr_in to{};
        to.sin_family = AF_INET;
        to.sin_port = htons(2000);
        to.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        if (connect(fd, reinterpret_cast<sockaddr*>(&to), sizeof to) == 0) return fd;
        close(fd);
        usleep(20000);
    }
    return -1;
}

int main() {
    // 1. Lista com duas linhas, \r\n e linha vazia no fim; ack de 1 byte no final.
    const std::string list = "http://192.168.0.7:6042/Jogo%20A.nsp\r\nhttp://192.168.0.7:6042/b.xci\n\n";
    unsigned char ack = 0xFF;
    std::thread sender([&] {
        const int fd = connectSwitch();
        assert(fd >= 0);
        const uint32_t size = htonl(uint32_t(list.size()));
        send(fd, &size, sizeof size, 0);
        send(fd, list.data(), list.size(), 0);
        assert(recv(fd, &ack, 1, 0) == 1);
        close(fd);
    });
    std::vector<std::string> urls;
    std::string error, lastStatus;
    assert(sfm::games::netWaitUrls(urls, [&](const std::string& s) { lastStatus = s; return true; }, error));
    assert(urls.size() == 2 && urls[0] == "http://192.168.0.7:6042/Jogo%20A.nsp" && urls[1] == "http://192.168.0.7:6042/b.xci");
    assert(sfm::net::held == 1);
    sfm::games::netFinish();
    sender.join();
    assert(ack == 0 && sfm::net::held == 0);
    assert(lastStatus.empty() || lastStatus.find("127.0.0.1") != std::string::npos || lastStatus.find("Recebendo") != std::string::npos);

    // 2. Cancelar pela tela (B) devolve a rede e não deixa a porta presa.
    int calls = 0;
    assert(!sfm::games::netWaitUrls(urls, [&](const std::string& s) {
        assert(s.find("Endereço do Switch: 127.0.0.1") != std::string::npos);
        return ++calls < 3;
    }, error));
    assert(error == "Cancelado." && sfm::net::held == 0);

    // 3. Lista vazia e tamanho absurdo são recusados.
    for (uint32_t bogus : {0u, 0x7FFFFFFFu}) {
        std::thread bad([bogus] {
            const int fd = connectSwitch();
            const uint32_t size = htonl(bogus);
            send(fd, &size, sizeof size, 0);
            usleep(100000);
            close(fd);
        });
        assert(!sfm::games::netWaitUrls(urls, [](const std::string&) { return true; }, error));
        assert(error == "Lista de jogos inválida." && sfm::net::held == 0);
        bad.join();
    }
    puts("ok");
}
