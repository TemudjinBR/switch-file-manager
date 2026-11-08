#include "ui/dialog.h"
#include "ui/directional_input.h"
#include "ui/guide.h"
#include "ui/help.h"
#include "ui/operation_panel.h"
#include "ui/renderer.h"
#include "updates/update_service.h"
#include <algorithm>
#include <cassert>
#include <cctype>
#include <cmath>
#include <fstream>
#include <iostream>
static double luminance(sfm::ui::Col c) {
    auto linear = [](int n) {
        const double s = n / 255.0;
        return s <= .04045 ? s / 12.92 : pow((s + .055) / 1.055, 2.4);
    };
    return .2126 * linear(c.r) + .7152 * linear(c.g) + .0722 * linear(c.b);
}
static double contrast(sfm::ui::Col a, sfm::ui::Col b) {
    double x = luminance(a), y = luminance(b);
    return (std::max(x, y) + .05) / (std::min(x, y) + .05);
}
static std::string compact(std::string s) {
    s.erase(std::remove_if(s.begin(), s.end(), [](unsigned char c) { return std::isspace(c); }), s.end());
    return s;
}
static void geometry() {
    for (const auto &row : sfm::ui::previewText()) {
        assert(row.original == row.rendered);
        assert(row.x >= 80 && row.x + row.width <= 1200);
        assert(row.y >= 20 && row.y + row.px <= 674);
    }
}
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
    if (mode == "contrast") {
        assert(fM.px >= 26 && fM.px > fS.px);
        assert(contrast(C_TXT, C_ACCD) >= 4.5);
        assert(contrast(C_TXT, C_PANEL) >= 7);
        assert(contrast(C_READ, C_PANEL) >= 7 && contrast(C_READ, C_PAN2) >= 7);
        std::vector<std::string> descriptions = {help::description("Arquivos", "Excluir")};
        Dialog dialog(
            "Arquivos", "Confirme com cuidado.", {"Excluir"}, 0,
            [](const std::string &s) { return textWidth(fM, s); }, descriptions, true);
        clearPreviewText();
        dialog.draw();
        geometry();
        bool description = false, heading = false;
        for (const auto &row : previewText()) {
            if (row.y >= 410 && row.y < 544) {
                assert(row.px == fM.px);
                description = true;
            }
            heading |= row.original == "O QUE ESTA OPÇÃO FAZ";
        }
        assert(description && heading);
    } else if (mode == "guide-cards") {
        Guide guide;
        clearPreviewText();
        guide.draw();
        geometry();
        assert(guide.chapter < 0 && guide.selected == 0);
        guide.move(1, 1);
        assert(guide.selected == 4);
        guide.touch(840, 450);
        assert(guide.chapter == 8);
        assert(!guide.back() && guide.selected == 8);
        assert(guide.back());
        for (int i = 0; i < 9; ++i) {
            guide.selected = i;
            guide.open();
            std::string actual;
            for (size_t p = 0; p < guide.pages.size(); ++p) {
                guide.page = p;
                clearPreviewText();
                guide.draw();
                geometry();
                for (const auto &part : guide.pages[p])
                    for (const auto &line : part.lines)
                        actual += line;
            }
            assert(compact(actual) == compact(help::chapters()[i].second));
            assert(!guide.back());
        }
    } else if (mode == "operation-pages") {
        for (const auto &stage :
             {"Migração", "Abrindo pasta", "Google Drive", "Servidor FTP", "Atualização", "Cópia", "Erro"}) {
            const std::string body = std::string(stage) + "\n" + std::string(2500, 'x') +
                                     "\nÚltima linha — não cortar ação nem caminho.";
            OperationPanel panel(stage, body);
            std::string actual;
            assert(panel.pages.size() > 1);
            for (size_t p = 0; p < panel.pages.size(); ++p) {
                panel.page = p;
                clearPreviewText();
                panel.draw();
                geometry();
                for (const auto &line : panel.pages[p])
                    actual += line;
                for (const auto &row : previewText()) {
                    assert(row.original.find('%') == std::string::npos);
                    assert(row.original.find("Cancelar") == std::string::npos);
                }
            }
            assert(compact(actual) == compact(body));
            panel.cancellable = true;
            panel.quick = true;
            panel.download = true;
            panel.total = 100;
            panel.done = 30;
            clearPreviewText();
            panel.draw();
            geometry();
            bool percent = false;
            for (const auto &row : previewText())
                percent |= row.original == "30%";
            assert(percent);
        }
        OperationPanel longTitle(std::string(600, 't'), "corpo");
        assert(longTitle.title == "Operação em andamento" && longTitle.pages.size() > 1);
    } else if (mode == "layout") {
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
                wrapMeasured(text, Dialog::width - 80, [](const std::string &s) { return textWidth(fM, s); });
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
