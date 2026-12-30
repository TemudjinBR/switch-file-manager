#include "ui/dialog.h"
#include "ui/renderer.h"
#include "ui/i18n.h"
#include <algorithm>
#include <cctype>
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

static std::string lowerAscii(std::string s) {
    for (auto &c : s) c = char(std::tolower((unsigned char)c));
    return s;
}

Tone inferTone(const std::string &title, const std::string &text, size_t options, bool confirmation) {
    const std::string all = lowerAscii(title + "\n" + text);
    auto has = [&](std::initializer_list<const char *> words) {
        for (const char *w : words)
            if (all.find(w) != std::string::npos) return true;
        return false;
    };
    // Menus com muitas opções ficam neutros: palavras soltas (como "instalados")
    // não devem pintar um menu de verde ou vermelho.
    if (options > 2) return Tone::Neutral;
    if (has({"falha", "erro", "falhou", "não foi possível", "nao foi possivel", "sem rede", "inválid", "invalid",
             "interrompid", "não pôde", "não puderam", "negad"}))
        return Tone::Error;
    if (confirmation && has({"apagar", "excluir", "remover", "desinstalar", "esquecer", "sair", "substituir",
                             "sobrescrever", "desconectar", "cancelar operação"}))
        return Tone::Warning;
    if (has({"concluíd", "concluid", "pronto", "sucesso", "liberado", "liberados", "instalado", "enviado",
             "verificado", "salvo", "copiado", "movido", "atualizado"}))
        return Tone::Success;
    if (has({"atenção", "atenÇÃo", "ATENÇÃO", "aviso", "cuidado", "espaço insuficiente", "arquivo grande"}))
        return Tone::Warning;
    if (confirmation) return Tone::Question;
    return options <= 1 ? Tone::Info : Tone::Neutral;
}

static Col toneColor(Tone tone) {
    switch (tone) {
    case Tone::Success: return C_GRN;
    case Tone::Warning: return C_YEL;
    case Tone::Error: return C_RED;
    default: return C_ACC;
    }
}

Dialog::Dialog(std::string title, std::string text, std::vector<std::string> options, int selection,
               TextMeasure measure, std::vector<std::string> descriptions, bool actionsFirst, Tone tone,
               std::string context)
    : title_(sfm::i18n::tr(title)), text_(sfm::i18n::tr(text)), context_(std::move(context)),
      options_(std::move(options)), measure_(std::move(measure)), descriptions_(std::move(descriptions)),
      actionsFirst_(actionsFirst), tone_(tone) {
    // Tradução feita antes de medir, para quebrar as linhas no idioma certo.
    for (auto &option : options_) option = sfm::i18n::tr(option);
    for (auto &value : descriptions_) value = sfm::i18n::tr(value);
    selected = std::max(0, std::min(selection, int(options_.size()) - 1));
    build();
}

bool Dialog::titleWrapped() const { return textWidth(fL, title_) > maxWidth - 116; }

