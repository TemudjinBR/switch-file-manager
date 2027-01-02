// Substituto de host para src/install/game_install.cpp e http_source.cpp: o
// motor de instalação depende de serviços do Switch (ncm, ns, es) e do curl.
#include "games/game_install.h"
#include "games/installed_titles.h"
#include "games/save_backup.h"
#include "games/title_manage.h"
#include "network/web_install.h"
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
// Registro de desinstalações para os cenários de host (frontend.cpp lê):
// "game:<id>", "dlc:<id>" e "update:<id>".
std::vector<std::string> uninstallCalls;

bool listInstalledGames(std::map<std::uint64_t, InstalledGame>& out, std::string& error) {
    // Fixture: um jogo com atualização e 2 DLCs, outro jogo simples.
    out.clear();
    InstalledGame exemplo;
    exemplo.appId = 0x0100000000010000ull;
    exemplo.name = "Jogo Exemplo";
    exemplo.baseVersion = 65536;
    exemplo.hasUpdate = true;
    exemplo.updateVersion = 131072;
    exemplo.dlcs = {0x0100000000010001ull, 0x0100000000010002ull};
    InstalledGame outro;
    outro.appId = 0x0100000000020000ull;
    outro.name = "Outro Jogo";
    outro.baseVersion = 0;
    out[exemplo.appId] = exemplo;
    out[outro.appId] = outro;
    return true;
}
bool listSaves(std::vector<SaveEntry>& out, std::string& error) {
    out.clear();
    error = "Saves indisponíveis no teste de host.";
    return false;
}
bool mountSave(const SaveEntry&, bool, const char*, std::string& error) {
    error = "Saves indisponíveis no teste de host.";
    return false;
}
bool commitSave(const char*) { return false; }
void unmountSave(const char*) {}
bool gamePlacement(std::uint64_t appId, GamePlacement& out, std::string& error) {
    out = {};
    out.sizeSd = appId == 0x0100000000010000ull ? 3221225472ull : 1073741824ull;
    out.sizeConsole = 1073741824ull;
    out.partsSd = 2;
    out.partsConsole = 1;
    return true;
}
bool uninstallGame(std::uint64_t appId, std::string& error) {
    uninstallCalls.push_back("game:" + std::to_string(appId));
    error.clear();
    return true;
}
bool uninstallDlc(std::uint64_t, std::uint64_t dlcTitleId, std::string& error) {
    uninstallCalls.push_back("dlc:" + std::to_string(dlcTitleId));
    error.clear();
    return true;
}
bool uninstallUpdate(std::uint64_t appId, std::string& error) {
    uninstallCalls.push_back("update:" + std::to_string(appId));
    error.clear();
    return true;
}
bool moveGame(std::uint64_t, bool, const std::function<bool(std::uint64_t, std::uint64_t)>&, std::string& error) {
    error = "Indisponível no teste de host.";
    return false;
}
bool freeSpace(bool, std::uint64_t& bytes) { bytes = 0; return false; }
} // namespace sfm::games

namespace sfm::web {
bool receiveGames(const std::string&, const std::function<bool(const ReceiveStatus&)>&, std::vector<std::string>& received,
                  std::string& error, bool, std::vector<std::string>*, bool) {
    received.clear();
    error = "Rede indisponível no teste de host.";
    return false;
}
} // namespace sfm::web

namespace sfm::sound {
void playInstallResult(bool) {}
}
