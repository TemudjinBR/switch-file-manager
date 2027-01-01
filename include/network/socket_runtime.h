#pragma once
#include <string>

namespace sfm::net {
enum class Client { Ftp, Drive, Updates, Install, InstallServer, Store, Torrent };
// Uma posse por consumidor. Repetir acquire/release é seguro; o último libera o SDK.
bool acquire(Client client, std::string& error);
void release(Client client);
// Posse contada, para quem mantém sockets abertos ou usa várias threads (loja e
// torrente). O último release chama socketExit(), que remove o dispositivo
// "soc:" do libnx: qualquer write/select/close num socket ainda aberto depois
// disso lê um ponteiro nulo e derruba o aplicativo. A Lease precisa viver mais
// do que todos os sockets que ela protege.
class Lease {
  public:
    explicit Lease(Client client);
    ~Lease();
    Lease(const Lease&) = delete;
    Lease& operator=(const Lease&) = delete;
    bool ok() const { return held_; }
    const std::string& error() const { return error_; }

  private:
    Client client_;
    bool held_ = false;
    std::string error_;
};
bool localAddress(unsigned& address, std::string& error);
std::string diagnostics();
struct NetworkStatus {
    bool known = false, available = false;
    std::string detail;
};
// Sondagem local; não prova conectividade com GitHub. Cache nativo de até 1 segundo.
NetworkStatus networkStatus(bool fresh = false);
#ifdef HOST_TEST
void testNetwork(bool available);
#endif
}
