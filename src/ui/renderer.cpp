#include "ui/renderer.h"
#include "ui/cat_icon.h"
#include "ui/i18n.h"
#include "sfm_diag.h"
#ifndef HOST_TEST
#include <switch.h>
#else
#include <fstream>
#include <iterator>
#include <vector>
#endif
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <map>
#include <vector>
#define STB_TRUETYPE_IMPLEMENTATION
#define STBTT_STATIC
#include "stb_truetype.h"
namespace sfm::ui {
#ifndef HOST_TEST
static Framebuffer g_fb;
static bool framebufferReady = false, plReady = false;
#endif
static uint32_t* canvas = nullptr;
Fnt fS, fM, fL, fXS, fXL;
static stbtt_fontinfo g_info;
static bool g_fontOk = false;
static int clipX0 = 0, clipY0 = 0, clipX1 = W, clipY1 = H;
void setClip(int x, int y, int w, int h) {
    clipX0 = std::max(0, x); clipY0 = std::max(0, y);
    clipX1 = std::min(W, x + w); clipY1 = std::min(H, y + h);
}
void resetClip() { clipX0 = 0; clipY0 = 0; clipX1 = W; clipY1 = H; }

static inline void blendPx(uint32_t* p, Col c, int a) {
    uint32_t d = *p;
    int dr = d & 255, dg = (d >> 8) & 255, db = (d >> 16) & 255;
    int r = (c.r * a + dr * (255 - a)) / 255;
    int g = (c.g * a + dg * (255 - a)) / 255;
    int b = (c.b * a + db * (255 - a)) / 255;
    *p = 0xFF000000u | ((uint32_t)b << 16) | ((uint32_t)g << 8) | (uint32_t)r;
}

static void putPx(int x, int y, Col c) {
    if (x < clipX0 || x >= clipX1 || y < clipY0 || y >= clipY1 || c.a == 0) return;
    blendPx(&canvas[y * W + x], c, c.a);
}

static void hspan(int y, int xa, int xb, Col c) {
    if (y < clipY0 || y >= clipY1) return;
    xa = std::max(xa, clipX0);
    xb = std::min(xb, clipX1);
    if (xa >= xb) return;
    uint32_t* row = canvas + y * W;
    if (c.a == 255) {
        uint32_t v = 0xFF000000u | ((uint32_t)c.b << 16) | ((uint32_t)c.g << 8) | (uint32_t)c.r;
        for (int x = xa; x < xb; x++) row[x] = v;
    } else {
        for (int x = xa; x < xb; x++) blendPx(&row[x], c, c.a);
    }
}

void fillRect(int x, int y, int w, int h, Col c) {
    for (int j = y; j < y + h; j++) hspan(j, x, x + w, c);
}

void blitRgb24(int x, int y, int w, int h, const uint8_t* rgb, int scale) {
    if (!canvas || !rgb || w<=0 || h<=0 || scale<=0) return;
    for (int yy=std::max(y, clipY0); yy<std::min(y+h*scale, clipY1); ++yy) {
        const uint8_t* row=rgb+((yy-y)/scale)*w*3;
        for (int xx=std::max(x, clipX0); xx<std::min(x+w*scale, clipX1); ++xx) {
            const uint8_t* p=row+((xx-x)/scale)*3;
            canvas[yy*W+xx]=0xff000000u | uint32_t(p[2])<<16 | uint32_t(p[1])<<8 | p[0];
        }
    }
}

void blitRgbDown(int x, int y, int size, int srcSize, const uint8_t* rgb, int radius) {
    if (!canvas || !rgb || size <= 0 || srcSize <= 0) return;
    for (int dy = 0; dy < size; ++dy) {
        const int yy = y + dy;
        if (yy < clipY0 || yy >= clipY1) continue;
        const int sy0 = dy * srcSize / size, sy1 = std::max(sy0 + 1, (dy + 1) * srcSize / size);
        for (int dx = 0; dx < size; ++dx) {
            const int xx = x + dx;
            if (xx < clipX0 || xx >= clipX1) continue;
            if (radius > 0) { // fora do canto arredondado: não desenha
                const int cx = dx < radius ? radius - dx : (dx >= size - radius ? dx - (size - radius - 1) : 0);
                const int cy = dy < radius ? radius - dy : (dy >= size - radius ? dy - (size - radius - 1) : 0);
                if (cx * cx + cy * cy > radius * radius) continue;
            }
            const int sx0 = dx * srcSize / size, sx1 = std::max(sx0 + 1, (dx + 1) * srcSize / size);
            unsigned r = 0, g = 0, b = 0, n = 0;
            for (int sy = sy0; sy < sy1; ++sy)
                for (int sx = sx0; sx < sx1; ++sx) {
                    const uint8_t* p = rgb + (sy * srcSize + sx) * 3;
                    r += p[0]; g += p[1]; b += p[2]; ++n;
                }
            canvas[yy * W + xx] = 0xff000000u | uint32_t(b / n) << 16 | uint32_t(g / n) << 8 | (r / n);
        }
    }
}

// Reduz uma imagem quadrada RGBA (média por área com alfa pré-multiplicado,
// sem borda escura) e mistura com o que já está na tela.
void blitRgbaDown(int x, int y, int size, int srcSize, const uint8_t* rgba) {
    if (!canvas || !rgba || size <= 0 || srcSize <= 0) return;
    for (int dy = 0; dy < size; ++dy) {
        const int yy = y + dy;
        if (yy < clipY0 || yy >= clipY1) continue;
        const int sy0 = dy * srcSize / size, sy1 = std::max(sy0 + 1, (dy + 1) * srcSize / size);
        for (int dx = 0; dx < size; ++dx) {
            const int xx = x + dx;
            if (xx < clipX0 || xx >= clipX1) continue;
            const int sx0 = dx * srcSize / size, sx1 = std::max(sx0 + 1, (dx + 1) * srcSize / size);
            unsigned r = 0, g = 0, b = 0, a = 0, n = 0;
            for (int sy = sy0; sy < sy1; ++sy)
                for (int sx = sx0; sx < sx1; ++sx) {
                    const uint8_t* p = rgba + (sy * srcSize + sx) * 4;
                    r += p[0] * p[3]; g += p[1] * p[3]; b += p[2] * p[3]; a += p[3]; ++n;
                }
            if (!a) continue;
            const unsigned alpha = a / n;
            uint32_t& dst = canvas[yy * W + xx];
            const unsigned dr = dst & 255, dg = (dst >> 8) & 255, db = (dst >> 16) & 255;
            // cor média (r/a) misturada pela cobertura média (alpha)
            const unsigned cr = r / a, cg = g / a, cb = b / a;
            const unsigned orr = (cr * alpha + dr * (255 - alpha)) / 255;
            const unsigned og = (cg * alpha + dg * (255 - alpha)) / 255;
            const unsigned ob = (cb * alpha + db * (255 - alpha)) / 255;
            dst = 0xff000000u | ob << 16 | og << 8 | orr;
        }
    }
}

// Blit RGBA8888 1:1 com blend de alfa no canvas (0xAABBGGRR) e o mesmo clip
// de blitRgbaDown. Sem escala — quem decodificou já dimensionou a imagem.
void blitRgba(int x, int y, int w, int h, int stride, const uint8_t* rgba) {
    if (!canvas || !rgba || w <= 0 || h <= 0 || stride <= 0) return;
    for (int dy = 0; dy < h; ++dy) {
        const int yy = y + dy;
        if (yy < clipY0 || yy >= clipY1) continue;
        for (int dx = 0; dx < w; ++dx) {
            const int xx = x + dx;
            if (xx < clipX0 || xx >= clipX1) continue;
            const uint8_t* p = rgba + size_t(dy) * size_t(stride) + size_t(dx) * 4;
            const unsigned a = p[3];
            if (a == 0) continue;
            uint32_t& dst = canvas[yy * W + xx];
            const unsigned dr = dst & 255, dg = (dst >> 8) & 255, db = (dst >> 16) & 255;
            const unsigned orr = (p[0] * a + dr * (255 - a)) / 255;
            const unsigned og = (p[1] * a + dg * (255 - a)) / 255;
            const unsigned ob = (p[2] * a + db * (255 - a)) / 255;
            dst = 0xff000000u | ob << 16 | og << 8 | orr;
        }
    }
}

void fillRound(int x, int y, int w, int h, int r, Col c) {
    if (r * 2 > h) r = h / 2;
    if (r * 2 > w) r = w / 2;
    fillRect(x + r, y, w - 2 * r, h, c);
    fillRect(x, y + r, r, h - 2 * r, c);
    fillRect(x + w - r, y + r, r, h - 2 * r, c);
    for (int j = 0; j < r; j++) {
        for (int i = 0; i < r; i++) {
            float dx = (float)r - i - 0.5f, dy = (float)r - j - 0.5f;
            float cov = (float)r - sqrtf(dx * dx + dy * dy) + 0.5f;
            if (cov <= 0) continue;
            if (cov > 1) cov = 1;
            Col cc = c;
            cc.a = (uint8_t)(c.a * cov);
            putPx(x + i, y + j, cc);
            putPx(x + w - 1 - i, y + j, cc);
            putPx(x + i, y + h - 1 - j, cc);
            putPx(x + w - 1 - i, y + h - 1 - j, cc);
        }
    }
}

// ---- texto (stb_truetype)
static Fnt makeFnt(int px) {
    Fnt f;
    f.px = px;
    f.scale = stbtt_ScaleForMappingEmToPixels(&g_info, (float)px);
    int a, d, l;
    stbtt_GetFontVMetrics(&g_info, &a, &d, &l);
    f.asc = (int)lroundf(a * f.scale);
    return f;
}

struct Glyph { unsigned char* bmp; int w, h, xo, yo; float adv; };
static std::map<uint64_t, Glyph> g_glyphs;

static Glyph& getGlyph(const Fnt& f, uint32_t cp) {
    uint64_t key = ((uint64_t)f.px << 32) | cp;
    auto it = g_glyphs.find(key);
    if (it != g_glyphs.end()) return it->second;
    Glyph g = {nullptr, 0, 0, 0, 0, 0.f};
    int gi = stbtt_FindGlyphIndex(&g_info, (int)cp);
    if (gi == 0) {
        // A fonte do sistema do Switch não tem alguns símbolos (o sinal de
        // menos U+2212 sai em branco). Usa o parente mais próximo que ela tem.
        static const struct { uint32_t from, to; } kFallback[] = {
            {0x2212, '-'}, {0x2013, '-'}, {0x2014, '-'}, {0x2010, '-'}, {0x2011, '-'},
            {0x2022, 0x00B7}, {0x2192, '>'}, {0x2190, '<'}, {0x2713, 'v'}, {0x2026, '.'},
            {0x201C, '"'}, {0x201D, '"'}, {0x2018, '\''}, {0x2019, '\''}, {0x203A, '>'}, {0x2039, '<'}};
        for (const auto& f2 : kFallback)
            if (f2.from == cp) { gi = stbtt_FindGlyphIndex(&g_info, (int)f2.to); break; }
    }
    int adv = 0, lsb = 0;
    stbtt_GetGlyphHMetrics(&g_info, gi, &adv, &lsb);
    g.adv = adv * f.scale;
    g.bmp = stbtt_GetGlyphBitmap(&g_info, f.scale, f.scale, gi, &g.w, &g.h, &g.xo, &g.yo);
    g_glyphs[key] = g;
    return g_glyphs[key];
}

static uint32_t nextCp(const char*& s) {
    unsigned char c = (unsigned char)*s++;
    if (c < 0x80) return c;
    int n = (c >> 5) == 6 ? 1 : (c >> 4) == 14 ? 2 : (c >> 3) == 30 ? 3 : 0;
    if (n == 0) return '?';
    uint32_t cp = n == 1 ? (c & 0x1F) : n == 2 ? (c & 0x0F) : (c & 0x07);
    for (int i = 0; i < n; i++) {
        if (((unsigned char)*s & 0xC0) != 0x80) return '?';
        cp = (cp << 6) | ((unsigned char)*s++ & 0x3F);
    }
    return cp;
}

int textWidth(const Fnt& f, const std::string& str) {
    const char* s = str.c_str();
    float w = 0;
    while (*s) w += getGlyph(f, nextCp(s)).adv;
    return (int)(w + 0.5f);
}

std::string fitText(const Fnt& f, std::string s, int maxW) {
    if (textWidth(f, s) <= maxW) return s;
    while (!s.empty()) {
        size_t i = s.size() - 1;
        while (i > 0 && (((unsigned char)s[i]) & 0xC0) == 0x80) i--;
        s.erase(i);
        std::string t = s + "...";
        if (textWidth(f, t) <= maxW) return t;
    }
    return "";
}


// ---- kit visual da repaginada ------------------------------------------
Col mix(Col a, Col b, int t) {
    t = std::max(0, std::min(255, t));
    auto m = [t](uint8_t x, uint8_t y) { return uint8_t((x * (255 - t) + y * t) / 255); };
    return Col{m(a.r, b.r), m(a.g, b.g), m(a.b, b.b), m(a.a, b.a)};
}

void fillCircle(int cx, int cy, int r, Col c) {
    if (r <= 0) return;
    for (int j = -r; j <= r; ++j) {
        const float half = sqrtf(float(r * r - j * j) + 0.25f);
        const int full = int(half);
        hspan(cy + j, cx - full + 1, cx + full, c);
        const float edge = half - full; // borda suavizada
        if (edge > 0.05f) {
            Col e = c; e.a = uint8_t(c.a * edge);
            putPx(cx - full, cy + j, e);
            putPx(cx + full, cy + j, e);
        }
    }
}

void drawSpinner(int cx, int cy, int radius, uint64_t frame, Col c) {
    constexpr int kDots = 10;
    for (int i = 0; i < kDots; ++i) {
        const float angle = float(i) * 6.2831853f / kDots - 1.5707963f;
        const int age = int((frame + kDots - unsigned(i)) % kDots); // 0 = o mais recente
        Col dot = c;
        dot.a = uint8_t(c.a * (kDots - age) / kDots);
        fillCircle(cx + int(std::lround(cosf(angle) * float(radius))), cy + int(std::lround(sinf(angle) * float(radius))),
                   std::max(3, radius / 7), dot);
    }
}

void fillRoundGradientH(int x, int y, int w, int h, int r, Col left, Col right) {
    for (int i = 0; i < w; ++i) {
        const Col c = mix(left, right, i * 255 / std::max(1, w - 1));
        const int edge = std::min(i, w - 1 - i);
        float inset = 0;
        if (edge < r) {
            const float dx = float(r - edge) - 0.5f;
            inset = float(r) - sqrtf(std::max(0.f, float(r * r) - dx * dx));
        }
        const int whole = int(std::ceil(inset));
        fillRect(x + i, y + whole, 1, h - 2 * whole, c);
        Col soft = c; // borda suave nos cantos
        soft.a = uint8_t(c.a * (float(whole) - inset));
        if (soft.a) { fillRect(x + i, y + whole - 1, 1, 1, soft); fillRect(x + i, y + h - whole, 1, 1, soft); }
    }
}

void drawStar(int cx, int cy, int r, Col c) {
    // Cinco pontas: cada ponto compara o raio com a borda da estrela naquele ângulo.
    constexpr float kTip = 6.2831853f / 5, kInner = 0.5f;
    for (int j = -r; j <= r; ++j)
        for (int i = -r; i <= r; ++i) {
            const float dist = sqrtf(float(i * i + j * j));
            float angle = atan2f(float(i), float(-j));
            angle = std::fabs(angle - kTip * std::round(angle / kTip)); // 0 na ponta, kTip/2 no vale
            // Reta entre a ponta (raio r) e o vale (raio r*kInner), em coordenadas polares.
            const float half = kTip / 2, a = float(r), b = float(r) * kInner;
            const float edge = a * b * sinf(half) / (a * sinf(angle) + b * sinf(half - angle));
            const float cover = std::clamp(edge - dist + 0.5f, 0.f, 1.f);
            if (cover <= 0) continue;
            Col dot = c;
            dot.a = uint8_t(c.a * cover);
            fillRect(cx + i, cy + j, 1, 1, dot);
        }
}

void drawLine(int x0, int y0, int x1, int y1, int thick, Col c) {
    const float dx = float(x1 - x0), dy = float(y1 - y0);
    const float len = std::max(1.f, sqrtf(dx * dx + dy * dy));
    const int steps = int(len);
    const int r = std::max(1, thick / 2);
    for (int i = 0; i <= steps; ++i)
        fillCircle(x0 + int(dx * i / len + 0.5f), y0 + int(dy * i / len + 0.5f), r, c);
}

static void fillTriangle(int x0, int y0, int x1, int y1, int x2, int y2, Col c) {
    // Varredura por linhas horizontais; suficiente para ícones pequenos.
    const int top = std::min({y0, y1, y2}), bottom = std::max({y0, y1, y2});
    for (int yy = top; yy <= bottom; ++yy) {
        float xs[3];
        int n = 0;
        const int px[3] = {x0, x1, x2}, py[3] = {y0, y1, y2};
        for (int e = 0; e < 3; ++e) {
            const int a = e, b = (e + 1) % 3;
            if ((py[a] <= yy && py[b] > yy) || (py[b] <= yy && py[a] > yy))
                xs[n++] = px[a] + float(yy - py[a]) * (px[b] - px[a]) / float(py[b] - py[a]);
        }
        if (n >= 2) hspan(yy, int(std::min(xs[0], xs[1]) + 0.5f), int(std::max(xs[0], xs[1]) + 0.5f), c);
    }
}

void fillGradientV(int x, int y, int w, int h, Col top, Col bottom) {
    for (int j = 0; j < h; ++j) hspan(y + j, x, x + w, mix(top, bottom, h > 1 ? j * 255 / (h - 1) : 0));
}

void drawShadow(int x, int y, int w, int h, int r, int spread) {
    // A sombra só aparece em volta do painel (que é desenhado por cima depois):
    // pinta apenas as quatro faixas de fora, em vez de misturar a caixa inteira
    // várias vezes. Mesmo resultado na tela, uma fração dos pixels.
    const int sx0 = clipX0, sy0 = clipY0, sx1 = clipX1, sy1 = clipY1;
    const int inset = std::min(r, std::min(w, h) / 2); // cantos arredondados do painel deixam ver a sombra
    const int bands[4][4] = {
        {x - spread, y - spread + 6, w + 2 * spread, spread - 6 + inset},     // em cima
        {x - spread, y + h - inset, w + 2 * spread, spread + 6 + inset},     // embaixo
        {x - spread, y + inset, spread + inset, h - 2 * inset},              // esquerda
        {x + w - inset, y + inset, spread + inset, h - 2 * inset}};          // direita
    for (const auto& b : bands) {
        clipX0 = std::max(sx0, b[0]); clipY0 = std::max(sy0, b[1]);
        clipX1 = std::min(sx1, b[0] + b[2]); clipY1 = std::min(sy1, b[1] + b[3]);
        if (clipX0 >= clipX1 || clipY0 >= clipY1) continue;
        for (int i = spread; i > 0; i -= 2) {
            const int a = 34 * (spread - i + 2) / (spread + 2);
            fillRound(x - i, y - i + 6, w + 2 * i, h + 2 * i, r + i, Col{0, 0, 0, uint8_t(a / 3)});
        }
    }
    clipX0 = sx0; clipY0 = sy0; clipX1 = sx1; clipY1 = sy1;
}

static std::string extOf(const std::string &name) {
    const auto dot = name.find_last_of('.');
    if (dot == std::string::npos || dot + 1 >= name.size()) return "";
    std::string e = name.substr(dot + 1);
    for (auto &ch : e) ch = char(tolower((unsigned char)ch));
    return e;
}

Icon iconForName(const std::string &name, bool dir) {
    if (dir) return Icon::Folder;
    const std::string e = extOf(name);
    auto in = [&](std::initializer_list<const char *> list) {
        for (const char *v : list) if (e == v) return true;
        return false;
    };
    if (in({"nsp", "nsz", "xci", "xcz"})) return Icon::Game;
    if (in({"torrent"})) return Icon::Torrent;
    if (in({"zip", "rar", "7z", "tar", "gz", "sfm-part"})) return Icon::Archive;
    if (in({"nro", "ovl"})) return Icon::App;
    if (in({"png", "jpg", "jpeg", "bmp", "gif", "webp"})) return Icon::Image;
    if (in({"mp4", "mkv", "avi", "webm", "mov"})) return Icon::Video;
    if (in({"mp3", "wav", "ogg", "flac", "m4a"})) return Icon::Audio;
    if (in({"txt", "ini", "json", "cfg", "log", "md", "xml", "csv"})) return Icon::Text;
    return Icon::File;
}

Col iconColor(Icon icon) {
    switch (icon) {
    case Icon::Folder: return Col{250, 188, 58, 255};
    case Icon::Game: case Icon::Installed: return Col{238, 66, 78, 255};
    case Icon::Archive: return Col{168, 124, 255, 255};
    case Icon::App: case Icon::Install: return Col{62, 174, 241, 255};
    case Icon::Image: return Col{70, 204, 140, 255};
    case Icon::Video: return Col{255, 128, 74, 255};
    case Icon::Audio: return Col{240, 96, 184, 255};
    case Icon::Text: return Col{150, 166, 192, 255};
    case Icon::Cloud: case Icon::Drive: return Col{66, 160, 255, 255};
    case Icon::Add: case Icon::Phone: case Icon::Link: return Col{52, 199, 120, 255};
    case Icon::Clean: return Col{255, 170, 40, 255};
    case Icon::Wifi: return Col{0, 200, 210, 255};
    case Icon::Settings: case Icon::Help: case Icon::Home: return Col{150, 160, 190, 255};
    case Icon::Exit: return Col{236, 92, 88, 255};
    case Icon::Cat: return Col{246, 176, 92, 255};
    case Icon::Torrent: return Col{70, 215, 170, 255};
    case Icon::Star: return Col{250, 196, 50, 255};
    case Icon::Store: return Col{255, 170, 64, 255}; // laranja "vitrine" da loja
    default: return Col{125, 137, 163, 255};
    }
}

void drawIcon(Icon icon, int x, int y, int size) {
    const Col c = iconColor(icon);
    const Col white{255, 255, 255, 255};
    const float s = size / 32.f;
    auto S = [s](float v) { return int(v * s + 0.5f); };
    switch (icon) {
    case Icon::Folder:
        fillRound(x + S(1), y + S(4), S(13), S(8), S(2), mix(c, Col{0, 0, 0, 255}, 40));
        fillRound(x + S(1), y + S(8), S(30), S(21), S(4), c);
        fillRound(x + S(1), y + S(11), S(30), S(18), S(4), mix(c, white, 40));
        return;
    case Icon::Cloud: case Icon::Drive:
        fillCircle(x + S(11), y + S(18), S(7), c);
        fillCircle(x + S(18), y + S(13), S(9), c);
        fillCircle(x + S(24), y + S(19), S(6), c);
        fillRound(x + S(4), y + S(18), S(26), S(9), S(4), c);
        return;
    case Icon::Add:
        fillCircle(x + S(16), y + S(16), S(15), c);
        fillRound(x + S(14), y + S(8), S(4), S(16), S(2), white);
        fillRound(x + S(8), y + S(14), S(16), S(4), S(2), white);
        return;
    case Icon::Install:
        fillRound(x + S(4), y + S(22), S(24), S(7), S(3), c);
        fillRound(x + S(14), y + S(2), S(4), S(16), S(2), c);
        drawLine(x + S(9), y + S(12), x + S(16), y + S(19), std::max(2, S(4)), c);
        drawLine(x + S(23), y + S(12), x + S(16), y + S(19), std::max(2, S(4)), c);
        return;
    case Icon::Clean:
        fillRound(x + S(7), y + S(8), S(18), S(22), S(3), c);
        fillRound(x + S(4), y + S(5), S(24), S(4), S(2), c);
        fillRound(x + S(12), y + S(2), S(8), S(4), S(2), c);
        for (int i = 0; i < 3; ++i) fillRound(x + S(11 + i * 4), y + S(12), S(2), S(14), S(1), mix(c, white, 120));
        return;
    case Icon::Wifi:
        for (int ring = 1; ring <= 3; ++ring)
            for (int deg = -135; deg <= -45; deg += 3) {
                const float a = deg * 3.14159f / 180.f;
                fillCircle(x + S(16 + ring * 8 * cosf(a)), y + S(27 + ring * 8 * sinf(a)), std::max(1, S(2)), c);
            }
        fillCircle(x + S(16), y + S(26), S(3), c);
        return;
    case Icon::Settings:
        fillCircle(x + S(16), y + S(16), S(11), c);
        for (int i = 0; i < 8; ++i) {
            const float a = 3.14159f * i / 4;
            fillCircle(x + S(16 + 12 * cosf(a)), y + S(16 + 12 * sinf(a)), S(3.5f), c);
        }
        fillCircle(x + S(16), y + S(16), S(5), white);
        return;
    case Icon::Installed:
        fillRound(x + S(2), y + S(9), S(28), S(16), S(8), c);
        fillRound(x + S(7), y + S(15), S(8), S(3), S(1), white);
        fillRound(x + S(9), y + S(13), S(3), S(8), S(1), white);
        fillCircle(x + S(22), y + S(15), S(2), white);
        fillCircle(x + S(25), y + S(19), S(2), white);
        return;
    case Icon::Cat: // o gatinho escolhido pelo autor (assets/branding/gatinho-cafezinho.png)
        blitRgbaDown(x, y, size, cat::kSize, cat::kRgba);
        return;
    case Icon::Torrent: // peers P2P ligados a uma seta de download
        fillCircle(x + S(5), y + S(6), S(3), mix(c, white, 60));
        fillCircle(x + S(27), y + S(6), S(3), mix(c, white, 60));
        fillCircle(x + S(16), y + S(3), S(2), mix(c, white, 60));
        drawLine(x + S(7), y + S(8), x + S(13), y + S(11), std::max(1, S(2)), mix(c, white, 60));
        drawLine(x + S(25), y + S(8), x + S(19), y + S(11), std::max(1, S(2)), mix(c, white, 60));
        fillRound(x + S(14), y + S(10), S(4), S(10), S(2), c);
        drawLine(x + S(9), y + S(16), x + S(16), y + S(23), std::max(2, S(4)), c);
        drawLine(x + S(23), y + S(16), x + S(16), y + S(23), std::max(2, S(4)), c);
        fillRound(x + S(6), y + S(26), S(20), S(4), S(2), c);
        return;
    case Icon::Exit: // porta aberta com seta para fora
        fillRound(x + S(3), y + S(3), S(15), S(26), S(3), c);
        fillRound(x + S(6), y + S(6), S(9), S(20), S(1), mix(c, Col{0, 0, 0, 255}, 110));
        fillRound(x + S(11), y + S(14), S(14), S(4), S(2), white);
        drawLine(x + S(22), y + S(10), x + S(28), y + S(16), std::max(2, S(3)), white);
        drawLine(x + S(22), y + S(22), x + S(28), y + S(16), std::max(2, S(3)), white);
        return;
    case Icon::Star: drawStar(x + S(16), y + S(17), S(15), c); return;
    case Icon::Store: // lojinha: toldo listrado, fachada, porta e vitrines
        fillRound(x + S(3), y + S(13), S(26), S(16), S(3), c);
        fillRound(x + S(2), y + S(6), S(28), S(8), S(3), mix(c, white, 30));
        fillRound(x + S(6), y + S(6), S(4), S(8), S(1), mix(c, Col{0, 0, 0, 255}, 45));
        fillRound(x + S(14), y + S(6), S(4), S(8), S(1), mix(c, Col{0, 0, 0, 255}, 45));
        fillRound(x + S(22), y + S(6), S(4), S(8), S(1), mix(c, Col{0, 0, 0, 255}, 45));
        fillRound(x + S(13), y + S(20), S(7), S(9), S(2), mix(c, white, 55));
        fillRound(x + S(6), y + S(17), S(5), S(4), S(1), mix(c, white, 40));
        fillRound(x + S(22), y + S(17), S(5), S(4), S(1), mix(c, white, 40));
        return;
    case Icon::Help: {
        fillCircle(x + S(16), y + S(16), S(15), c);
        const Fnt &f = size >= 48 ? fL : size >= 28 ? fM : fS;
        drawText(f, "?", x + S(16), y + S(16) - f.asc * 6 / 10, white, 0, 2);
        return;
    }
    case Icon::Home:
        drawLine(x + S(3), y + S(15), x + S(16), y + S(3), std::max(2, S(4)), c);
        drawLine(x + S(29), y + S(15), x + S(16), y + S(3), std::max(2, S(4)), c);
        fillRound(x + S(7), y + S(14), S(18), S(16), S(3), c);
        fillRound(x + S(13), y + S(20), S(6), S(10), S(2), white);
        return;
    case Icon::Phone:
        fillRound(x + S(8), y + S(1), S(17), S(30), S(4), c);
        fillRound(x + S(10), y + S(5), S(13), S(20), S(2), white);
        fillCircle(x + S(16), y + S(28), S(1.5f), white);
        return;
    case Icon::Link:
        fillRound(x + S(2), y + S(10), S(18), S(12), S(6), c);
        fillRound(x + S(6), y + S(14), S(10), S(4), S(2), white);
        fillRound(x + S(12), y + S(10), S(18), S(12), S(6), c);
        fillRound(x + S(16), y + S(14), S(10), S(4), S(2), white);
        fillRound(x + S(10), y + S(14), S(12), S(4), S(2), c);
        return;
    default: break;
    }
    // Documento com canto dobrado e um símbolo do tipo (formas, sem texto).
    fillRound(x + S(4), y + S(1), S(24), S(30), S(4), c);
    fillRound(x + S(19), y + S(1), S(9), S(9), S(2), mix(c, white, 110));
    const int cx = x + S(16), cy = y + S(19);
    switch (icon) {
    case Icon::Game:
        fillRound(cx - S(8), cy - S(4), S(16), S(9), S(4), white);
        fillCircle(cx - S(4), cy, std::max(1, S(1.6f)), c);
        fillCircle(cx + S(4), cy, std::max(1, S(1.6f)), c);
        break;
    case Icon::Archive:
        for (int i = 0; i < 4; ++i) fillRect(cx - S(2) + (i % 2) * S(2), cy - S(8) + i * S(3), S(2), S(2), white);
        fillRound(cx - S(3), cy + S(4), S(6), S(5), S(1), white);
        break;
    case Icon::App:
        for (int i = 0; i < 4; ++i)
            fillRound(cx - S(6) + (i % 2) * S(7), cy - S(6) + (i / 2) * S(7), S(5), S(5), S(1), white);
        break;
    case Icon::Image:
        fillTriangle(cx - S(8), cy + S(6), cx - S(2), cy - S(3), cx + S(4), cy + S(6), white);
        fillTriangle(cx - S(1), cy + S(6), cx + S(4), cy - S(1), cx + S(8), cy + S(6), mix(white, c, 60));
        fillCircle(cx + S(5), cy - S(6), std::max(1, S(2)), white);
        break;
    case Icon::Video:
        fillTriangle(cx - S(4), cy - S(6), cx - S(4), cy + S(6), cx + S(6), cy, white);
        break;
    case Icon::Audio:
        fillCircle(cx - S(3), cy + S(4), S(3), white);
        fillRect(cx - S(1), cy - S(7), std::max(1, S(2)), S(11), white);
        fillRound(cx - S(1), cy - S(7), S(7), S(3), S(1), white);
        break;
    case Icon::Text:
        for (int i = 0; i < 3; ++i) fillRound(cx - S(7), cy - S(5) + i * S(5), i == 2 ? S(9) : S(14), S(2), S(1), white);
        break;
    default: break;
    }
}

// Uma ou duas letras cabem no círculo; "L/R" pede uma pílula.
static int keyBadgeWidth(const std::string &key) {
    return key.size() < 3 || key == "−" ? 34 : std::max(34, textWidth(fS, key) + 18);
}
int keyHintWidth(const std::string &key, const std::string &label) {
    return keyBadgeWidth(key) + 8 + textWidth(fS, sfm::i18n::trExact(label)) + 18;
}

int drawKeyHint(const std::string &key, const std::string &label, int x, int y, Col text) {
    const int badge = keyBadgeWidth(key);
    if (badge == 34) fillCircle(x + 17, y + 17, 17, C_PAN2);
    else fillRound(x, y, badge, 34, 17, C_PAN2);
    if (key == "−" || key == "+") { // desenhados: a fonte do Switch não tem o "−"
        fillRound(x + 17 - 7, y + 17 - 2, 14, 3, 1, C_ACC);
        if (key == "+") fillRound(x + 17 - 1, y + 17 - 7, 3, 14, 1, C_ACC);
    } else {
        drawText(fS, key, x + badge / 2, y + 17 - fS.px * 2 / 3 + 1, C_ACC, 0, 2);
    }
    drawText(fS, label, x + badge + 8, y + 17 - fS.px * 2 / 3 + 1, text);
    return keyHintWidth(key, label);
}

#ifdef HOST_TEST
static std::vector<PreviewText> textRecords;
const std::vector<PreviewText>& previewText() { return textRecords; }
void clearPreviewText() { textRecords.clear(); }
#endif
// align: 0 esquerda, 1 direita, 2 centro
void drawText(const Fnt& f, std::string s, int x, int y, Col c, int maxW, int align, bool translate) {
#ifdef HOST_TEST
    const std::string original = s;
#endif
    // Texto marcado como literal nunca é traduzido, e a marca nunca aparece na tela.
    if (sfm::i18n::isLiteral(s)) s = s.substr(1);
    else if (translate) s = sfm::i18n::trExact(s);
    if (maxW > 0) s = fitText(f, s, maxW);
    int tw = textWidth(f, s);
    if (align == 1) x -= tw;
    else if (align == 2) x -= tw / 2;
#ifdef HOST_TEST
    textRecords.push_back({original, s, x, y, tw, f.px, c});
#endif
    int base = y + f.asc;
    float pen = (float)x;
    const char* p = s.c_str();
    while (*p) {
        Glyph& g = getGlyph(f, nextCp(p));
        if (g.bmp) {
            int px = (int)(pen + 0.5f) + g.xo, py = base + g.yo;
            for (int j = 0; j < g.h; j++) {
                int yy = py + j;
                if (yy < clipY0 || yy >= clipY1) continue;
                for (int i = 0; i < g.w; i++) {
                    int xx = px + i;
                    if (xx < clipX0 || xx >= clipX1) continue;
                    int a = g.bmp[j * g.w + i] * c.a / 255;
                    if (a) blendPx(&canvas[yy * W + xx], c, a);
                }
            }
        }
        pen += g.adv;
    }
}

int drawWrapped(const Fnt& f, const std::string& source, int x, int y, int maxW, int lineH, Col c, int align) {
    const std::string s = sfm::i18n::trExact(source);
    // Quebra por palavras medindo a fonte real; palavra maior que a largura
    // é partida por caractere (UTF-8) para nunca sair da caixa.
    std::vector<std::string> lines;
    std::string line;
    auto flush = [&] { lines.push_back(line); line.clear(); };
    for (size_t at = 0; at <= s.size();) {
        size_t end = s.find_first_of(" \n", at);
        if (end == std::string::npos) end = s.size();
        std::string word = s.substr(at, end - at);
        while (!word.empty() && textWidth(f, word) > maxW) {
            size_t cut = word.size();
            while (cut > 1 && textWidth(f, word.substr(0, cut)) > maxW) {
                --cut;
                while (cut > 1 && ((unsigned char)word[cut] & 0xC0) == 0x80) --cut;
            }
            if (!line.empty()) flush();
            lines.push_back(word.substr(0, cut));
            word.erase(0, cut);
        }
        if (!word.empty()) {
            if (!line.empty() && textWidth(f, line + " " + word) > maxW) flush();
            if (!line.empty()) line += " ";
            line += word;
        }
        if (end >= s.size()) break;
        if (s[end] == '\n') flush();
        at = end + 1;
    }
    if (!line.empty() || lines.empty()) flush();
    for (size_t i = 0; i < lines.size(); ++i)
        drawText(f, lines[i], align == 2 ? x + maxW / 2 : align == 1 ? x + maxW : x,
                 y + int(i) * lineH, c, maxW, align);
    return int(lines.size());
}

#ifndef HOST_TEST
void present() {
    u32 stride;
    uint32_t* fb = (uint32_t*)framebufferBegin(&g_fb, &stride);
    for (int y = 0; y < H; y++) memcpy((uint8_t*)fb + (size_t)y * stride, canvas + (size_t)y * W, W * 4);
    framebufferEnd(&g_fb);
}

bool initialize() {
    Result pl = plInitialize(PlServiceType_User);
    if (R_FAILED(pl)) { sfm_diag::write("ERRO", "Fonte do sistema indisponível"); return false; }
    plReady = true;
    canvas = (uint32_t*)malloc((size_t)W * H * 4);
    if (!canvas) { sfm_diag::write("ERRO", "Memória insuficiente para a interface"); return false; }
    Result rc = framebufferCreate(&g_fb, nwindowGetDefault(), W, H, PIXEL_FORMAT_RGBA_8888, 2);
    if (R_FAILED(rc)) { sfm_diag::write("ERRO", "Falha ao criar framebuffer"); return false; }
    framebufferReady = true;
    framebufferMakeLinear(&g_fb);

    PlFontData font;
    if (canvas && R_SUCCEEDED(plGetSharedFontByType(&font, PlSharedFontType_Standard))) {
        const unsigned char* data = (const unsigned char*)font.address;
        int off = stbtt_GetFontOffsetForIndex(data, 0);
        if (stbtt_InitFont(&g_info, data, off)) {
            fS = makeFnt(21);
            fM = makeFnt(26);
            fL = makeFnt(34);
            fXS = makeFnt(17);
            fXL = makeFnt(44);
            g_fontOk = true;
        }
    }

    if (!g_fontOk) sfm_diag::write("ERRO", "Falha ao carregar fonte da interface");
    return g_fontOk;
}
#else
bool initializePreview(const std::string& fontPath) {
    static std::vector<unsigned char> font;
    std::ifstream input(fontPath, std::ios::binary);
    font.assign(std::istreambuf_iterator<char>(input), {});
    if (font.empty() || !stbtt_InitFont(&g_info, font.data(), 0)) return false;
    canvas=static_cast<uint32_t*>(calloc(size_t(W)*H, 4));
    fS=makeFnt(21); fM=makeFnt(26); fL=makeFnt(34); fXS=makeFnt(15); fXL=makeFnt(44);
    return g_fontOk=canvas!=nullptr;
}
const uint32_t* previewPixels() { return canvas; }
void present() {}
#endif
void shutdown() {
    for (auto& entry : g_glyphs) stbtt_FreeBitmap(entry.second.bmp, nullptr);
    g_glyphs.clear();
#ifndef HOST_TEST
    if (framebufferReady) framebufferClose(&g_fb);
    framebufferReady = false;
    if (plReady) plExit();
    plReady = false;
#endif
    free(canvas); canvas = nullptr;
    g_fontOk = false;
}
}
