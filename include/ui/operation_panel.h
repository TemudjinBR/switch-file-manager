#pragma once
#include <cstdint>
#include <string>
#include <vector>
namespace sfm::ui {
class OperationPanel {
  public:
    std::string title;
    std::vector<std::vector<std::string>> pages;
    size_t page = 0;
    bool cancellable = false, download = false, paused = false, quick = false;
    uint64_t done = 0, total = 0;
    OperationPanel(std::string title, const std::string &body);
    void turn(int delta);
    void draw() const;
};
} // namespace sfm::ui
