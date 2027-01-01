// Switch File Manager — decodificação de imagens da loja (ver store/images.h).
#include "store/images.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h" // third_party/stb (public domain, já em INCLUDES)

#include <algorithm>

namespace sfm::store::images {

bool decodeFileToRgba(const std::string& path, int w, int h, uint32_t bgRgba,
                      std::vector<uint8_t>& out, std::string& err) {
    if (w <= 0 || h <= 0) { err = "imagem: box inválida"; return false; }
    int sw = 0, sh = 0, ch = 0;
    unsigned char* data = stbi_load(path.c_str(), &sw, &sh, &ch, 4); // força RGBA
    if (!data || sw <= 0 || sh <= 0) {
        if (data) stbi_image_free(data);
        err = "imagem: não dá para decodificar " + path;
        return false;
    }
    // "Contain fit": escala = min(w/sw, h/sh); vizinho mais próximo (rápido
    // o bastante para capas de catálogo e sem dependência extra).
    const double scale = std::min(double(w) / sw, double(h) / sh);
    const int dw = std::max(1, int(sw * scale + 0.5));
    const int dh = std::max(1, int(sh * scale + 0.5));
    out.assign(size_t(w) * h * 4, 0);
    const uint8_t br = uint8_t(bgRgba >> 16), bgc = uint8_t(bgRgba >> 8), bb = uint8_t(bgRgba);
    for (size_t i = 0; i < out.size(); i += 4) {
        out[i] = br; out[i + 1] = bgc; out[i + 2] = bb; out[i + 3] = 255;
    }
    const int ox = (w - dw) / 2, oy = (h - dh) / 2;
    for (int y = 0; y < dh; ++y) {
        const int sy = int(y * sh / dh);
        for (int x = 0; x < dw; ++x) {
            const int sx = int(x * sw / dw);
            const unsigned char* src = data + (size_t(sy) * sw + sx) * 4;
            uint8_t* dst = &out[(size_t(oy + y) * w + (ox + x)) * 4];
            dst[0] = src[0]; dst[1] = src[1]; dst[2] = src[2]; dst[3] = 255;
        }
    }
    stbi_image_free(data);
    return true;
}

} // namespace sfm::store::images