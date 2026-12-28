// Substituto de host para src/install/game_install.cpp: o motor de instalação
// depende de serviços do Switch (ncm, ns, es) e não roda no computador.
#include "games/game_install.h"

namespace sfm::games {
Outcome install(const std::string&, Destination, const Options&, const Callbacks&) {
    Outcome outcome;
    outcome.error = "Instalação de jogos indisponível no teste de host.";
    return outcome;
}
} // namespace sfm::games
