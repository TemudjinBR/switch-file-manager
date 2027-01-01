// Switch File Manager — decodificação de imagens da loja (ver store/images.h).
#include "store/images.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h" // third_party/stb (public domain, já em INCLUDES)

#include <algorithm>
#include <cmath>

namespace sfm::store::images {

bool decodeFileToRgba(const std::string& path, int w, int h, uint32_t bgRgba, Fit fit,
                      std::vector<uint8_t>& out, std::string& err, int radius) {
    if (w <= 0 || h <= 0) { err = "imagem: box inválida"; return false; }
    int sw = 0, sh = 0, ch = 0;
    // Medidas absurdas num arquivo baixado: recusa antes de reservar memória.
    if (!stbi_info(path.c_str(), &sw, &sh, &ch) || sw <= 0 || sh <= 0 || sw > 4096 || sh > 4096) {
        err = "imagem: não dá para decodificar " + path;
        return false;
    }
    unsigned char* data = stbi_load(path.c_str(), &sw, &sh, &ch, 4); // força RGBA
    if (!data || sw <= 0 || sh <= 0) {
        if (data) stbi_image_free(data);
        err = "imagem: não dá para decodificar " + path;
        return false;
    }
    // Contain: escala = min(w/sw, h/sh); Crop: escala = max (preenche a box
    // cortando bordas). Cada ponto é a média da área correspondente na imagem:
    // capas de 600 px reduzidas a 158 px pelo ponto mais próximo ficam serrilhadas.
    const double scale = fit == Fit::Crop ? std::max(double(w) / sw, double(h) / sh)
                                          : std::min(double(w) / sw, double(h) / sh);
    const int dw = std::max(1, int(sw * scale + 0.5));
    const int dh = std::max(1, int(sh * scale + 0.5));
    out.assign(size_t(w) * h * 4, 0);
    const uint8_t br = uint8_t(bgRgba >> 16), bgc = uint8_t(bgRgba >> 8), bb = uint8_t(bgRgba);
    for (size_t i = 0; i < out.size(); i += 4) {
        out[i] = br; out[i + 1] = bgc; out[i + 2] = bb; out[i + 3] = radius > 0 ? 0 : 255;
    }
    const int ox = (w - dw) / 2, oy = (h - dh) / 2;
    for (int y = std::max(0, oy); y < std::min(h, oy + dh); ++y) {
        const int y0 = int(int64_t(y - oy) * sh / dh), y1 = std::max(y0 + 1, int(int64_t(y - oy + 1) * sh / dh));
        for (int x = std::max(0, ox); x < std::min(w, ox + dw); ++x) {
            const int x0 = int(int64_t(x - ox) * sw / dw), x1 = std::max(x0 + 1, int(int64_t(x - ox + 1) * sw / dw));
            uint32_t sum[3] = {0, 0, 0}, count = 0;
            for (int yy = y0; yy < y1 && yy < sh; ++yy)
                for (int xx = x0; xx < x1 && xx < sw; ++xx, ++count) {
                    const unsigned char* src = data + (size_t(yy) * size_t(sw) + size_t(xx)) * 4;
                    for (int c = 0; c < 3; ++c) sum[c] += src[c];
                }
            uint8_t* dst = &out[(size_t(y) * size_t(w) + size_t(x)) * 4];
            for (int c = 0; c < 3 && count; ++c) dst[c] = uint8_t((sum[c] + count / 2) / count);
            dst[3] = 255;
            if (radius > 0) { // distância até o centro do canto, medida na parte visível da imagem
                const int left = std::max(0, ox), up = std::max(0, oy);
                const int right = std::min(w, ox + dw) - 1, down = std::min(h, oy + dh) - 1;
                const double cx = radius - 0.5 - std::min(x - left, right - x), cy = radius - 0.5 - std::min(y - up, down - y);
                if (cx > 0 && cy > 0)
                    dst[3] = uint8_t(255 * std::clamp(radius + 0.5 - std::sqrt(cx * cx + cy * cy), 0.0, 1.0));
            }
        }
    }
    stbi_image_free(data);
    return true;
}

} // namespace sfm::store::images