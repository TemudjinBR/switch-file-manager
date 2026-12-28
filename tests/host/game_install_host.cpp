// Substituto de host para src/install/game_install.cpp e http_source.cpp: o
// motor de instalação depende de serviços do Switch (ncm, ns, es) e do curl.
#include "games/game_install.h"

namespace sfm::games {
Outcome install(const std::string&, Destination, const Options&, const Callbacks&) {
    Outcome outcome;
    outcome.error = "Instalação de jogos indisponível no teste de host.";
    return outcome;
}
Outcome installRemote(const RemoteSource&, Destination, const Options&, const Callbacks&) {
    Outcome outcome;
    outcome.error = "Instalação de jogos indisponível no teste de host.";
    return outcome;
}
RemoteSource httpSource(const std::string& url) {
    RemoteSource source;
    source.name = url;
    return source;
}
} // namespace sfm::games
