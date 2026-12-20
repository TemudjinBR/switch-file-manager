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
class Dialog {
    std::string title_, text_;
    std::vector<std::string> options_;
    TextMeasure measure_;
    std::vector<std::string> descriptions_;
    bool actionsFirst_ = false;
    size_t rowLimit() const { return descriptions_.empty() ? rows : 7; }
    void build();
    bool visible(int option) const;

  public:
    static constexpr int width = 1040, x = (1280 - width) / 2, y = 20, height = 610, lineHeight = 32,
                         rows = 13, contentY = 126;
    static_assert(width <= 1280 * 85 / 100, "modal dentro de 85% da tela");
    static_assert(x >= 36 && x + width <= 1280 - 36, "modal com margem nas bordas");
    std::vector<std::vector<DialogRow>> pages;
    size_t page = 0;
    int selected = 0;
    Dialog(std::string title, std::string text, std::vector<std::string> options, int selection,
           TextMeasure measure, std::vector<std::string> descriptions = {}, bool actionsFirst = false);
    const std::string &title() const { return title_; }
    const std::string &text() const { return text_; }
    void text(const std::string &value);
    void move(int delta);
    void turn(int delta);
    int choose(); // -2: avançou página de texto; não executou opção oculta
    int touch(int px, int py);
    std::string focusedDescription() const;
    void draw() const;
};
} // namespace sfm::ui
