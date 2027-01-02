#pragma once
#include <cstdint>
#include <string>
#include <vector>
namespace sfm::ui {
struct PanelRect {
    int x = 0, y = 0, w = 0, h = 0;
    bool contains(int px, int py) const { return px >= x && px < x + w && py >= y && py < y + h; }
};
enum class PanelAction { None, Cancel, Pause, Previous, Next };
struct PanelControls {
    PanelRect cancel, pause, previous, next;
    PanelAction hit(int x, int y) const;
};
struct PanelLayout {
    PanelRect card;
    int titleY = 0, bodyY = 0, indicatorY = 0, footerY = 0;
    PanelControls controls;
};
class OperationPanel {
    static constexpr size_t pageRows = 6;
    int width_ = 680;
    size_t primaryRows_ = 0;
    std::vector<std::string> titleLines_;
    bool secondary(size_t row) const { return page * pageRows + row >= primaryRows_; }

  public:
    std::string title;
    std::vector<std::vector<std::string>> pages;
    size_t page = 0;
    bool cancellable = false, download = false, paused = false, quick = false, active = true;
    uint64_t done = 0, total = 0;
    int percentOverride = -1;
    // Velocidades recentes (quaisquer unidades, normalizadas pelo maior valor)
    // desenhadas como sparkline acima da barra de progresso — estilo
    // SpeedSparklineView do TorrentShopNX. Vazio = nada desenhado.
    std::vector<double> sparkline;
    // Fundo das telas do app (cabeçalho, logo e espaço do cartão), definido pelo
    // main.cpp. Sem ele, só o degradê do tema.
    static void (*backdrop)(bool header);
    OperationPanel(std::string title, const std::string &primary, const std::string &secondary = "");
    void turn(int delta);
    PanelLayout layout() const;
    void draw(uint64_t frame = 0) const;
};
} // namespace sfm::ui
