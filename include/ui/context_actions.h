#pragma once
// Modelo puro do menu contextual. Independente do libnx; testável no host.
#include <cstddef>
#include <vector>

namespace sfm::ui::actions {
enum class Command { Copy, Move, SelectAll, ClearAll, Delete, Rename, CompressZip, ExtractZip, InstallGame, QueueInstall };
struct Context {
    bool focused = false;      // foco atribuído explicitamente por toque/controle
    std::size_t selected = 0;   // número de arquivos/pastas efetivamente selecionados
    std::size_t marked = 0;     // marcações explícitas do painel ativo
    bool allZip = false;        // todos são arquivos ZIP (não diretórios)
    bool cloud = false;         // ZIP local é indisponível no Drive
    bool allGames = false;      // todos são jogos instaláveis (.nsp/.nsz/.xci/.xcz)
};

inline std::vector<Command> contextualCommands(const Context& context) {
    if ((!context.focused && context.marked == 0) || context.selected == 0)
        return {}; // sem alvo; não abrir menu global
    // Ordem por frequência de uso; Excluir (destrutivo) sempre por último.
    std::vector<Command> commands;
    // Jogo (microSD ou Drive): instalar é a ação principal e vem primeiro.
    if (context.allGames) {
        commands.push_back(Command::InstallGame);
        commands.push_back(Command::QueueInstall); // fila: vários jogos, um atrás do outro
    }
    commands.push_back(Command::Copy);
    if (!context.cloud) commands.push_back(Command::Move);
    if (context.selected == 1)
        commands.push_back(Command::Rename);
    if (!context.cloud)
        commands.push_back(context.allZip ? Command::ExtractZip : Command::CompressZip);
    commands.push_back(context.marked > 1 ? Command::ClearAll : Command::SelectAll);
    commands.push_back(Command::Delete);
    return commands;
}
} // namespace sfm::ui::actions
