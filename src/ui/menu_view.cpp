#include "ui/menu_view.h"
#include "ui/navigation.h"
#include "ui/renderer.h"
#include <algorithm>
namespace sfm::ui {
void drawFooter() {
    fillRound(22, 604, 290, 34, 8, C_PAN2);
    drawText(fS, "Toque: Ajuda e atalhos", 167, 609, C_TXT, 0, 2);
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
