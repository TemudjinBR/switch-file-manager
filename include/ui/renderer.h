#pragma once
#include <cstdint>
#include <string>
#ifdef HOST_TEST
#include <vector>
#endif
namespace sfm::ui {
struct Col { uint8_t r, g, b, a; };
inline constexpr int W = 1280, H = 720;
// Modal nunca encosta nas bordas: no máximo 85% da largura, com margem
// interna para o texto quebrar de linha em vez de cortar.
inline constexpr int MODAL_MAX_W = W * 85 / 100; // 1088
inline constexpr int MODAL_MARGIN = 36;
inline constexpr int ROWS = 10, ROW_H = 46, LIST_TOP = 116, PANE_Y = 72, PANE_H = 530, PANE_W = 610;

inline Col C_BG = {11, 15, 24, 255};
inline Col C_PANEL = {22, 29, 43, 255};
inline Col C_PAN2 = {35, 47, 66, 255};
inline Col C_SEL = {43, 57, 77, 255};
inline Col C_ACC = {62, 174, 241, 255};
inline Col C_ACCD = {35, 105, 156, 255};
inline Col C_TXT = {232, 237, 247, 255};
inline Col C_DIM = {125, 137, 163, 255};
// Texto auxiliar legível sobre os painéis escuros (contraste mínimo 7:1).
inline Col C_READ = {190, 203, 224, 255};
inline Col C_RED = {244, 106, 106, 255};
inline Col C_GRN = {84, 214, 140, 255};
inline Col C_YEL = {250, 204, 21, 255};

struct Fnt { int px; float scale; int asc; };
extern Fnt fS, fM, fL, fXS, fXL;
bool initialize();
void shutdown();
void setClip(int x, int y, int w, int h);
void resetClip();
void fillRect(int x, int y, int w, int h, Col c);
void fillRound(int x, int y, int w, int h, int r, Col c);
int textWidth(const Fnt& f, const std::string& str);
std::string fitText(const Fnt& f, std::string s, int maxW);
// translate=false para nomes de arquivos e caminhos (nunca traduzidos).
void drawText(const Fnt& f, std::string s, int x, int y, Col c, int maxW = 0, int align = 0, bool translate = true);
// Quebra o texto medindo a fonte real e desenha todas as linhas dentro de
// maxW (nunca trunca). Retorna o número de linhas desenhadas.
int drawWrapped(const Fnt& f, const std::string& s, int x, int y, int maxW, int lineH, Col c, int align = 0);
// ---- kit visual da repaginada (0.17): formas, sombras, ícones e teclas.
void fillCircle(int cx, int cy, int r, Col c);
// Faixa arredondada com transição horizontal de cor (destaque das seções).
void fillRoundGradientH(int x, int y, int w, int h, int r, Col left, Col right);
void drawStar(int cx, int cy, int r, Col c);
void drawLine(int x0, int y0, int x1, int y1, int thick, Col c);
void fillGradientV(int x, int y, int w, int h, Col top, Col bottom);
// Indicador de atividade: 10 pontos em círculo, o mais claro gira com frame.
void drawSpinner(int cx, int cy, int radius, uint64_t frame, Col c);
void drawShadow(int x, int y, int w, int h, int r, int spread = 10);
Col mix(Col a, Col b, int t); // t de 0 (a) a 255 (b)
// Ícone por tipo de arquivo, desenhado com formas (sem imagens externas).
enum class Icon { Folder, Game, Archive, App, Image, Video, Audio, Text, Cloud, File,
                  Add, Install, Drive, Clean, Wifi, Settings, Installed, Help, Home, Phone, Link, Cat, Torrent,
                  Store, Star, Exit, DriveRemove };
Icon iconForName(const std::string &name, bool dir);
Col iconColor(Icon icon);
void drawIcon(Icon icon, int x, int y, int size);
// Botão de tecla (círculo com a letra + rótulo). Retorna a largura desenhada.
int drawKeyHint(const std::string &key, const std::string &label, int x, int y, Col text);
int keyHintWidth(const std::string &key, const std::string &label);
// Tela de espera: quem a desenha marca o quadro; present() avisa o gancho se o
// quadro mostrado era de espera (usado pela luz do botão HOME).
extern void (*presentHook)(bool waiting);
void markWaiting();
void blitRgb24(int x, int y, int w, int h, const uint8_t* rgb, int scale = 1);
// Reduz uma imagem quadrada RGB888 (média por área) para size x size, com
// cantos arredondados (raio radius). Usado para o logotipo oficial.
void blitRgbDown(int x, int y, int size, int srcSize, const uint8_t* rgb, int radius = 0);
void blitRgbaDown(int x, int y, int size, int srcSize, const uint8_t* rgba);
// Blit RGBA8888 em 1:1 (stride = bytes por linha) — blend com alfa no canvas
// (0xAABBGGRR), respeitando o clip. A decodificação já entrega o tamanho final.
void blitRgba(int x, int y, int w, int h, int stride, const uint8_t* rgba);
void present();
#ifdef HOST_TEST
struct PreviewText { std::string original, rendered; int x, y, width, px; Col color; };
const std::vector<PreviewText>& previewText();
void clearPreviewText();
bool initializePreview(const std::string& fontPath);
const uint32_t* previewPixels();
#endif
}
