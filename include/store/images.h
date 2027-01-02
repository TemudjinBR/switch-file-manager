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
// Medidas da vitrine: 9 capas por página (3×3). A capa vertical ocupa a altura
// da célula e os dados do jogo ficam ao lado, usando a largura da tela.
struct Shelf {
    static constexpr int columns = 3, rows = 3, gap = 12, left = 36, top = 104;
    static constexpr int width = 394, height = 170, artWidth = 104, artHeight = 158;
    static constexpr int detailWidth = 256, detailHeight = 398;
    static constexpr int previewColumns = 5, previewWidth = 140, previewHeight = 228; // prévia da seção
    static constexpr int shotWidth = 240, shotHeight = 135;
    static constexpr Fit fit = Fit::Contain;
};

// Decodifica JPEG/PNG de `path` e reduz para w×h no modo escolhido.
// radius > 0: cantos da imagem arredondados e sobras transparentes, para a capa
// assentar em qualquer fundo ou tema (bgRgba é ignorado). Retorna false + err na falha.
bool decodeFileToRgba(const std::string& path, int w, int h, uint32_t bgRgba, Fit fit,
                      std::vector<uint8_t>& out, std::string& err, int radius = 0);

} // namespace sfm::store::images