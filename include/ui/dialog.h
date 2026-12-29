#pragma once
#include <functional>
#include <string>
#include <vector>
namespace sfm::ui {
using TextMeasure = std::function<int(const std::string &)>;
std::vector<std::string> wrapMeasured(const std::string &text, int width, const TextMeasure &measure);
struct DialogRow {
    std::string text;
    int option = -1;
};
// Tom visual da janela: muda a cor da faixa e o símbolo do título.
enum class Tone { Neutral, Info, Success, Warning, Error, Question };
// Descobre o tom pelo texto quando quem chamou não informou (mensagens antigas).
Tone inferTone(const std::string &title, const std::string &text, size_t options, bool confirmation);
struct Rect {
    int x = 0, y = 0, w = 0, h = 0;
    bool contains(int px, int py) const { return px >= x && px < x + w && py >= y && py < y + h; }
};
// Janela sob medida (0.17): largura e altura acompanham o texto. Páginas e
// botões de página só aparecem quando o conteúdo não cabe numa tela.
class Dialog {
    std::string title_, text_, context_;
    std::vector<std::string> options_;
    TextMeasure measure_;
    std::vector<std::string> descriptions_;
    bool actionsFirst_ = false;
    Tone tone_ = Tone::Neutral;
    int descriptionLines_ = 0;
    int minWidth_ = 0;     // ao atualizar o texto, a janela não encolhe
    int lockedY_ = -1;     // nem muda de lugar (evita pular na tela)
    void build();
    bool visible(int option) const;
    int rowHeight(const DialogRow &row) const { return row.option >= 0 ? optionHeight : lineHeight; }

  public:
    // Limites da tela (85% da largura, margem nas bordas).
    static constexpr int maxWidth = 1040, minWidth = 600, maxHeight = 680, lineHeight = 32, optionHeight = 44,
                         headerHeight = 92, footerHeight = 70;
    static_assert(maxWidth <= 1280 * 85 / 100, "modal dentro de 85% da tela");
    static_assert((1280 - maxWidth) / 2 >= 36, "modal com margem nas bordas");
    // Geometria desta janela, calculada em build().
    int x = 0, y = 0, width = maxWidth, height = 0, contentY = 0, contentHeight = 0;
    Rect backButton, confirmButton, prevButton, nextButton;
    std::vector<std::vector<DialogRow>> pages;
    size_t page = 0;
    int selected = 0;
    Dialog(std::string title, std::string text, std::vector<std::string> options, int selection,
           TextMeasure measure, std::vector<std::string> descriptions = {}, bool actionsFirst = false,
           Tone tone = Tone::Neutral, std::string context = {});
    const std::string &title() const { return title_; }
    const std::string &text() const { return text_; }
    Tone tone() const { return tone_; }
    void text(const std::string &value);
    void move(int delta);
    void turn(int delta);
    int choose(); // -2: avançou página de texto; não executou opção oculta
    int touch(int px, int py);
    int rowY(size_t row) const; // topo da linha `row` na página atual
    bool titleWrapped() const;
    std::string focusedDescription() const;
    void draw() const;
};
} // namespace sfm::ui
