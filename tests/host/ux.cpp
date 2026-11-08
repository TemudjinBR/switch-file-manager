#include "ui/dialog.h"
#include "ui/directional_input.h"
#include "ui/help.h"
#include "ui/renderer.h"
#include "updates/update_service.h"
#include <cassert>
#include <fstream>
#include <iostream>
int main(int argc, char **argv) {
    assert(argc > 1);
    std::string mode = argv[1];
    using namespace sfm::ui;
    if (mode == "directions") {
        DirectionRepeat repeat;
        assert(!repeat.poll(9000, 9000, 9000, 9000, 0, 0, 0).y);
        assert(repeat.poll(0, 0, 0, 20000, 0, 0, 1).y == -1);
        assert(!repeat.poll(0, 0, 0, 20000, 0, 0, 299).y);
        assert(repeat.poll(0, 0, 0, 20000, 0, 0, 301).y == -1);
        assert(!repeat.poll(0, 0, 0, 20000, 0, 0, 350).y);
        assert(repeat.poll(0, 0, 0, 20000, 0, 0, 376).y == -1);
        repeat.poll(0, 0, 0, 0, 0, 0, 377);
        auto both = repeat.poll(0, 30000, 0, 30000, 0, 0, 378);
        assert(both.y == -1 && !both.x);
        auto dpad = repeat.poll(0, 30000, 0, 30000, 0, 1, 379);
        assert(dpad.y == 1 && !dpad.x);
        repeat.poll(0, 0, 0, 0, 0, 0, 380);
        auto horizontal = repeat.poll(0, 0, -30000, 0, 0, 0, 381);
        assert(horizontal.x == -1 && !horizontal.y);
        return 0;
    }
    assert(initializePreview("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"));
    if (mode == "layout") {
        std::vector<std::string> labels = {"Verificar atualizações",
                                           "Canal de atualização",
                                           "Histórico e novidades",
                                           "Verificação automática: ativada",
                                           "Gerenciar download e instalação",
                                           "Informações técnicas"},
                                 descriptions;
        for (const auto &label : labels)
            descriptions.push_back(help::description("Atualizações", label));
        Dialog dialog(
            "Atualizações", std::string(9000, 't'), labels, 0,
            [](const std::string &t) { return textWidth(fM, t); }, descriptions, true);
        for (int i = 0; i < 6; ++i) {
            assert(dialog.page == 0);
            assert(dialog.choose() == i);
            assert(dialog.focusedDescription() == descriptions[i]);
            assert(dialog.focusedDescription().find("Mostra as opções desta função") == std::string::npos);
            dialog.move(1);
        }
        dialog.page = 0;
        dialog.selected = 2;
        dialog.text(std::string(15000, 'z'));
        assert(dialog.choose() == 2);
        dialog.draw();
    } else if (mode == "catalog") {
        std::string line;
        while (std::getline(std::cin, line)) {
            auto at = line.find('\t');
            if (at == std::string::npos)
                continue;
            std::string title = line.substr(0, at), label = line.substr(at + 1),
                        text = help::description(title, label);
            assert(!text.empty());
            auto rows =
                wrapMeasured(text, Dialog::width - 80, [](const std::string &s) { return textWidth(fS, s); });
            assert(rows.size() <= 4);
            std::cout << text << '\n';
        }
    } else if (mode == "guide") {
        auto chapters = help::chapters();
        assert(chapters.size() == 9);
        for (const auto &chapter : chapters) {
            assert(!chapter.first.empty() && chapter.second.size() > 150);
            Dialog dialog(chapter.first, chapter.second, {"OK"}, 0,
                          [](const std::string &t) { return textWidth(fM, t); });
            std::string text;
            for (const auto &page : dialog.pages)
                for (const auto &row : page)
                    if (row.option < 0)
                        text += row.text;
            assert(!text.empty());
        }
        std::cout << chapters[5].second;
    } else
        return 2;
    shutdown();
    return 0;
}
