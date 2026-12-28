// Switch File Manager — toca o som de fim de instalação (audout do Switch).
#pragma once
namespace sfm::sound {
// Toca e espera terminar (no máximo alguns segundos). Silencioso se falhar.
void playInstallResult(bool success);
}
