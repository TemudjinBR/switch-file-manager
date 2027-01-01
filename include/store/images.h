// Switch File Manager — decodificação de imagens da loja (capas de jogos).
// stb_image (third_party/stb, domínio público) já está no INCLUDES do
// Makefile; aqui só o "contain fit" com fundo letterbox.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace sfm::store::images {

// Modos de ajuste na box w×h (saída sempre RGBA8888 com w*h*4 bytes):
// Contain = mantém a proporção, centraliza, sobras com bgRgba 0xRRGGBB;
// Crop = preenche a box (escala maior, centro centralizado, bordas cortadas).
enum class Fit { Contain, Crop };
struct Shelf {
    static constexpr int columns = 6, gap = 16, left = 36, top = 114;
    static constexpr int width = 188, artHeight = 282, height = artHeight + 62;
    static constexpr int detailWidth = 256, detailHeight = 398;
    static constexpr Fit fit = Fit::Contain;
};

// Decodifica JPEG/PNG de `path` e reduz para w×h no modo escolhido.
// Retorna false + err na falha.
bool decodeFileToRgba(const std::string& path, int w, int h, uint32_t bgRgba, Fit fit,
                      std::vector<uint8_t>& out, std::string& err);

} // namespace sfm::store::images