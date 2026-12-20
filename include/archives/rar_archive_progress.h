#pragma once
#include "ui/extraction_progress.h"
#include <limits>

namespace sfm { namespace ui {

// Called by the destination writer, not by the decompressor before a write.
// One object per operation; start again only after failed staging is discarded.
class ArchiveProgress {
public:
    void start(uint64_t verifiedTotal, uint64_t now) {
        bytes_ = entry_ = 0;
        active_ = true;
        entryActive_ = false;
        tracker_.start(verifiedTotal, now);
    }
    bool beginEntry() {
        if (!active_ || entryActive_) return false;
        entry_ = 0;
        entryActive_ = true;
        return true;
    }
    bool wrote(uint64_t size) {
        if (!active_ || !entryActive_) return false;
        if (size > std::numeric_limits<uint64_t>::max() - bytes_) {
            finish(false);
            return false;
        }
        bytes_ += size;
        entry_ += size;
        return true;
    }
    // For adapters reporting the absolute output offset of the current file.
    // Duplicate reports are harmless. A backwards offset isn't a write.
    bool wroteThrough(uint64_t offset) {
        return active_ && entryActive_ && offset >= entry_ && wrote(offset - entry_);
    }
    bool endEntry() {
        if (!active_ || !entryActive_) return false;
        entryActive_ = false;
        return true;
    }
    // true only after all entries, CRC and staging commit; false on skip/error/cancel.
    void finish(bool committed) {
        if (!active_) return;
        if (committed && !entryActive_) tracker_.verified(bytes_);
        active_ = entryActive_ = false;
    }
    ExtractionStatus display(uint64_t now) {
        auto s = tracker_.update(bytes_, now);
        if (!active_) {
            s.verifying = s.hasEstimate = false;
            s.remainingSeconds = 0;
        }
        return s;
    }
private:
    ExtractionProgress tracker_;
    uint64_t bytes_ = 0, entry_ = 0;
    bool active_ = false, entryActive_ = false;
};

}} // namespace sfm::ui
