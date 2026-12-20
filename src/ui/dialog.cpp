#include "ui/dialog.h"
#include "ui/renderer.h"
#include <algorithm>
#include <utility>
namespace sfm::ui {
std::vector<std::string> wrapMeasured(const std::string &text, int width, const TextMeasure &measure) {
    std::vector<std::string> lines;
    std::string line;
    for (size_t i = 0; i < text.size();) {
        if (text[i] == '\r') {
            lines.push_back(line);
            line.clear();
            ++i;
            if (i < text.size() && text[i] == '\n')
                ++i;
            continue;
        }
        if (text[i] == '\n') {
            lines.push_back(line);
            line.clear();
            ++i;
            continue;
        }
        size_t count = 1;
        unsigned char c = text[i];
        if (c >= 0xc2 && c <= 0xdf)
            count = 2;
        else if (c >= 0xe0 && c <= 0xef)
            count = 3;
        else if (c >= 0xf0 && c <= 0xf4)
            count = 4;
        if (i + count > text.size())
            count = 1;
        std::string next = text.substr(i, count);
        if (!line.empty() && measure(line + next) > width) {
            size_t space = line.find_last_of(' ');
            if (space != std::string::npos && space > 0) {
                lines.push_back(line.substr(0, space + 1));
                line.erase(0, space + 1);
            } else {
                lines.push_back(line);
                line.clear();
            }
        }
        line += next;
        i += count;
    }
    if (!line.empty() || lines.empty())
        lines.push_back(line);
    return lines;
}
Dialog::Dialog(std::string title, std::string text, std::vector<std::string> options, int selection,
               TextMeasure measure, std::vector<std::string> descriptions, bool actionsFirst)
    : title_(std::move(title)), text_(std::move(text)), options_(std::move(options)),
      measure_(std::move(measure)), descriptions_(std::move(descriptions)), actionsFirst_(actionsFirst) {
    selected = std::max(0, std::min(selection, int(options_.size()) - 1));
    build();
}
void Dialog::build() {
    std::vector<DialogRow> flow;
    // Título longo também permanece integralmente disponível no documento.
    if (textWidth(fL, title_) > width - 56) {
        for (const auto &line : wrapMeasured(title_, width - 80, measure_))
            flow.push_back({line, -1});
        flow.push_back({"", -1});
    }
    auto textRows = [&] {
        if (!text_.empty()) {
            for (const auto &line : wrapMeasured(text_, width - 80, measure_))
                flow.push_back({line, -1});
            if (!actionsFirst_)
                flow.push_back({"", -1});
        }
    };
    auto optionRows = [&] {
        for (size_t i = 0; i < options_.size(); ++i)
            for (const auto &line : wrapMeasured(options_[i], width - 96, measure_))
                flow.push_back({line, int(i)});
    };
    if (actionsFirst_) {
        optionRows();
        textRows();
    } else {
        textRows();
        optionRows();
    }
    pages.clear();
    for (size_t at = 0; at < flow.size(); at += rowLimit())
        pages.emplace_back(flow.begin() + at, flow.begin() + std::min(flow.size(), at + rowLimit()));
    if (pages.empty())
        pages.emplace_back();
    page = std::min(page, pages.size() - 1);
}
void Dialog::text(const std::string &value) {
    if (value != text_) {
        text_ = value;
        build();
    }
}
bool Dialog::visible(int option) const {
    for (const auto &row : pages[page])
        if (row.option == option)
            return true;
    return false;
}
void Dialog::turn(int delta) {
    page = size_t(std::max(0, std::min(int(pages.size()) - 1, int(page) + delta)));
    if (!visible(selected))
        for (const auto &row : pages[page])
            if (row.option >= 0) {
                selected = row.option;
                break;
            }
}
void Dialog::move(int delta) {
    bool hasOptions = false;
    for (const auto &row : pages[page])
        hasOptions |= row.option >= 0;
    if (!hasOptions) {
        turn(delta);
        return;
    }
    if (options_.empty())
        return;
    selected = (selected + delta + int(options_.size())) % int(options_.size());
    if (visible(selected))
        return;
    for (size_t i = 0; i < pages.size(); ++i)
        for (const auto &row : pages[i])
            if (row.option == selected) {
                page = i;
                return;
            }
}
int Dialog::choose() {
    if (visible(selected))
        return selected;
    turn(1);
    return -2;
}
int Dialog::touch(int px, int py) {
    if (px < x || px >= x + width || py < y || py >= y + height)
        return -1;
    if (py >= 574 && py < 618) {
        if (px >= 148 && px < 348)
            return -1;
        if (px >= 650 && px < 870)
            turn(-1);
        if (px >= 890 && px < 1130)
            turn(1);
        return -2;
    }
    if (px >= 140 && px < 1140 && py >= contentY && py < contentY + rows * lineHeight) {
        size_t at = size_t((py - contentY) / lineHeight);
        if (at < pages[page].size() && pages[page][at].option >= 0)
            return pages[page][at].option;
    }
    return -2;
}
std::string Dialog::focusedDescription() const {
    return selected >= 0 && size_t(selected) < descriptions_.size() ? descriptions_[selected] : std::string();
}
void Dialog::draw() const {
    fillRect(0, 0, W, H, Col{0, 0, 0, 175});
    fillRound(x, y, width, height, 18, C_PANEL);
    drawText(fL, textWidth(fL, title_) > width - 56 ? "Detalhes" : title_, x + 28, y + 20, C_TXT);
    drawText(fS, "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()), x + width - 28,
             y + 72, C_READ, 0, 1);
    for (size_t i = 0; i < pages[page].size(); ++i) {
        const auto &row = pages[page][i];
        int yy = contentY + int(i) * lineHeight;
        if (row.option >= 0)
            fillRound(x + 20, yy - 1, width - 40, lineHeight - 2, 5,
                      row.option == selected ? C_ACCD : C_PAN2);
        if (row.option == selected && row.option >= 0)
            fillRound(x + 23, yy + 3, 5, lineHeight - 10, 2, C_ACC);
        drawText(fM, row.text, x + 40, yy, row.option >= 0 ? C_TXT : C_READ, width - 80);
    }
    if (!descriptions_.empty()) {
        fillRound(x + 20, 370, width - 40, 174, 8, C_PAN2);
        drawText(fS, "O QUE ESTA OPÇÃO FAZ", x + 40, 379, C_ACC);
        const auto lines = wrapMeasured(focusedDescription(), width - 80,
                                        [](const std::string &value) { return textWidth(fM, value); });
        // Trava de layout: no máximo quatro linhas dentro da caixa; se um
        // texto futuro passar disso, a última linha indica continuação em
        // vez de vazar sobre o rodapé.
        const size_t shown = std::min<size_t>(lines.size(), 4);
        for (size_t i = 0; i < shown; ++i)
            drawText(fM, i + 1 == shown && lines.size() > shown ? lines[i] + " …" : lines[i],
                     x + 40, 410 + int(i) * 32, C_TXT, width - 80);
    }
    drawText(fS, "↑/↓ opções | ←/→ ou ZL/ZR páginas | A confirmar/avançar", x + 28, 550, C_READ);
    fillRound(148, 574, 200, 44, 9, C_PAN2);
    drawText(fM, "B  Voltar", 248, 581, C_TXT, 0, 2);
    fillRound(650, 574, 220, 44, 9, C_PAN2);
    drawText(fS, "← Anterior", 760, 584, C_TXT, 0, 2);
    fillRound(890, 574, 240, 44, 9, C_PAN2);
    drawText(fS, "Próxima →", 1010, 584, C_TXT, 0, 2);
}
} // namespace sfm::ui
