#pragma once
#include <string>
#include <vector>
namespace sfm::ui {
struct GuideSection {
    std::string heading;
    std::vector<std::string> lines;
};
class Guide {
    void build();

  public:
    int selected = 0, chapter = -1;
    size_t page = 0;
    std::vector<std::vector<GuideSection>> pages;
    void move(int dx, int dy);
    void turn(int delta);
    void open();
    bool back(); // true: sair; false: voltou ao índice
    void touch(int x, int y);
    void draw() const;
};
} // namespace sfm::ui
