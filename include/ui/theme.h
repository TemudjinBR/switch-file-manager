// Switch File Manager — temas de cores (como os temas básicos do TinWoo).
// Cada tema troca as cores globais do renderer; o contraste mínimo de cada um
// é conferido em tests/host/ux.cpp.
#pragma once
#include <cstddef>
#include <string>
#include "ui/renderer.h"

namespace sfm::ui {

struct Palette { Col bg, panel, pan2, sel, acc, accd, txt, dim, read, red, grn, yel; };
struct Theme { const char* name; Palette p; };

inline constexpr Theme kThemes[] = {
    {"Escuro (padrão)", {{11, 15, 24, 255}, {22, 29, 43, 255}, {35, 47, 66, 255}, {43, 57, 77, 255}, {62, 174, 241, 255},
                         {35, 105, 156, 255}, {232, 237, 247, 255}, {125, 137, 163, 255}, {190, 203, 224, 255},
                         {244, 106, 106, 255}, {84, 214, 140, 255}, {250, 204, 21, 255}}},
    {"Claro", {{232, 236, 243, 255}, {255, 255, 255, 255}, {226, 232, 240, 255}, {210, 224, 240, 255}, {0, 96, 170, 255},
               {176, 208, 240, 255}, {18, 26, 38, 255}, {88, 99, 118, 255}, {40, 52, 72, 255},
               {184, 32, 32, 255}, {18, 128, 64, 255}, {196, 134, 0, 255}}},
    {"Azul-marinho", {{7, 18, 36, 255}, {13, 30, 56, 255}, {24, 47, 80, 255}, {33, 60, 99, 255}, {92, 192, 255, 255},
                      {28, 88, 148, 255}, {235, 242, 252, 255}, {132, 152, 182, 255}, {198, 214, 238, 255},
                      {248, 112, 112, 255}, {88, 220, 150, 255}, {250, 210, 40, 255}}},
    {"Verde", {{9, 20, 14, 255}, {17, 34, 24, 255}, {28, 52, 37, 255}, {37, 66, 47, 255}, {96, 216, 142, 255},
               {28, 106, 66, 255}, {232, 246, 237, 255}, {130, 162, 142, 255}, {198, 228, 208, 255},
               {244, 112, 106, 255}, {120, 232, 160, 255}, {240, 210, 60, 255}}},
    {"Roxo", {{17, 11, 29, 255}, {29, 21, 47, 255}, {44, 33, 69, 255}, {57, 43, 87, 255}, {182, 138, 255, 255},
              {94, 60, 158, 255}, {241, 235, 252, 255}, {152, 140, 178, 255}, {216, 206, 238, 255},
              {250, 112, 128, 255}, {104, 220, 160, 255}, {250, 206, 64, 255}}},
};
inline constexpr std::size_t kThemeCount = sizeof(kThemes) / sizeof(kThemes[0]);

inline void applyTheme(std::size_t index) {
    const Palette& p = kThemes[index < kThemeCount ? index : 0].p;
    C_BG = p.bg; C_PANEL = p.panel; C_PAN2 = p.pan2; C_SEL = p.sel; C_ACC = p.acc; C_ACCD = p.accd;
    C_TXT = p.txt; C_DIM = p.dim; C_READ = p.read; C_RED = p.red; C_GRN = p.grn; C_YEL = p.yel;
}

// Arquivo config/tema.txt guarda o nome; desconhecido volta ao padrão.
inline std::size_t themeIndex(const std::string& name) {
    for (std::size_t i = 0; i < kThemeCount; ++i)
        if (name == kThemes[i].name) return i;
    return 0;
}

} // namespace sfm::ui
