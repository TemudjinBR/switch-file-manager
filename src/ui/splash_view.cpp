#include "ui/splash_view.h"
#include "ui/official_icon.h"
#include "ui/renderer.h"
#include <algorithm>
namespace sfm::ui {
void drawSplash(const std::string &phase, uint64_t completed, uint64_t total, uint64_t frame, uint64_t elapsed) {
    markWaiting();
    fillGradientV(0, 0, W, H, C_BG, mix(C_BG, Col{0, 0, 0, 255}, 70));
    // O mesmo RGB derivado do JPEG NACP, em 256x256 nativos: sem ampliar/reinventar a marca.
    blitRgb24((W - brand::kIconSize) / 2, 116, brand::kIconSize, brand::kIconSize, brand::kRgb);
    drawText(fL, "Switch File Manager", W / 2, 410, C_TXT, 0, 2);
    drawWrapped(fM, phase, (W - 940) / 2, 468, 940, 32, C_READ, 2);
    static const char* tips[]={"Y marca um item individualmente.","X abre ações rápidas.","X > Selecionar tudo marca os itens visíveis.","X > Ordenar e buscar organiza os itens.","X > Atualizar lista e tamanhos confere alterações externas.","B retorna ao nível anterior."};
    const auto tip=tips[(elapsed/4)%6];
    drawText(fM,"Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60),W/2,516,C_TXT,940,2);
    if(total)drawText(fM,std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens",W/2,552,C_READ,940,2);
    drawWrapped(fM, tip, (W - 1060) / 2, 652, 1060, 32, C_TXT, 2);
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
