// Switch File Manager — testes de host da parte pura da desinstalação
// granular de jogos instalados (include/games/title_manage.h). Sem serviços
// do Switch: só a seleção de partes por escopo.
#include "games/title_manage.h"

#include <cassert>
#include <cstdio>

using namespace sfm::games;

int main() {
    // Jogo com atualização e 2 DLCs (mesma forma do registro do console).
    const std::vector<GamePartInfo> parts = {
        {0x0100000000010000ull, 0, 65536},   // jogo
        {0x0100000000010001ull, 1, 131072},  // atualização
        {0x0100000000010002ull, 2, 0},       // DLC 1
        {0x0100000000010003ull, 2, 0},       // DLC 2
    };
    // Jogo inteiro: todas as partes.
    const auto whole = partsForScope(parts, UninstallScope::WholeGame, 0);
    assert(whole.size() == 4);
    // Uma DLC específica: só ela (as outras DLCs, o jogo e a atualização ficam).
    const auto dlc = partsForScope(parts, UninstallScope::SingleDlc, 0x0100000000010002ull);
    assert(dlc.size() == 1 && dlc[0].kind == 2 && dlc[0].titleId == 0x0100000000010002ull);
    // DLC que não está instalada: nada selecionado (a tela avisa).
    const auto missing = partsForScope(parts, UninstallScope::SingleDlc, 0x0100000000090000ull);
    assert(missing.empty());
    // Atualização específica: só a parte de atualização.
    const auto update = partsForScope(parts, UninstallScope::SingleUpdate, 0);
    assert(update.size() == 1 && update[0].kind == 1 && update[0].version == 131072);
    // Jogo sem partes: escopos devolvem vazio (nada a desinstalar).
    assert(partsForScope({}, UninstallScope::WholeGame, 0).empty());
    puts("title manage parts ok");
    return 0;
}