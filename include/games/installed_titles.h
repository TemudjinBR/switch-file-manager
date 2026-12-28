// Switch File Manager — jogos já instalados no console (serviço ns).
#pragma once
#include <cstdint>
#include <map>
#include <set>
#include <string>

namespace sfm::games {

struct InstalledGame {
    std::uint64_t appId = 0;
    std::string name;                  // nome do jogo no console (pode vir vazio)
    std::uint32_t baseVersion = 0;
    bool hasUpdate = false;
    std::uint32_t updateVersion = 0;
    std::set<std::uint64_t> dlcs;      // IDs das DLCs instaladas
};

// Lê os jogos instalados. Falso com `error` preenchido se o serviço falhar.
bool listInstalledGames(std::map<std::uint64_t, InstalledGame>& out, std::string& error);

} // namespace sfm::games
