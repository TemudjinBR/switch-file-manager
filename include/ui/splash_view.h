#pragma once
#include <cstdint>
#include <string>
namespace sfm::ui {
void drawSplash(const std::string &phase, uint64_t completed = 0, uint64_t total = 0, uint64_t frame = 0, uint64_t elapsed = 0);
}
