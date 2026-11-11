#pragma once
#include <cstdint>
#include <cstdlib>
namespace sfm::ui {
struct Direction {
    int x = 0, y = 0;
};
class DirectionRepeat {
    Direction held{};
    uint64_t due = 0;

  public:
    Direction poll(int lx, int ly, int rx, int ry, int dx, int dy, uint64_t now) {
        Direction next{dx, dy};
        if (!dx && !dy) {
            int x = lx, y = ly;
            const int dead = 11000;
            if (std::abs(x) < dead && std::abs(y) < dead) {
                x = rx;
                y = ry;
            }
            if (std::abs(x) >= dead || std::abs(y) >= dead) {
                if (std::abs(y) >= std::abs(x))
                    next.y = y > 0 ? -1 : 1;
                else
                    next.x = x > 0 ? 1 : -1;
            }
        }
        if (next.x && next.y)
            next.x = 0; // Uma única direção por leitura, inclusive com dois analógicos.
        if (next.x != held.x || next.y != held.y) {
            held = next;
            due = now + 300;
            return next;
        }
        if ((next.x || next.y) && now >= due) {
            due = now + 75;
            return next;
        }
        return {};
    }
};
} // namespace sfm::ui
