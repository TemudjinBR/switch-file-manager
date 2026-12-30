#include "ui/dialog.h"
#include "ui/renderer.h"
#include <cassert>
#include <fstream>
#include <iostream>
#include <map>
using namespace sfm::ui;
static uint32_t integer(std::istream &in) {
    unsigned char p[4]{};
    in.read(reinterpret_cast<char *>(p), 4);
    assert(in.good());
    return uint32_t(p[0]) | uint32_t(p[1]) << 8 | uint32_t(p[2]) << 16 | uint32_t(p[3]) << 24;
}
static std::string field(std::istream &in) {
    auto size = integer(in);
    assert(size < (1u << 20));
    std::string value(size, ' ');
    in.read(value.data(), size);
    assert(in.good());
    return value;
}
static std::string plain(std::string value) {
    std::string result;
    for (char c : value)
        if (c != '\n' && c != '\r')
            result += c;
    return result;
}
int main(int argc, char **argv) {
    assert(argc == 3 && initializePreview(argv[1]));
    std::ifstream input(argv[2], std::ios::binary);
    assert(input.good());
    uint32_t cases = integer(input);
    uint64_t pages = 0;
    for (uint32_t test = 0; test < cases; ++test) {
        std::string title = field(input), body = field(input);
        std::vector<std::string> options;
        auto count = integer(input);
        for (uint32_t i = 0; i < count; ++i)
            options.push_back(field(input));
        Dialog dialog(title, body, options, 0, [](const std::string &s) { return textWidth(fM, s); });
        assert(!dialog.pages.empty());
        std::string recoveredBody;
        std::map<int, std::string> recoveredOptions;
        for (size_t page = 0; page < dialog.pages.size(); ++page) {
            dialog.page = page;
            for (size_t row = 0; row < dialog.pages[page].size(); ++row) {
                const auto &value = dialog.pages[page][row];
                assert(textWidth(fM, value.text) <= dialog.width - 80);
                // Toda linha dentro da área de conteúdo, acima do rodapé (0.17: altura sob medida).
                assert(dialog.rowY(row) >= dialog.contentY);
                assert(dialog.rowY(row) + Dialog::lineHeight <= dialog.contentY + dialog.contentHeight);
                assert(dialog.contentY + dialog.contentHeight <= dialog.backButton.y);
                if (value.option < 0)
                    recoveredBody += value.text;
                else {
                    recoveredOptions[value.option] += value.text;
                    assert(dialog.touch(dialog.x + 50, dialog.rowY(row) + 8) == value.option);
                }
            }
            assert(dialog.x >= 36 && dialog.x + dialog.width <= W - 36 && dialog.y >= 20 && dialog.y + dialog.height <= H - 20);
            if (page == 0 || page + 1 == dialog.pages.size()) {
                fillRect(0, 0, W, H, C_BG);
                dialog.draw();
            }
            assert(dialog.touch(dialog.backButton.x + 5, dialog.backButton.y + 5) == -1); // B em todas as páginas
        }
        assert(recoveredBody ==
               (dialog.titleWrapped() ? plain(title) : std::string()) + plain(body));
        for (size_t i = 0; i < options.size(); ++i)
            assert(recoveredOptions[int(i)] == plain(options[i]));
        assert(dialog.touch(0, 0) == -1);
        dialog.page = 0;
        bool visible = false;
        for (const auto &row : dialog.pages[0])
            visible |= row.option == dialog.selected;
        if (!visible) {
            assert(dialog.choose() == -2);
            assert(dialog.page > 0);
        }
        pages += dialog.pages.size();
    }
    std::cout << "casos=" << cases << " paginas=" << pages << " textos integrais e largura real conferidos\n";
    shutdown();
}
