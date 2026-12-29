#pragma once
#include <cstdint>
#include <cstdlib>
namespace sfm::ui {
struct Direction {
    int x = 0, y = 0;
};
// Um toque = um passo. Segurando, repete depois de 300 ms, a cada 75 ms.
// A repetição exige tempo E quadros (18 quadros no início, 4 entre passos):
// assim um relógio adiantado (emulador) ou um laço sem vsync não fazem o
// cursor disparar.
class DirectionRepeat {
    Direction held{};
    uint64_t due = 0;
    int frames = 0, dueFrames = 0;

  public:
    static constexpr int kFirstDelayMs = 300, kRepeatMs = 75, kFirstFrames = 18, kRepeatFrames = 4;

    Direction poll(int lx, int ly, int rx, int ry, int dx, int dy, uint64_t now) {
        Direction next{dx, dy};
        if (!dx && !dy) {
            // Analógico com folga: liga em 14000 e só solta abaixo de 9000, e
            // mantém o eixo atual enquanto ele não soltar. Sem isso, o stick
            // perto do limite (ou com folga/drift) liga e desliga a cada
            // quadro e cada vez conta como um toque novo.
            const int press = 14000, release = 9000;
            auto pick = [&](int x, int y) {
                Direction d{};
                if (held.y && std::abs(y) >= release) d.y = y > 0 ? -1 : 1;
                else if (held.x && std::abs(x) >= release) d.x = x > 0 ? 1 : -1;
                else if (std::abs(x) >= press || std::abs(y) >= press) {
                    if (std::abs(y) >= std::abs(x)) d.y = y > 0 ? -1 : 1;
                    else d.x = x > 0 ? 1 : -1;
                }
                return d;
            };
            next = pick(lx, ly);
            if (!next.x && !next.y) next = pick(rx, ry);
        }
        if (next.x && next.y)
            next.x = 0; // Uma única direção por leitura, inclusive com dois analógicos.
        if (next.x || next.y) {
            if (next.x != held.x || next.y != held.y) {
                held = next;
                due = now + kFirstDelayMs;
                frames = 0;
                dueFrames = kFirstFrames;
                return next;
            }
            ++frames;
            if (now >= due && frames >= dueFrames) {
                due = now + kRepeatMs;
                dueFrames = frames + kRepeatFrames;
                return next;
            }
            return {};
        }
        held = {};
        return {};
    }
};
} // namespace sfm::ui
