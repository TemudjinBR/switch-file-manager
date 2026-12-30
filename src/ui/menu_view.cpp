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
        const std::string& key = navigation::footer[i].key;
        if (key == "−" || key == "+") {
            // Desenhado, não escrito: a fonte do Switch não tem o sinal de menos
            // (o círculo ficava vazio) e assim os dois ficam do mesmo tamanho.
            fillRound(bx + 32 - 9, 675 - 2, 18, 4, 2, C_ACC);
            if (key == "+") fillRound(bx + 32 - 2, 675 - 9, 4, 18, 2, C_ACC);
        } else {
            drawText(fM, key, bx + 32, 675 - fM.asc * 6 / 10, C_ACC, 36, 2);
        }
        drawText(fM, navigation::footer[i].label, bx + 62, 660, C_TXT, 128);
    }
}
} // namespace sfm::ui
