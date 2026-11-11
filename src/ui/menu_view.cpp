#include "ui/menu_view.h"
#include "ui/navigation.h"
#include "ui/renderer.h"
#include <algorithm>
namespace sfm::ui {
void drawFooter() {
    fillRound(20, 602, 294, 38, 9, C_ACC);
    fillRound(22, 604, 290, 34, 8, C_ACCD);
    drawText(fM, "?", 35, 607, C_TXT);
    drawText(fM, "Ajuda e atalhos", 64, 607, C_TXT);
    for (unsigned i = 0; i < navigation::footer.size(); ++i) {
        int bx = 22 + int(i) * 178;
        fillRound(bx, 646, 168, 58, 12, C_PANEL);
        fillRound(bx + 8, 655, 44, 39, 9, C_PAN2);
        const bool shoulder = std::string(navigation::footer[i].key) == "L/R";
        drawText(shoulder ? fS : fM, navigation::footer[i].key, bx + 30, shoulder ? 663 : 660, C_ACC, 40, 2);
        drawText(fM, navigation::footer[i].label, bx + 58, 660, C_TXT, 102);
    }
}
} // namespace sfm::ui
