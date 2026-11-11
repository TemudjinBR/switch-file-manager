#include "ui/splash_view.h"
#include "ui/official_icon.h"
#include "ui/renderer.h"
#include <algorithm>
namespace sfm::ui {
void drawSplash(const std::string &phase, uint64_t completed, uint64_t total, uint64_t frame) {
    fillRect(0, 0, W, H, C_BG);
    // O mesmo RGB derivado do JPEG NACP, em 256x256 nativos: sem ampliar/reinventar a marca.
    blitRgb24((W - brand::kIconSize) / 2, 116, brand::kIconSize, brand::kIconSize, brand::kRgb);
    drawText(fL, "Switch File Manager", W / 2, 410, C_TXT, 0, 2);
    drawText(fM, phase, W / 2, 468, C_READ, 940, 2);
    fillRound(260, 614, 760, 8, 4, C_PAN2);
    if (total) {
        double ratio = double(std::min(completed, total)) / double(total);
        if (ratio > 0)
            fillRound(260, 614, std::max(8, int(760 * ratio)), 8, 4, C_ACC);
    } else {
        int offset = int(frame % 120);
        if (offset > 60)
            offset = 120 - offset;
        fillRound(260 + offset * 10, 614, 160, 8, 4, C_ACC);
    }
}
} // namespace sfm::ui
