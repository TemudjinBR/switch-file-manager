#include "ui/extraction_progress.h"
#include <cassert>
#include <cstdint>
#include <cstdio>
using sfm::ui::ExtractionProgress;

int main() {
    ExtractionProgress p;
    p.start(1000, 100);
    auto s = p.update(0, 100);
    assert(s.bytes == 0 && s.total == 1000 && s.percent == 0 && !s.hasEstimate);
    s = p.update(100, 1100);
    assert(s.percent == 10 && !s.hasEstimate);
    s = p.update(200, 2100);
    assert(s.bytes == 200 && s.percent == 20 && s.hasEstimate && s.remainingSeconds == 8);
    s = p.update(205, 2150);
    assert(s.percent == 20 && s.hasEstimate);
    assert(p.update(199, 2300).bytes == 205); // A stale callback cannot reverse progress.
    s = p.update(205, 5200);
    assert(s.percent == 20 && !s.hasEstimate); // Stop showing a stale estimate.
    s = p.update(400, 6200);
    assert(s.percent == 40 && s.hasEstimate && s.remainingSeconds >= 3);
    s = p.update(1000, 7200);
    assert(s.percent == 99 && s.verifying && !s.hasEstimate);
    p.verified(999);
    assert(p.update(1000, 7300).percent == 99);
    p.verified(1000);
    s = p.update(1000, 7400);
    assert(s.percent == 100 && !s.verifying && !s.hasEstimate);

    p.start(0, 10000);
    s = p.update(200, 14000);
    assert(s.bytes == 200 && s.total == 0 && s.percent == -1 && !s.hasEstimate);
    p.verified(200);
    assert(p.update(200, 14100).percent == -1);

    p.start(100, 15000);
    s = p.update(101, 15500);
    assert(s.bytes == 101 && s.total == 0 && !s.hasEstimate);
    p.start(UINT64_MAX, 16000);
    s = p.update(UINT64_MAX - 1, 17000);
    assert(s.percent == 99 && !s.verifying);
    p.start(24, 20000);
    p.update(8, 21000);
    s = p.update(12, 200);
    assert(s.bytes == 12 && s.percent == 50 && !s.hasEstimate);
    p.start(UINT64_MAX, 22000);
    p.update(1, 23000);
    s = p.update(2, 24000);
    assert(s.percent == 0 && !s.hasEstimate); // Omit impractically uncertain ETAs.
    p.start(100, 24000);
    assert(p.update(0, 24000).bytes == 0); // New attempt never inherits old values.
    for (uint64_t total = 1; total <= 777; ++total) {
        p.start(total, 0);
        for (uint64_t bytes = 0; bytes <= total; ++bytes) {
            const int exact = std::min(99, int(bytes * 100 / total));
            assert(p.update(bytes, 0).percent == exact);
        }
    }
    p.start(UINT64_MAX, 0);
    const uint64_t almostHalf = UINT64_MAX / 2;
    assert(p.update(almostHalf, 0).percent == 49);
    assert(p.update(almostHalf + 1, 0).percent == 50);
    std::puts("19 checks plus 303030 exact percentage cases passed: accounting, ETA, stall, verification, retry, unknown and large sizes");
}
