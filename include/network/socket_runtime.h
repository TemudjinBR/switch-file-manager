#pragma once
#include <string>

namespace sfm::net {
enum class Client { Ftp, Drive, Updates, Install, InstallServer, Store, Torrent };
// Uma posse por consumidor. Repetir acquire/release é seguro; o último libera o SDK.
bool acquire(Client client, std::string& error);
void release(Client client);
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
