// Switch File Manager — decodificação de imagens da loja (capas de jogos).
// stb_image (third_party/stb, domínio público) já está no INCLUDES do
// Makefile; aqui só o "contain fit" com fundo letterbox.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace sfm::store::images {

// Decodifica JPEG/PNG de `path` e reduz para w×h mantendo a proporção
// ("contain": centraliza e preenche as sobras com bgRgba 0xRRGGBB).
// Em sucesso, `out` tem w*h*4 bytes RGBA8888. Retorna false + err na falha.
bool decodeFileToRgba(const std::string& path, int w, int h, uint32_t bgRgba,
                      std::vector<uint8_t>& out, std::string& err);

} // namespace sfm::store::images