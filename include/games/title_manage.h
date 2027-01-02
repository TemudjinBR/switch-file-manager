// Switch File Manager — jogos instalados: tamanho, onde estão, desinstalar e
// mover entre cartão (SD) e memória do console. Só chamado depois de
// confirmação na tela. Sem exceções.
#pragma once
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace sfm::games {

struct GamePlacement {
    std::uint64_t sizeSd = 0, sizeConsole = 0; // bytes em cada lugar
    unsigned partsSd = 0, partsConsole = 0;    // jogo, atualização e DLCs
};

bool gamePlacement(std::uint64_t appId, GamePlacement& out, std::string& error);

// Desinstala jogo, atualizações e DLCs (como "Apagar software" do console).
bool uninstallGame(std::uint64_t appId, std::string& error);

// Desinstalação granular: uma DLC específica ou a atualização específica,
// mantendo o resto do jogo instalado.
bool uninstallDlc(std::uint64_t appId, std::uint64_t dlcTitleId, std::string& error);
bool uninstallUpdate(std::uint64_t appId, std::string& error);

// Parte de um jogo instalados (espelha NcmContentMetaKey).
struct GamePartInfo {
    std::uint64_t titleId = 0;
    std::uint32_t kind = 0;    // 0 = jogo, 1 = atualização, 2 = DLC
    std::uint32_t version = 0;
};
enum class UninstallScope { WholeGame, SingleDlc, SingleUpdate };

// As partes que o escopo remove (pura, testável no host): jogo inteiro, uma
// DLC específica (titleId) ou a atualização específica.
inline std::vector<GamePartInfo> partsForScope(const std::vector<GamePartInfo>& parts,
                                               UninstallScope scope, std::uint64_t dlcTitleId) {
    std::vector<GamePartInfo> out;
    for (const GamePartInfo& part : parts) {
        if (scope == UninstallScope::WholeGame) out.push_back(part);
        else if (scope == UninstallScope::SingleDlc && part.kind == 2 && part.titleId == dlcTitleId)
            out.push_back(part);
        else if (scope == UninstallScope::SingleUpdate && part.kind == 1)
            out.push_back(part);
    }
    return out;
}

// Copia cada parte para o outro lugar conferindo o SHA-256 de cada NCA, troca o
// registro do jogo e só então apaga a origem. Se algo falhar antes da troca, a
// origem continua intacta. `progress(feitos, total)`; falso cancela.
bool moveGame(std::uint64_t appId, bool toSd, const std::function<bool(std::uint64_t, std::uint64_t)>& progress,
              std::string& error);

// Espaço livre em cada lugar, para avisar antes de mover.
bool freeSpace(bool sd, std::uint64_t& bytes);

} // namespace sfm::games
