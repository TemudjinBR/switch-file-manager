#include "ui/guide.h"
#include "ui/dialog.h"
#include "ui/help.h"
#include "ui/renderer.h"
#include <algorithm>
#include "ui/i18n.h"
namespace sfm::ui {
static const char *topics[] = {"Comece aqui",        "Seleção e busca", "Operações seguras",
                               "ZIP e RAR",       "Computador (FTP)", "Google Drive",
                               "Tarefas do microSD", "Seus controles",  "Atualizações"};
static const char *keys[] = {
    "A abrir  •  [L]/[R] painel",  "Y marcar  •  ZL+Y opções de seleção",       "X ações  •  B cancelar",
    "A abrir ZIP/RAR  •  X ações", "− Início › Computador (FTP)",    "X pausar download  •  B cancelar",
    "+ Menu › Fila de cópias e movimentos",  "+ Menu  •  − Início  •  X Ações", "+ Menu › Configurações › Sistema"};
void Guide::build() {
    pages = {{}};
    page = 0;
    int used = 0;
    // Traduz cada parágrafo inteiro antes de quebrar as linhas (a tabela de
    // tradução casa frases completas, não pedaços de linha).
    const auto text = sfm::i18n::tr(help::chapters()[chapter].second);
    size_t start = 0;
    unsigned part = 0;
    while (start < text.size()) {
        const auto end = text.find('\n', start);
        auto lines = wrapMeasured(text.substr(start, end == std::string::npos ? end : end - start), 1000,
                                  [](const std::string &s) { return textWidth(fM, s); });
        for (size_t at = 0; at < lines.size(); at += 4) {
            const size_t count = std::min(size_t(4), lines.size() - at);
            int height = 52 + int(count) * 34;
            if (used + height > 420 && !pages.back().empty()) {
                pages.emplace_back();
                used = 0;
            }
            std::string heading = at          ? "Continuação"
                                  : part == 0 ? "Como usar"
                                  : part == 1 ? "Na prática"
                                              : "Cuidados e limites";
            pages.back().push_back({heading, {lines.begin() + at, lines.begin() + at + count}});
            used += height;
        }
        ++part;
        if (end == std::string::npos)
            break;
        start = end + 1;
    }
}
void Guide::move(int dx, int dy) {
    if (chapter >= 0) {
        turn(dx ? dx : dy);
        return;
    }
    selected = (selected + dx + dy * 3 + 9) % 9;
}
void Guide::turn(int delta) {
    if (chapter >= 0)
        page = size_t(std::clamp(int(page) + delta, 0, int(pages.size()) - 1));
}
void Guide::open() {
    if (chapter < 0) {
        chapter = selected;
        build();
    } else
        turn(1);
}
bool Guide::back() {
    if (chapter < 0)
        return true;
    chapter = -1;
    page = 0;
    return false;
}
void Guide::touch(int px, int py) {
    if (chapter < 0) {
        for (int i = 0; i < 9; ++i) {
            const int x = 80 + i % 3 * 376, y = 140 + i / 3 * 146;
            if (px >= x && px < x + 360 && py >= y && py < y + 130) {
                selected = i;
                open();
                return;
            }
        }
    } else if (py >= 616 && py < 674) {
        if (px >= 780 && px < 960)
            turn(-1);
        if (px >= 980 && px < 1200)
            turn(1);
    }
}
void Guide::draw() const {
    fillGradientV(0, 0, W, H, C_BG, mix(C_BG, Col{0, 0, 0, 255}, 70));
    fillRound(40, 36, 6, 62, 3, C_ACC);
    const auto chapters = help::chapters();
    drawText(fL, chapter < 0 ? "Ajuda e atalhos" : chapters[chapter].first, 80, 38, C_TXT, 1040);
    drawWrapped(fM, chapter < 0 ? "Escolha um cartão. Você pode ler sem alterar seus arquivos."
                                : keys[chapter],
                80, 90, 1040, 32, C_READ);
    if (chapter < 0) {
        for (int i = 0; i < 9; ++i) {
            const int x = 80 + i % 3 * 376, y = 140 + i / 3 * 146;
            if (i == selected)
                fillRound(x - 3, y - 3, 366, 136, 13, C_ACC);
            fillRound(x, y, 360, 130, 10, i == selected ? C_ACCD : C_PANEL);
            drawText(fS, topics[i], x + 18, y + 12, C_TXT, 324);
            auto lines =
                wrapMeasured(sfm::i18n::trExact(chapters[i].first), 324, [](const std::string &s) { return textWidth(fM, s); });
            // No máximo 2 linhas no cartão; o resto vira "…".
            for (size_t row = 0; row < lines.size() && row < 2; ++row)
                drawText(fM, row == 1 && lines.size() > 2 ? lines[row] + "…" : lines[row], x + 18, y + 46 + int(row) * 32,
                         C_TXT, 324, 0, false);
        }
    } else {
        int y = 160;
        for (const auto &section : pages[page]) {
            int h = 42 + int(section.lines.size()) * 34;
            fillRound(80, y, 1112, h, 12, C_PANEL);
            drawText(fS, section.heading, 104, y + 10, C_ACC, 1040);
            for (size_t i = 0; i < section.lines.size(); ++i)
                drawText(fM, section.lines[i], 104, y + 40 + int(i) * 34, C_TXT, 1040, 0, false);
            y += h + 10;
        }
        drawText(fS, sfm::i18n::trExact("Página") + " " + std::to_string(page + 1) + "/" + std::to_string(pages.size()),
                 1192, 128, C_READ, 0, 1, false);
        fillRound(780, 616, 180, 58, 10, C_PAN2);
        fillRound(980, 616, 212, 58, 10, C_PAN2);
        drawText(fM, "← Anterior", 870, 631, page ? C_TXT : C_READ, 0, 2);
        drawText(fM, "Próxima →", 1086, 631, page + 1 < pages.size() ? C_TXT : C_READ, 0, 2);
    }
    fillRound(80, 616, 260, 58, 10, C_PAN2);
    drawText(fM, chapter < 0 ? "B  Voltar" : "B  Assuntos", 210, 631, C_TXT, 0, 2);
    drawText(fS, chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas", 370,
             636, C_READ, 820);
}
} // namespace sfm::ui