void Dialog::build() {
    // 1) Largura: a menor que deixa opções numa linha e o texto curto.
    static constexpr int widths[] = {minWidth, 720, 840, 960, maxWidth};
    for (int candidate : widths) {
        if (candidate < minWidth_ && candidate != maxWidth) continue;
        width = candidate;
        bool fits = titleWrapped() || textWidth(fL, title_) <= candidate - 116;
        for (const auto &option : options_)
            fits = fits && measure_(option) <= candidate - 104;
        if (fits && !text_.empty())
            fits = wrapMeasured(text_, candidate - 80, measure_).size() <= 7;
        if (fits) break;
    }
    // 2) Linhas do conteúdo.
    std::vector<DialogRow> flow;
    if (titleWrapped()) {
        for (const auto &line : wrapMeasured(title_, width - 80, measure_))
            flow.push_back({line, -1});
        flow.push_back({"", -1});
    }
    auto textRows = [&] {
        if (!text_.empty()) {
            for (const auto &line : wrapMeasured(text_, width - 80, measure_))
                flow.push_back({line, -1});
            if (!actionsFirst_ && !options_.empty())
                flow.push_back({"", -1});
        }
    };
    auto optionRows = [&] {
        for (size_t i = 0; i < options_.size(); ++i)
            for (const auto &line : wrapMeasured(options_[i], width - 104, measure_))
                flow.push_back({line, int(i)});
        if (actionsFirst_ && !text_.empty())
            flow.push_back({"", -1});
    };
    if (actionsFirst_) {
        optionRows();
        textRows();
    } else {
        textRows();
        optionRows();
    }
    while (!flow.empty() && flow.back().option < 0 && flow.back().text.empty()) flow.pop_back();
    // 3) Caixa "sobre esta opção": altura fixa pela maior descrição (não pula).
    descriptionLines_ = 0;
    for (const auto &value : descriptions_)
        if (!value.empty())
            descriptionLines_ = std::max(descriptionLines_,
                                         int(std::min<size_t>(4, wrapMeasured(value, width - 80, [](const std::string &v) {
                                                                      return textWidth(fS, v);
                                                                  }).size())));
    const int descBox = descriptionLines_ ? 46 + descriptionLines_ * 28 + 10 : 0;
    // 4) Páginas pela altura disponível.
    const int available = maxHeight - headerHeight - footerHeight - descBox - 12;
    pages.clear();
    std::vector<DialogRow> current;
    int used = 0;
    for (const auto &row : flow) {
        const int h = rowHeight(row);
        if (!current.empty() && used + h > available) {
            pages.push_back(std::move(current));
            current.clear();
            used = 0;
        }
        if (current.empty() && row.option < 0 && row.text.empty()) continue; // página não começa em branco
        current.push_back(row);
        used += h;
    }
    if (!current.empty() || pages.empty()) pages.push_back(std::move(current));
    page = std::min(page, pages.size() - 1);
    contentHeight = 0;
    for (const auto &p : pages) {
        int h = 0;
        for (const auto &row : p) h += rowHeight(row);
        contentHeight = std::max(contentHeight, h);
    }
    height = headerHeight + contentHeight + (descBox ? descBox + 8 : 0) + footerHeight + 12;
    x = (W - width) / 2;
    y = std::max(20, (H - height) / 2);
    if (lockedY_ >= 0 && lockedY_ + height <= H - 20) y = lockedY_;
    contentY = y + headerHeight;
    // 5) Rodapé: A confirma, B volta, páginas só se houver mais de uma.
    const int fy = y + height - footerHeight + 16;
    confirmButton = {x + 24, fy, keyHintWidth("A", options_.size() <= 1 ? "OK" : "Escolher"), 36};
    backButton = {confirmButton.x + confirmButton.w + 18, fy, keyHintWidth("B", "Voltar"), 36};
    if (pages.size() > 1) {
        nextButton = {x + width - 24 - 150, fy - 2, 150, 40};
        prevButton = {nextButton.x - 12 - 150, fy - 2, 150, 40};
    } else {
        nextButton = prevButton = {};
    }
}

