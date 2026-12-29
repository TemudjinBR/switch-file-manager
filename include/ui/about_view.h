#pragma once
#include <string>
namespace sfm::ui {
struct AboutInfo {
  std::string version, build, updateChannel;
};
void drawAbout(const AboutInfo &info);
// "Me pague um cafezinho!": a mesma doação da tela Sobre (QR Pix e textos).
void drawDonation();
} // namespace sfm::ui
