#pragma once
// Política única de atalhos e rodapé, usada pela UI e pelos testes de host.
#include <array>
#include <cstdint>
#include <string>
#include <vector>
namespace sfm::ui::navigation {
// QuickMenu abre a tela Início (antes: Conexões). Add abre o assistente Adicionar arquivos.
enum class Action { None, Open, Up, Mark, Context, Pane, Menu, Exit, QuickMenu, Help, Selection, Properties, Add };
struct Buttons {
  uint64_t a = 1, b = 2, x = 4, y = 8, l = 16, r = 32, zl = 64, plus = 128,
           minus = 256;
};
inline Action buttons(uint64_t down, uint64_t held, const Buttons &key = {}) {
  if (down & key.plus)
    return Action::Menu;
  if (down & key.minus)
      return Action::QuickMenu;
  if (down & key.a)
    return Action::Open;
  if (down & key.b)
    return Action::Up;
  if (down & key.y)
    return held & key.zl ? Action::Selection : Action::Mark;
  if (down & key.x)
    return held & key.zl ? Action::Properties : Action::Context;
  if (down & (key.l | key.r))
    return Action::Pane;
  return Action::None;
}
struct Footer {
  const char *key;
  const char *label;
  Action action;
};
// Sem L/R no rodapé: [L]/[R] ficam no cabeçalho de cada painel.
inline constexpr std::array<Footer, 6> footer = {{{"A", "Abrir", Action::Open},
                                                  {"B", "Voltar", Action::Up},
                                                  {"Y", "Marcar", Action::Mark},
                                                  {"X", "Ações", Action::Context},
                                                  {"+", "Menu", Action::Menu},
                                                  {"−", "Início", Action::QuickMenu}}};
// Botões de toque do topo da tela principal (desenho e toque usam os mesmos).
struct HeaderButton {
  int x, y, w, h;
  const char *label;
  Action action;
};
inline constexpr std::array<HeaderButton, 3> header = {{{560, 12, 150, 44, "Início", Action::QuickMenu},
                                                       {722, 12, 176, 44, "Adicionar", Action::Add},
                                                       {910, 12, 118, 44, "Ajuda", Action::Help}}};
inline Action touch(int x, int y) {
    for (const auto &b : header)
        if (x >= b.x && x < b.x + b.w && y >= b.y && y < b.y + b.h)
            return b.action;
    for (unsigned i = 0; i < footer.size(); ++i) {
        int left = 22 + int(i) * 206;
        if (x >= left && x < left + 196 && y >= 646 && y < 704)
            return footer[i].action;
    }
  return Action::None;
}
// Menu +: só o que não tem outro lugar. Drive, FTP, liberar espaço e
// configurações também estão no Início; ordenar, buscar, nova pasta e
// atualizar ficam no X; R3 alterna microSD / Drive.
inline constexpr std::array<const char *, 7> sections = {
    "Fila de cópias e movimentos", "Downloads do Google Drive", "Favoritos e histórico",
    "Opções de seleção", "Configurações", "Sobre", "Sair do aplicativo"};
// Estado explícito dos níveis; escopos acompanham a pilha de chamadas da UI.
struct MenuLevel {
    std::string name;
    int selected = 0;
};
struct MenuStack {
    std::vector<MenuLevel> levels;
    std::string breadcrumb() const {
        std::string out;
        for (const auto &level : levels) {
            if (!out.empty())
                out += " › ";
            out += level.name;
        }
        return out;
    }
};
struct MenuScope {
    MenuStack &stack;
    size_t depth;
    MenuScope(MenuStack &value, const std::string &name) : stack(value), depth(value.levels.size()) {
        stack.levels.push_back({name, 0});
    }
    ~MenuScope() { stack.levels.resize(depth); }
    int selection() const { return stack.levels[depth].selected; }
    void selection(int value) { stack.levels[depth].selected = value; }
};
struct Session {
  // homeTarget: o pedido pendente é a tela Início (tecla −), não o menu +.
  bool quit = false, cancel = false, menuPending = false, homeTarget = false;
  void menu() {
    if (!quit) {
      menuPending = true;
      homeTarget = false;
    }
  }
  void home() {
    if (!quit) {
      menuPending = true;
      homeTarget = true;
    }
  }
  void exit(bool confirmed) {
    if (confirmed) {
      cancel = true;
      quit = true;
      menuPending = false;
      homeTarget = false;
    }
  }
};
} // namespace sfm::ui::navigation
