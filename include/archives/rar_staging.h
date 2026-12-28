#pragma once
#include "rar_archive_progress.h"
#include "storage/publish_dir.h"
#include <cctype>
#include <cerrno>
#include <cstdio>
#include <filesystem>
#include <fcntl.h>
#include <string_view>
#include <limits>
#include <map>
#include <string>
#include <unistd.h>
#include <vector>

namespace sfm::restore {
namespace fs = std::filesystem;
enum class Result { Ok, Cancelled, Format, Io, Busy, Password, Unsupported, MissingPart };
using Count = uint64_t;
using Tick = Count (*)();
using Show = bool (*)(ui::ExtractionStatus, void*);

static inline bool safePart(const std::string& name) {
    if (name.empty() || name.size() > 240 || name == "." || name == ".." ||
        name.back() == '.' || name.back() == ' ') return false;
    for (unsigned char c : name)
        if (c < 32 || c == 127 || std::string_view("\\/:*?\"<>|").find(c) != std::string_view::npos) return false;
    auto base = name.substr(0, name.find('.'));
    for (char& c : base) if (c >= 'A' && c <= 'Z') c += 'a'-'A';
    if (base == "con" || base == "prn" || base == "aux" || base == "nul") return false;
    return !(base.size()==4 && (base.compare(0,3,"com")==0 || base.compare(0,3,"lpt")==0) &&
              base[3] >= '1' && base[3] <= '9');
}

// Recovery bench: trusted parent and one operator, opaque private staging root.
// No generic rename fallback. Switch publication remains pending console validation.
class Stage {
public:
    Stage(const fs::path& parent, Count size, Tick tick, Show show, void* ctx)
      : parent_(parent), tick_(tick), show_(show), ctx_(ctx), total_(size) {
        tracker_.start(size, tick_());
        auto pattern=(parent_/".sfm-stage-XXXXXX").string();
        if (auto path = mkdtemp(pattern.data())) root_=path;
    }
    Stage(const Stage&)=delete;
    Stage& operator=(const Stage&)=delete;
    ~Stage() {
        if (out_) std::fclose(out_);
        if (!root_.empty()) { std::error_code ec; fs::remove_all(root_,ec); }
    }
    bool ready() const { return !root_.empty(); }
    bool begin(std::string_view name, Count expected, bool dir) {
        if (!ready() || out_ || dirActive_ || name.empty() || (dir && expected != 0)) return false;
        fs::path path=root_;
        std::string folded, exact;
        size_t pos=0, depth=0;
        for (;;) {
            const size_t sep=name.find_first_of("/\\",pos);
            const std::string part(name.substr(pos,sep==name.npos?name.npos:sep-pos));
            if (!safePart(part) || ++depth > 30) return false;
            path/=part;
            if (!exact.empty()) { exact+='/'; folded+='/'; }
            exact+=part;
            for (unsigned char c : part) folded+=char(c>='A' && c<='Z'?c+('a'-'A'):c);
            const auto [it, inserted]=names_.emplace(folded,exact);
            if (!inserted && it->second!=exact) return false;
            if (sep==name.npos) break;
            pos=sep+1;
        }
        std::error_code ec;
        if (dir) {
            fs::create_directories(path,ec);
            if (ec || !fs::is_directory(path,ec) || ec) return false;
        } else {
            fs::create_directories(path.parent_path(),ec);
            if (ec || !(out_=std::fopen(path.c_str(),"wbx"))) return false;
        }
        dirActive_=dir; expected_=expected; wrote_=0;
        return tracker_.beginEntry();
    }
    bool write(const void* data, size_t len) {
        if (!out_ || len > expected_-wrote_) return false;
        const size_t count=std::fwrite(data,1,len,out_);
        wrote_+=count;
        if (!tracker_.wrote(count) || count!=len) return false;
        return poll();
    }
    bool end() {
        if ((!out_&&!dirActive_)||wrote_!=expected_) return false;
        if (out_) {
            // Sincronizar com o cartão antes de publicar o diretório: fclose
            // sozinho não garante que os dados saíram do cache; sem fsync,
            // uma queda de energia pode publicar arquivo truncado.
            bool ok = std::fflush(out_) == 0;
            if (ok && ::fsync(::fileno(out_)) != 0) ok = false;
            if (std::fclose(out_) != 0) ok = false;
            out_=nullptr;
            if (!ok) return false;
        }
        dirActive_=false;
        return tracker_.endEntry();
    }
    bool poll() {
        if (!show_ || show_(tracker_.display(tick_()),ctx_)) return true;
        cancelled_=true;
        return false;
    }
    bool cancelled() const { return cancelled_; }
    Result commit(const std::string& outputName) {
        if (!safePart(outputName) || !ready() || out_ || dirActive_) return Result::Io;
        if (!poll() || cancelled_) return Result::Cancelled;
        if (total_ && tracker_.display(tick_()).bytes != total_) return Result::Format;
        const fs::path final=parent_/outputName;
        // Reject ASCII case-folded collisions as on the Switch's FAT volumes.
        std::error_code ec; const auto lower=[](std::string s){ for(auto& c:s) if(c>='A'&&c<='Z') c+='a'-'A'; return s; };
        for (fs::directory_iterator it(parent_,ec), e; !ec && it!=e; it.increment(ec))
            if (lower(it->path().filename().string()) == lower(outputName)) return Result::Busy;
        if (ec) return Result::Io;
        switch (publishDir(root_.c_str(),final.c_str())) {
            case PublishedDir::Exists: return Result::Busy;
            case PublishedDir::Blocked: return Result::Io;
            case PublishedDir::Ok: break;
        }
        root_.clear();
        tracker_.finish(true);
        if (show_) show_(tracker_.display(tick_()),ctx_);
        return Result::Ok;
    }
private:
    fs::path parent_,root_;
    ui::ArchiveProgress tracker_;
    std::FILE* out_=nullptr;
    std::map<std::string,std::string> names_;
    Tick tick_;
    Show show_;
    void* ctx_;
    Count total_=0,expected_=0,wrote_=0;
    bool dirActive_=false,cancelled_=false;
};
}
