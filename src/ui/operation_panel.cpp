#include "ui/operation_panel.h"
#include "ui/dialog.h"
#include "ui/renderer.h"
#include <algorithm>
#include <cstdlib>
#include <utility>
namespace sfm::ui {
void (*OperationPanel::backdrop)(bool) = nullptr;
PanelAction PanelControls::hit(int x, int y) const {
    if (cancel.contains(x, y))
        return PanelAction::Cancel;
    if (pause.contains(x, y))
        return PanelAction::Pause;
    if (previous.contains(x, y))
        return PanelAction::Previous;
    if (next.contains(x, y))
        return PanelAction::Next;
    return PanelAction::None;
}
OperationPanel::OperationPanel(std::string heading, const std::string &primary, const std::string &detail)
    : title(std::move(heading)) {
    auto widest = [](const Fnt &font, const std::string &text) {
        int width = 0;
        for (size_t at = 0; at < text.size();) {
            const auto end = text.find('\n', at);
            width =
                std::max(width, textWidth(font, text.substr(at, end == std::string::npos ? end : end - at)));
            if (end == std::string::npos)
                break;
            at = end + 1;
        }
        return width;
    };
    (void)widest;
    // Largura fixa: o cartão não muda de tamanho entre estados
    // (gerando código -> código -> progresso -> erro), sem salto/oscilação.
    width_ = 880;
    static_assert(880 <= MODAL_MAX_W, "painel de operação dentro da margem");
    auto measure = [](const std::string &s) { return textWidth(fM, s); };
    titleLines_ = wrapMeasured(title, width_ - 148, [](const std::string &s) { return textWidth(fL, s); });
    const bool longTitle = titleLines_.size() > 2;
    auto lines = wrapMeasured(longTitle ? title + "\n" + primary : primary, width_ - 64, measure);
    if (longTitle) {
        title = "Operação em andamento";
        titleLines_ = wrapMeasured(title, width_ - 148, [](const std::string &s) { return textWidth(fL, s); });
    }
    primaryRows_ = lines.size();
    if (!detail.empty()) {
        const auto extra =
            wrapMeasured(detail, width_ - 64, [](const std::string &s) { return textWidth(fS, s); });
        lines.insert(lines.end(), extra.begin(), extra.end());
    }
    for (size_t at = 0; at < lines.size(); at += pageRows)
        pages.emplace_back(lines.begin() + at, lines.begin() + std::min(at + pageRows, lines.size()));
    if (pages.empty())
        pages.emplace_back();
}
void OperationPanel::turn(int delta) {
    page = size_t(std::clamp(int(page) + delta, 0, int(pages.size()) - 1));
}
PanelLayout OperationPanel::layout() const {
    PanelLayout out;
    out.titleY = 40;
    out.bodyY = out.titleY + int(titleLines_.size()) * 40 + 26;
    int cursor = out.bodyY;
    // Reserva a maior página: trocar de página/estado não muda a altura.
    int bodyH = 0;
    for (size_t p = 0; p < pages.size(); ++p) {
        int h = 0;
        for (size_t i = 0; i < pages[p].size(); ++i) {
            const bool sec = p * pageRows + i >= primaryRows_;
            const bool prevSec = i && (p * pageRows + i - 1 >= primaryRows_);
            if (i && sec && !prevSec)
                h += 8;
            h += sec ? 28 : 34;
        }
        bodyH = std::max(bodyH, h);
    }
    cursor += bodyH;
    out.indicatorY = cursor + 22;
    // Altura estável: indicador, rodapé e atalho sempre reservados, mesmo
    // quando não desenhados neste estado; mínimo igual ao modal de login.
    cursor = out.indicatorY + 64;
    out.footerY = cursor + 16;
    cursor = out.footerY + 44 + 28;
    const int height = std::clamp(cursor + 24, 520, H - 80);
    out.footerY = height - 96; // botões sempre no mesmo lugar, junto à base
    out.card = {(W - width_) / 2, (H - height) / 2, width_, height};
    out.titleY += out.card.y;
    out.bodyY += out.card.y;
    out.indicatorY += out.card.y;
    out.footerY += out.card.y;
    if (download)
        out.controls.pause = {out.card.x + 32, out.footerY, 196, 44};
    if (cancellable)
        out.controls.cancel = {out.card.x + 32 + (download ? 208 : 0), out.footerY, download ? 196 : 220, 44};
    if (pages.size() > 1) {
        out.controls.previous = {out.card.x + width_ - 212, out.footerY, 50, 44};
        out.controls.next = {out.card.x + width_ - 82, out.footerY, 50, 44};
    }
    return out;
}
void OperationPanel::draw(uint64_t frame) const {
    if (active && !paused) markWaiting();
    const auto box = layout();
    const auto &r = box.card;
    if (backdrop) backdrop(r.y >= 96); // cartão alto cobriria o cabeçalho: só o fundo
    else fillGradientV(0, 0, W, H, C_BG, mix(C_BG, Col{0, 0, 0, 255}, 70));
    drawShadow(r.x, r.y, r.w, r.h, 24, 14);
    fillRound(r.x, r.y, r.w, r.h, 24, C_PANEL);
    // Selo de atividade: gira enquanto a operação está em andamento.
    fillCircle(r.x + 62, box.titleY + 18, 30, C_PAN2);
    drawSpinner(r.x + 62, box.titleY + 18, 17, active ? frame : 0, paused ? C_YEL : C_ACC);
    for (size_t i = 0; i < titleLines_.size(); ++i)
        drawText(fL, titleLines_[i], r.x + 108, box.titleY + int(i) * 40, C_TXT);
    int y = box.bodyY;
    for (size_t i = 0; i < pages[page].size(); ++i) {
        if (i && secondary(i) && !secondary(i - 1))
            y += 8;
        drawText(secondary(i) ? fS : fM, pages[page][i], r.x + 32, y, secondary(i) ? C_READ : C_TXT);
        y += secondary(i) ? 28 : 34;
    }
    if (total) {
        const double ratio = double(std::min(done, total)) / double(total);
        fillRound(r.x + 32, box.indicatorY, r.w - 64, 16, 8, C_PAN2);
        if (ratio > 0)
            fillRound(r.x + 32, box.indicatorY, std::max(16, int((r.w - 64) * ratio)), 16, 8, C_ACC);
        drawText(fS, std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%", r.x + r.w - 32, box.indicatorY + 22, C_READ, 0,
                 1);
    } else if (active) {
        // Sem total conhecido: um trecho percorre a barra, sem fingir porcentagem.
        const int track = r.w - 64, segment = track / 5, steps = 24;
        fillRound(r.x + 32, box.indicatorY, track, 16, 8, C_PAN2);
        fillRound(r.x + 32 + (track - segment) * std::abs(int(frame % (2 * steps)) - steps) / steps, box.indicatorY,
                  segment, 16, 8, C_ACC);
    }
    // Sparkline de velocidade (estilo SpeedSparklineView do TorrentShopNX):
    // faixa entre a barra de progresso e os botões do rodapé; valores já
    // normalizados pelo chamador (0..1), polyline fina na cor de destaque.
    if (!sparkline.empty()) {
        const int sx = r.x + 32, sy = box.indicatorY + 50, sw = r.w - 64, sh = 20;
        double mx = 0;
        for (double v : sparkline) mx = std::max(mx, v);
        if (mx <= 0) mx = 1;
        fillRound(sx, sy + sh - 1, sw, 1, 0, C_PAN2); // linha de base
        const size_t n = sparkline.size();
        for (size_t i = 1; i < n; ++i) {
            const int x0 = sx + int((i - 1) * sw / double(n - 1));
            const int x1 = sx + int(i * sw / double(n - 1));
            const int y0 = sy + sh - 1 - int(sparkline[i - 1] / mx * double(sh - 2));
            const int y1 = sy + sh - 1 - int(sparkline[i] / mx * double(sh - 2));
            drawLine(x0, y0, x1, y1, 2, C_ACC);
        }
    }
    auto button = [](const PanelRect &area, const std::string &text) {
        if (!area.w)
            return;
        fillRound(area.x, area.y, area.w, area.h, 14, C_PAN2);
        drawText(fM, text, area.x + area.w / 2, area.y + 8, C_TXT, 0, 2);
    };
    button(box.controls.cancel, "B — Cancelar");
    button(box.controls.pause, paused ? "X — Continuar" : "X — Pausar");
    if (pages.size() > 1) {
        button(box.controls.previous, "←");
        button(box.controls.next, "→");
        drawText(fS, std::to_string(page + 1) + "/" + std::to_string(pages.size()), r.x + r.w - 122,
                 box.footerY + 12, C_READ, 0, 2);
    }
    if (quick && (download || total))
        drawText(fS, "ZR — Detalhes", r.x + 32, box.footerY + 50, C_READ);
}
} // namespace sfm::ui
