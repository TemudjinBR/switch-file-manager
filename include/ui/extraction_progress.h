#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace sfm { namespace ui {

struct ExtractionStatus {
    uint64_t bytes = 0;
    uint64_t total = 0;
    uint64_t remainingSeconds = 0;
    int percent = -1;
    bool hasEstimate = false;
    bool verifying = false;
};

class ExtractionProgress {
public:
    void start(uint64_t total, uint64_t nowMs) {
        *this = ExtractionProgress{};
        total_ = total;
        started_ = sampleAt_ = lastMovement_ = nowMs;
    }

    ExtractionStatus update(uint64_t bytes, uint64_t nowMs) {
        // Progress from writes is cumulative within a single attempt.
        if (bytes > lastBytes_) lastMovement_ = nowMs;
        lastBytes_ = std::max(lastBytes_, bytes);
        if (nowMs < sampleAt_) {
            sampleAt_ = lastMovement_ = started_ = nowMs;
            sampleBytes_ = lastBytes_;
            speed_ = 0;
        }
        const auto elapsed = nowMs - sampleAt_;
        if (elapsed >= 1000) {
            const double recent = double(lastBytes_ - sampleBytes_) * 1000.0 / double(elapsed);
            if (recent > 0) speed_ = speed_ > 0 ? speed_ * 0.7 + recent * 0.3 : recent;
            else if (nowMs - lastMovement_ >= 3000) speed_ = 0;
            sampleAt_ = nowMs;
            sampleBytes_ = lastBytes_;
        }

        ExtractionStatus s;
        s.bytes = lastBytes_;
        if (total_ == 0 || lastBytes_ > total_) return s; // Unknown or inconsistent size.
        s.total = total_;
        s.verifying = lastBytes_ == total_ && !complete_;
        s.percent = complete_ ? 100 : unfinishedPercent(lastBytes_, total_);
        if (nowMs - started_ >= 2000 && nowMs - lastMovement_ < 3000 &&
            speed_ > 0 && lastBytes_ > 0 && lastBytes_ < total_) {
            const double remaining = std::ceil(double(total_ - lastBytes_) / speed_);
            if (remaining > 0 && remaining <= 7.0 * 24 * 3600) {
                s.remainingSeconds = uint64_t(remaining);
                s.hasEstimate = true;
            }
        }
        return s;
    }

    void verified(uint64_t bytes) {
        complete_ = total_ > 0 && bytes == total_ && bytes >= lastBytes_;
    }

private:
    static int unfinishedPercent(uint64_t bytes, uint64_t total) {
        // Compare against ceil(total * p / 100) without overflowing uint64_t.
        const auto hundreds = total / 100;
        const auto remainder = total % 100;
        int lo = 0, hi = 99;
        while (lo < hi) {
            const int p = (lo + hi + 1) / 2;
            const auto threshold = hundreds * p + (remainder * p + 99) / 100;
            if (bytes >= threshold) lo = p;
            else hi = p - 1;
        }
        return lo;
    }
    uint64_t total_ = 0, started_ = 0, sampleAt_ = 0, lastMovement_ = 0;
    uint64_t lastBytes_ = 0, sampleBytes_ = 0;
    double speed_ = 0;
    bool complete_ = false;
};

}} // namespace sfm::ui