void Dialog::text(const std::string &value) {
    const std::string translated = sfm::i18n::tr(value);
    if (translated != text_) {
        text_ = translated;
        minWidth_ = width;
        lockedY_ = y;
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
int Dialog::rowY(size_t row) const {
    int yy = contentY;
    for (size_t i = 0; i < row && i < pages[page].size(); ++i) yy += rowHeight(pages[page][i]);
    return yy;
}
int Dialog::touch(int px, int py) {
    if (px < x || px >= x + width || py < y || py >= y + height)
        return -1;
    if (backButton.contains(px, py))
        return -1;
    if (confirmButton.contains(px, py))
        return choose();
    if (prevButton.w && prevButton.contains(px, py)) {
        turn(-1);
        return -2;
    }
    if (nextButton.w && nextButton.contains(px, py)) {
        turn(1);
        return -2;
    }
    for (size_t i = 0; i < pages[page].size(); ++i) {
        const auto &row = pages[page][i];
        const int top = rowY(i);
        if (row.option >= 0 && px >= x + 20 && px < x + width - 20 && py >= top && py < top + rowHeight(row))
            return row.option;
    }
    return -2;
}
std::string Dialog::focusedDescription() const {
    return selected >= 0 && size_t(selected) < descriptions_.size() ? descriptions_[selected] : std::string();
}

static void toneGlyph(Tone tone, int cx, int cy) {
    const Col white{255, 255, 255, 255};
    switch (tone) {
    case Tone::Success:
        drawLine(cx - 9, cy + 1, cx - 3, cy + 7, 4, white);
        drawLine(cx - 3, cy + 7, cx + 9, cy - 6, 4, white);
        return;
    case Tone::Error:
        drawLine(cx - 7, cy - 7, cx + 7, cy + 7, 4, white);
        drawLine(cx + 7, cy - 7, cx - 7, cy + 7, 4, white);
        return;
    case Tone::Warning:
        fillRound(cx - 2, cy - 11, 5, 14, 2, Col{30, 30, 30, 255});
        fillCircle(cx, cy + 9, 3, Col{30, 30, 30, 255});
        return;
    case Tone::Info:
        fillCircle(cx, cy - 9, 3, white);
        fillRound(cx - 2, cy - 3, 5, 14, 2, white);
        return;
    case Tone::Question:
        drawText(fM, "?", cx, cy - fM.asc * 6 / 10, white, 0, 2);
        return;
    default:
        for (int i = -1; i <= 1; ++i) fillRound(cx - 9, cy - 2 + i * 7, 18, 4, 2, white);
        return;
    }
}

void Dialog::draw() const {
    fillRect(0, 0, W, H, Col{0, 0, 0, 170});
    drawShadow(x, y, width, height, 24, 14);
    const Col accent = toneColor(tone_);
    fillRound(x, y, width, height, 24, accent);
    fillRound(x, y + 4, width, height - 4, 24, C_PANEL);
    // Cabeçalho: símbolo do tom, caminho do menu e título.
    fillCircle(x + 50, y + 48, 24, accent);
    toneGlyph(tone_, x + 50, y + 48);
    const int titleY = context_.empty() ? y + 28 : y + 40;
    if (!context_.empty()) {
        // Caminho do menu traduzido parte por parte ("Menu principal › Sistema").
        std::string shown;
        for (size_t at = 0; at <= context_.size();) {
            size_t end = context_.find(" › ", at);
            if (end == std::string::npos) end = context_.size();
            shown += (shown.empty() ? "" : " › ") + sfm::i18n::tr(context_.substr(at, end - at));
            at = end + std::string(" › ").size();
        }
        drawText(fXS, shown, x + 88, y + 18, C_DIM, width - 120, 0, false);
    }
    drawText(fL, titleWrapped() ? sfm::i18n::tr("Detalhes") : title_, x + 88, titleY, C_TXT, width - 116, 0, false);
    fillRect(x + 24, y + headerHeight - 10, width - 48, 1, C_PAN2);
    // Conteúdo.
    for (size_t i = 0; i < pages[page].size(); ++i) {
        const auto &row = pages[page][i];
        const int yy = rowY(i);
        if (row.option >= 0) {
            const bool focus = row.option == selected;
            fillRound(x + 20, yy + 3, width - 40, optionHeight - 6, 12, focus ? C_ACCD : C_PAN2);
            if (focus) {
                fillRound(x + 24, yy + 10, 5, optionHeight - 20, 2, C_ACC);
                drawText(fM, "›", x + width - 46, yy + (optionHeight - fM.px) / 2 - 3, C_TXT);
            }
            drawText(fM, row.text, x + 42, yy + (optionHeight - fM.px) / 2 - 2, C_TXT, width - 104, 0, false);
        } else {
            drawText(fM, row.text, x + 40, yy + 2, C_READ, width - 80, 0, false);
        }
    }
    if (descriptionLines_) {
        const int by = contentY + contentHeight + 8;
        const int bh = 46 + descriptionLines_ * 28;
        fillRound(x + 20, by, width - 40, bh, 12, C_PAN2);
        drawText(fXS, "SOBRE ESTA OPÇÃO", x + 40, by + 12, C_ACC);
        const auto lines = wrapMeasured(focusedDescription(), width - 80,
                                        [](const std::string &value) { return textWidth(fS, value); });
        const size_t shown = std::min<size_t>(lines.size(), size_t(descriptionLines_));
        for (size_t i = 0; i < shown; ++i)
            drawText(fS, i + 1 == shown && lines.size() > shown ? lines[i] + " …" : lines[i], x + 40,
                     by + 38 + int(i) * 28, C_TXT, width - 80);
    }
    // Rodapé.
    fillRect(x + 24, y + height - footerHeight, width - 48, 1, C_PAN2);
    drawKeyHint("A", options_.size() <= 1 ? "OK" : "Escolher", confirmButton.x, confirmButton.y, C_TXT);
    drawKeyHint("B", "Voltar", backButton.x, backButton.y, C_TXT);
    if (pages.size() > 1) {
        drawText(fS, std::to_string(page + 1) + " / " + std::to_string(pages.size()), prevButton.x - 16,
                 prevButton.y + 8, C_READ, 0, 1);
        fillRound(prevButton.x, prevButton.y, prevButton.w, prevButton.h, 12, page > 0 ? C_PAN2 : C_SEL);
        drawText(fS, "‹ Anterior", prevButton.x + prevButton.w / 2, prevButton.y + 8, page > 0 ? C_TXT : C_DIM, 0, 2);
        const bool more = page + 1 < pages.size();
        fillRound(nextButton.x, nextButton.y, nextButton.w, nextButton.h, 12, more ? C_ACCD : C_SEL);
        drawText(fS, "Próxima ›", nextButton.x + nextButton.w / 2, nextButton.y + 8, more ? C_TXT : C_DIM, 0, 2);
    }
}
} // namespace sfm::ui
