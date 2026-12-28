// Switch File Manager — jogos instalados: tamanho, onde estão, desinstalar e
// mover entre cartão (SD) e memória do console. Só chamado depois de
// confirmação na tela. Sem exceções.
#pragma once
#include <cstdint>
#include <functional>
#include <string>

namespace sfm::games {

struct GamePlacement {
    std::uint64_t sizeSd = 0, sizeConsole = 0; // bytes em cada lugar
    unsigned partsSd = 0, partsConsole = 0;    // jogo, atualização e DLCs
};

bool gamePlacement(std::uint64_t appId, GamePlacement& out, std::string& error);

// Desinstala jogo, atualizações e DLCs (como "Apagar software" do console).
bool uninstallGame(std::uint64_t appId, std::string& error);

// Copia cada parte para o outro lugar conferindo o SHA-256 de cada NCA, troca o
// registro do jogo e só então apaga a origem. Se algo falhar antes da troca, a
// origem continua intacta. `progress(feitos, total)`; falso cancela.
bool moveGame(std::uint64_t appId, bool toSd, const std::function<bool(std::uint64_t, std::uint64_t)>& progress,
              std::string& error);

// Espaço livre em cada lugar, para avisar antes de mover.
bool freeSpace(bool sd, std::uint64_t& bytes);

} // namespace sfm::games
