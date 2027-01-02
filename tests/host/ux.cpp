#include "ui/theme.h"
#include "ui/dialog.h"
#include "ui/directional_input.h"
#include "ui/guide.h"
#include "ui/help.h"
#include "ui/operation_panel.h"
#include "ui/renderer.h"
#include "ui/splash_view.h"
#include "ui/official_icon.h"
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
        // Toque normal a 60 quadros/s: um passo só, mesmo segurando 250 ms.
        uint64_t t = 1;
        int steps = 0;
        for (int f = 0; f < 15; ++f, t += 16) steps += repeat.poll(0, 0, 0, 0, 0, 1, t).y != 0;
        assert(steps == 1);
        for (int f = 0; f < 10; ++f, t += 16) repeat.poll(0, 0, 0, 0, 0, 0, t);
        // Segurando: repete depois de 300 ms, a cada ~75 ms.
        steps = 0;
        for (int f = 0; f < 60; ++f, t += 16) steps += repeat.poll(0, 0, 0, 20000, 0, 0, t).y == -1;
        assert(steps >= 8 && steps <= 10);
        for (int f = 0; f < 10; ++f, t += 16) repeat.poll(0, 0, 0, 0, 0, 0, t);
        // Relógio adiantado (emulador): 200 ms por quadro não dispara o cursor.
        steps = 0;
        for (int f = 0; f < 10; ++f, t += 200) steps += repeat.poll(0, 0, 0, 0, 1, 0, t).x != 0;
        assert(steps == 1);
        for (int f = 0; f < 10; ++f, t += 16) repeat.poll(0, 0, 0, 0, 0, 0, t);
        // Laço sem vsync (1 ms por quadro): também um passo por toque de 100 ms.
        steps = 0;
        for (int f = 0; f < 100; ++f, t += 1) steps += repeat.poll(0, 0, 0, 0, 0, -1, t).y != 0;
        assert(steps == 1);
        for (int f = 0; f < 10; ++f, t += 16) repeat.poll(0, 0, 0, 0, 0, 0, t);
        // Dois toques seguidos (soltura de um quadro): dois passos.
        steps = 0;
        for (int f = 0; f < 6; ++f, t += 16) steps += repeat.poll(0, 0, 0, 0, 0, 1, t).y != 0;
        repeat.poll(0, 0, 0, 0, 0, 0, t); t += 16;
        for (int f = 0; f < 6; ++f, t += 16) steps += repeat.poll(0, 0, 0, 0, 0, 1, t).y != 0;
        assert(steps == 2);
        for (int f = 0; f < 10; ++f, t += 16) repeat.poll(0, 0, 0, 0, 0, 0, t);
        auto both = repeat.poll(0, 30000, 0, 30000, 0, 0, t++);
        assert(both.y == -1 && !both.x);
        auto dpad = repeat.poll(0, 30000, 0, 30000, 0, 1, t++);
        assert(dpad.y == 1 && !dpad.x);
        for (int f = 0; f < 10; ++f, t += 16) repeat.poll(0, 0, 0, 0, 0, 0, t);
        auto horizontal = repeat.poll(0, 0, -30000, 0, 0, 0, t++);
        assert(horizontal.x == -1 && !horizontal.y);
        return 0;
    }
    assert(initializePreview("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"));
    if(mode=="splash") {
        drawSplash("Verificando dados do aplicativo",0,0,0);
        for(int y=0;y<256;++y)for(int x=0;x<256;++x) {
            const auto value=previewPixels()[(y+116)*W+x+512];const auto offset=(y*256+x)*3;
            assert((value&255)==brand::kRgb[offset] && ((value>>8)&255)==brand::kRgb[offset+1] && ((value>>16)&255)==brand::kRgb[offset+2]);
        }
        std::vector<uint32_t> before(previewPixels(),previewPixels()+W*H);
        clearPreviewText();drawSplash("Verificando dados do aplicativo",0,0,30);
        for(const auto &row:previewText()) {
            assert(row.original==row.rendered && row.original.find("Página")==std::string::npos && row.original.find('%')==std::string::npos);
            assert(row.original.find("Cancelar")==std::string::npos && row.original.find("confirmar")==std::string::npos);
        }
        int changed=0;for(int i=0;i<W*H;++i)if(before[i]!=previewPixels()[i]){++changed;assert(i/W>=614 && i/W<622);}
        assert(changed>0);
        drawSplash("Verificando dados do aplicativo",1,2,0);
        const auto pixel=previewPixels()[617*W+600];assert((pixel&255)==C_ACC.r);
        const auto track=previewPixels()[617*W+900];assert((track&255)==C_PAN2.r);
    } else if (mode == "compact-loading") {
        OperationPanel panel("Google Drive", "Preparando seus arquivos para exibição",
                             "Carregando informações do Google Drive...");
        assert(panel.pages.size() == 1);
        const auto before = panel.layout();
        assert(before.card.w == 880 && before.card.h == 520); // estável entre estados
        assert(before.card.x * 2 + before.card.w == W);
        assert(std::abs(before.card.y * 2 + before.card.h - H) <= 1);
        clearPreviewText();
        panel.draw();
        geometry();
        for (const auto &row : previewText()) {
            assert(row.original != "Aguarde" && row.original.find("Página") == std::string::npos);
            assert(row.original.find("total ainda desconhecido") == std::string::npos);
            assert(row.original.find("Cancelar") == std::string::npos);
        }
        panel.cancellable = true;
        const auto box = panel.layout();
        assert(box.card.w == before.card.w && box.card.h == before.card.h &&
               box.card.x == before.card.x && box.card.y == before.card.y);
        clearPreviewText();
        panel.draw();
        geometry();
        bool cancel = false, primary = false, secondary = false;
        for (const auto &row : previewText()) {
            assert(row.x >= box.card.x + 20 && row.x + row.width <= box.card.x + box.card.w - 20);
            assert(row.y >= box.card.y + 20 && row.y + row.px <= box.card.y + box.card.h - 12);
            cancel |= row.original == "B — Cancelar";
            primary |= row.original == "Preparando seus arquivos para exibição";
            secondary |= row.original == "Carregando informações do Google Drive...";
        }
        assert(cancel && primary && secondary);
        const auto target = box.controls.cancel;
        assert(box.controls.hit(target.x + target.w / 2, target.y + target.h / 2) == PanelAction::Cancel);
        assert(before.controls.hit(target.x, target.y) == PanelAction::None);
    } else if (mode == "activity") {
        OperationPanel panel("Lista", "Atualizando os itens", "Conferindo informações...");
        panel.draw(0);
        std::vector<uint32_t> first(previewPixels(), previewPixels() + W * H);
        panel.draw(1);
        int changed = 0;
        const auto box = panel.layout();
        for (int i = 0; i < W * H; ++i)
            if (first[i] != previewPixels()[i]) {
                ++changed;
                const int x = i % W, y = i / W;
                // Só o selo girando e a barra mudam entre quadros: texto e botões ficam parados.
                const bool badge = x >= box.card.x + 32 && x <= box.card.x + 92 && std::abs(y - box.titleY - 18) <= 30;
                const bool bar = x >= box.card.x + 32 && x < box.card.x + box.card.w - 32 && y >= box.indicatorY &&
                                 y < box.indicatorY + 16;
                assert(badge || bar);
            }
        assert(changed > 0);
    } else if (mode == "controls-geometry") {
        for (bool cancel : {false, true})
            for (bool download : {false, true})
                for (bool known : {false, true}) {
                    OperationPanel panel("Transferência",
                                         "Ação com acentuação\nlinha\nlinha\nlinha\nlinha\nlinha\nlinha",
                                         "Dados preservados.");
                    panel.cancellable = cancel;
                    panel.download = download;
                    panel.quick = true;
                    panel.total = known ? 100 : 0;
                    panel.done = 30;
                    for (size_t page = 0; page < panel.pages.size(); ++page) {
                        panel.page = page;
                        const auto box = panel.layout();
                        clearPreviewText();
                        panel.draw(1);
                        geometry();
                        assert(box.card.h <= 560);
                        std::vector<PanelRect> areas = {box.controls.cancel, box.controls.pause,
                                                        box.controls.previous, box.controls.next};
                        for (size_t i = 0; i < areas.size(); ++i)
                            if (areas[i].w) {
                                auto a = areas[i];
                                assert(a.x >= box.card.x && a.x + a.w <= box.card.x + box.card.w &&
                                       a.y + a.h <= box.card.y + box.card.h);
                                for (size_t j = i + 1; j < areas.size(); ++j)
                                    if (areas[j].w)
                                        assert(a.x + a.w <= areas[j].x || areas[j].x + areas[j].w <= a.x);
                            }
                        for (const auto &row : previewText()) {
                            assert(row.original.find("Página 1/1") == std::string::npos);
                            assert(row.y + row.px <= box.card.y + box.card.h - 10);
                        }
                    }
                }
    } else if (mode == "contrast") {
        assert(fM.px >= 26 && fM.px > fS.px);
        assert(contrast(C_TXT, C_ACCD) >= 4.5);
        assert(contrast(C_TXT, C_PANEL) >= 7);
        assert(contrast(C_READ, C_PANEL) >= 7 && contrast(C_READ, C_PAN2) >= 7);
        // Temas (0.15.0): todos com o mesmo contraste mínimo do padrão.
        for (std::size_t i = 0; i < kThemeCount; ++i) {
            applyTheme(i);
            assert(contrast(C_TXT, C_ACCD) >= 4.5);
            assert(contrast(C_TXT, C_PANEL) >= 7 && contrast(C_TXT, C_BG) >= 7);
            assert(contrast(C_TXT, C_SEL) >= 4.5);
            assert(contrast(C_READ, C_PANEL) >= 7 && contrast(C_READ, C_PAN2) >= 7);
            assert(contrast(C_DIM, C_PANEL) >= 3 && contrast(C_ACC, C_PANEL) >= 3);
            assert(contrast(C_GRN, C_PANEL) >= 3 && contrast(C_RED, C_PANEL) >= 3);
        }
        applyTheme(0);
        assert(themeIndex("Claro") == 1 && themeIndex("desconhecido") == 0);
        std::vector<std::string> descriptions = {help::description("Arquivos", "Excluir")};
        Dialog dialog(
            "Arquivos", "Confirme com cuidado.", {"Excluir"}, 0,
            [](const std::string &s) { return textWidth(fM, s); }, descriptions, true);
        clearPreviewText();
        dialog.draw();
        geometry();
        // 0.17: caixa "Sobre esta opção" abaixo das opções, texto em fS, dentro da janela.
        bool description = false;
        int headingY = -1;
        for (const auto &row : previewText())
            if (row.original == "SOBRE ESTA OPÇÃO") headingY = row.y;
        assert(headingY > dialog.contentY);
        for (const auto &row : previewText())
            if (row.y > headingY && row.y < dialog.backButton.y && row.px == fS.px && !row.original.empty() &&
                help::description("Arquivos", "Excluir").find(row.original.substr(0, 12)) != std::string::npos)
                description = true;
        assert(description);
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
                wrapMeasured(text, Dialog::maxWidth - 80, [](const std::string &s) { return textWidth(fS, s); });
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
