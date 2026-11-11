#include "ui/operation_panel.h"
#include "ui/dialog.h"
#include "ui/renderer.h"
#include <algorithm>
#include <utility>
namespace sfm::ui {
OperationPanel::OperationPanel(std::string heading, const std::string &body) : title(std::move(heading)) {
    const bool longTitle =
        wrapMeasured(title, 1000, [](const std::string &s) { return textWidth(fL, s); }).size() > 2;
    auto lines = wrapMeasured(longTitle ? title + "\n" + body : body, 1000,
                              [](const std::string &s) { return textWidth(fM, s); });
    if (longTitle)
        title = "Operação em andamento";
    for (size_t at = 0; at < lines.size(); at += 7)
        pages.emplace_back(lines.begin() + at, lines.begin() + std::min(at + 7, lines.size()));
    if (pages.empty())
        pages.emplace_back();
}
void OperationPanel::turn(int delta) {
    page = size_t(std::clamp(int(page) + delta, 0, int(pages.size()) - 1));
}
void OperationPanel::draw() const {
    fillRect(0, 0, W, H, C_BG);
    fillRound(100, 70, 1080, 580, 18, C_PANEL);
    const auto headings = wrapMeasured(title, 1000, [](const std::string &s) { return textWidth(fL, s); });
    // Títulos internos têm até duas linhas; títulos extensos integram o corpo no
    // chamador.
    for (size_t i = 0; i < headings.size(); ++i)
        drawText(fL, headings[i], 140, 96 + int(i) * 40, C_TXT);
    drawText(fS, "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()), 1140, 183, C_READ,
             0, 1);
    for (size_t i = 0; i < pages[page].size(); ++i)
        drawText(fM, pages[page][i], 140, 218 + int(i) * 34, C_TXT);
    if (total) {
        const double ratio = double(std::min(done, total)) / double(total);
        fillRound(140, 482, 1000, 14, 7, C_PAN2);
        if (ratio > 0)
            fillRound(140, 482, std::max(14, int(1000 * ratio)), 14, 7, C_GRN);
        drawText(fM, std::to_string(int(ratio * 100)) + "%", 1140, 507, C_TXT, 0, 1);
    } else
        drawText(fM, "Em andamento — total ainda desconhecido", 140, 502, C_READ);
    drawText(fS,
             quick ? "− Menu rápido  |  + Menu após operação  |  ZR Detalhes"
                   : "Aguarde a conclusão desta etapa.",
             140, 551, C_READ);
    if (cancellable) {
        fillRound(440, 590, 280, 42, 8, C_PAN2);
        drawText(fM, "B  Cancelar", 580, 596, C_TXT, 0, 2);
    }
    if (download) {
        fillRound(140, 590, 280, 42, 8, C_PAN2);
        drawText(fM, paused ? "X  Continuar" : "X  Pausar", 280, 596, C_TXT, 0, 2);
    }
    if (pages.size() > 1) {
        fillRound(780, 590, 140, 42, 8, C_PAN2);
        fillRound(940, 590, 140, 42, 8, C_PAN2);
        drawText(fM, "←", 850, 596, C_TXT, 0, 2);
        drawText(fM, "→", 1010, 596, C_TXT, 0, 2);
    }
}
} // namespace sfm::ui
