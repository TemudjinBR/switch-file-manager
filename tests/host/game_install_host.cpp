// Substituto de host para src/install/game_install.cpp e http_source.cpp: o
// motor de instalação depende de serviços do Switch (ncm, ns, es) e do curl.
#include "games/game_install.h"
#include "games/installed_titles.h"
#include "ui/install_sound.h"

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
bool fetchListing(const std::string&, std::vector<std::string>&, std::string& error) {
    error = "Rede indisponível no teste de host.";
    return false;
}
bool netWaitUrls(std::vector<std::string>&, const std::function<bool(const std::string&)>&, std::string& error) {
    error = "Rede indisponível no teste de host.";
    return false;
}
void netFinish() {}
bool usbWaitList(std::vector<std::string>&, const std::function<bool(const std::string&)>&, std::string& error) {
    error = "USB indisponível no teste de host.";
    return false;
}
RemoteSource usbSource(const std::string& name) {
    RemoteSource source;
    source.name = name;
    return source;
}
void usbFinish() {}
bool usbDrivesOpen(std::vector<UsbDrive>&, const std::function<bool(const std::string&)>&, std::string& error) {
    error = "USB indisponível no teste de host.";
    return false;
}
void usbDrivesClose() {}
bool listInstalledGames(std::map<std::uint64_t, InstalledGame>& out, std::string& error) {
    out.clear();
    error = "Jogos instalados indisponíveis no teste de host.";
    return false;
}
} // namespace sfm::games

namespace sfm::sound {
void playInstallResult(bool) {}
}
