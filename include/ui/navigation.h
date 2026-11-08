#pragma once
// Política única de atalhos e rodapé, usada pela UI e pelos testes de host.
#include <array>
#include <cstdint>
#include <string>
#include <vector>
namespace sfm::ui::navigation {
enum class Action { None, Open, Up, Mark, Context, Pane, Menu, Exit, QuickMenu, Help, Selection, Properties };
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
inline constexpr std::array<Footer, 7> footer = {{{"A", "Abrir", Action::Open},
                                                  {"B", "Voltar", Action::Up},
                                                  {"Y", "Marcar", Action::Mark},
                                                  {"X", "Ações", Action::Context},
                                                  {"L/R", "Painel", Action::Pane},
                                                  {"+", "Menu", Action::Menu},
                                                  {"−", "Rápido", Action::QuickMenu}}};
inline Action touch(int x, int y) {
    if (x >= 22 && x < 312 && y >= 604 && y < 638)
        return Action::Help;
    for (unsigned i = 0; i < footer.size(); ++i) {
        int left = 22 + int(i) * 178;
        if (x >= left && x < left + 168 && y >= 646 && y < 704)
            return footer[i].action;
    }
  return Action::None;
}
inline constexpr std::array<const char *, 7> sections = {
    "Arquivos e pastas", "Transferências",    "Organização", "Sistema", "Sobre",
    "Ajuda e atalhos",   "Sair do aplicativo"};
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
  bool quit = false, cancel = false, menuPending = false;
  void menu() {
    if (!quit)
      menuPending = true;
  }
  void exit(bool confirmed) {
    if (confirmed) {
      cancel = true;
      quit = true;
      menuPending = false;
    }
  }
};
} // namespace sfm::ui::navigation
