#include "ui/menu_view.h"
#include "ui/navigation.h"
#include "ui/renderer.h"
#include <algorithm>
namespace sfm::ui {
// Rodapé: as seis teclas principais como botões de toque.
void drawFooter() {
    for (unsigned i = 0; i < navigation::footer.size(); ++i) {
        const int bx = 22 + int(i) * 206;
        fillRound(bx, 646, 196, 58, 16, C_PANEL);
        fillCircle(bx + 32, 675, 20, C_PAN2);
        drawText(fM, navigation::footer[i].key, bx + 32, 675 - fM.asc * 6 / 10, C_ACC, 36, 2);
        drawText(fM, navigation::footer[i].label, bx + 62, 660, C_TXT, 128);
    }
}
} // namespace sfm::ui
