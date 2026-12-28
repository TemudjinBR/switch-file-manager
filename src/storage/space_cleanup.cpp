// Switch File Manager — "Liberar espaço" (leitura do cartão e restos apagáveis).
#include "storage/space_cleanup.h"

#include <algorithm>
#include <cerrno>
#include <cstring>
#include <dirent.h>
#include <map>
#include <sys/stat.h>
#include <unistd.h>

namespace sfm::cleanup {
namespace {
bool endsWith(const std::string& s, const char* suffix) {
    const std::size_t n = std::strlen(suffix);
    return s.size() >= n && s.compare(s.size() - n, n, suffix) == 0;
}
std::string lower(std::string s) {
    for (auto& c : s) if (c >= 'A' && c <= 'Z') c = char(c + 32);
    return s;
}
std::string join(const std::string& a, const std::string& b) {
    return a.empty() || a.back() == '/' ? a + b : a + "/" + b;
}
void keepTop(std::vector<Item>& list, Item item, std::size_t topN) {
    if (topN == 0) return;
    auto pos = std::upper_bound(list.begin(), list.end(), item,
                                [](const Item& a, const Item& b) { return a.bytes > b.bytes; });
    if (static_cast<std::size_t>(pos - list.begin()) >= topN) return;
    list.insert(pos, std::move(item));
    if (list.size() > topN) list.pop_back();
}
} // namespace

Leftover classify(const std::string& path, const std::string& name, bool dir) {
    if (!dir && (endsWith(name, ".sfm-part") || endsWith(name, ".sfm-link"))) return Leftover::PartialDownload;
    const std::string l = lower(path);
    const std::size_t at = l.find("/nintendo/contents/placehld/");
    if (!dir && at != std::string::npos) return Leftover::InstallPlaceholder;
    if (!dir && (name == ".DS_Store" || name.rfind("._", 0) == 0)) return Leftover::MacJunk;
    if (dir && (name == ".Trashes" || name == ".Spotlight-V100" || name == ".fseventsd" || name == ".TemporaryItems"))
        return Leftover::MacJunk;
    return Leftover::None;
}

const char* describe(Leftover kind) {
    switch (kind) {
        case Leftover::PartialDownload: return "Download incompleto do app";
        case Leftover::InstallPlaceholder: return "Resto de instalação interrompida";
        case Leftover::MacJunk: return "Arquivo de sistema do Mac";
        default: return "";
    }
}

namespace {
struct Walker {
    std::size_t topN;
    const std::function<bool(std::uint64_t)>& keepGoing;
    Report& report;
    std::string root;
    std::map<std::string, std::uint64_t> folders; // até 2 níveis

    // Soma o tamanho de uma pasta inteira (para restos que são pastas).
    std::uint64_t walk(const std::string& dir, int depth, bool inLeftover) {
        DIR* d = opendir(dir.c_str());
        if (!d) return 0;
        std::uint64_t total = 0;
        while (struct dirent* e = readdir(d)) {
            const std::string name = e->d_name;
            if (name == "." || name == "..") continue;
            if (report.cancelled) break;
            const std::string full = join(dir, name);
            struct stat st {};
            if (lstat(full.c_str(), &st) != 0 || S_ISLNK(st.st_mode)) continue;
            const bool isDir = S_ISDIR(st.st_mode);
            const Leftover kind = inLeftover ? Leftover::None : classify(full, name, isDir);
            if (isDir) {
                const std::uint64_t size = walk(full, depth + 1, inLeftover || kind != Leftover::None);
                total += size;
                if (kind != Leftover::None) report.leftovers.push_back({full, size, true, kind});
                if (depth < 2) folders[full] = size;
            } else {
                const std::uint64_t size = std::uint64_t(st.st_size);
                total += size;
                ++report.files;
                report.bytes += size;
                if ((report.files & 255) == 0 && keepGoing && !keepGoing(report.files)) report.cancelled = true;
                if (kind != Leftover::None) report.leftovers.push_back({full, size, false, kind});
                keepTop(report.largestFiles, {full, size, false, Leftover::None}, topN);
            }
        }
        closedir(d);
        return total;
    }
};
} // namespace

Report scan(const std::string& root, std::size_t topN, const std::function<bool(std::uint64_t)>& keepGoing) {
    Report report;
    Walker walker{topN, keepGoing, report, root, {}};
    walker.walk(root, 0, false);
    for (const auto& [path, bytes] : walker.folders) keepTop(report.largestFolders, {path, bytes, true, Leftover::None}, topN);
    std::sort(report.leftovers.begin(), report.leftovers.end(), [](const Item& a, const Item& b) { return a.bytes > b.bytes; });
    return report;
}

namespace {
bool removeTree(const std::string& path, std::string& error) {
    struct stat st {};
    if (lstat(path.c_str(), &st) != 0) return errno == ENOENT;
    if (!S_ISDIR(st.st_mode)) {
        if (unlink(path.c_str()) == 0 || errno == ENOENT) return true;
        error = path + ": " + std::strerror(errno);
        return false;
    }
    DIR* d = opendir(path.c_str());
    if (!d) { error = path + ": " + std::strerror(errno); return false; }
    std::vector<std::string> children;
    while (struct dirent* e = readdir(d)) {
        const std::string name = e->d_name;
        if (name != "." && name != "..") children.push_back(join(path, name));
    }
    closedir(d);
    for (const auto& child : children)
        if (!removeTree(child, error)) return false;
    if (rmdir(path.c_str()) == 0 || errno == ENOENT) return true;
    error = path + ": " + std::strerror(errno);
    return false;
}
} // namespace

bool removeLeftover(const Item& item, std::string& error) {
    const std::size_t slash = item.path.find_last_of('/');
    const std::string name = slash == std::string::npos ? item.path : item.path.substr(slash + 1);
    struct stat st {};
    if (lstat(item.path.c_str(), &st) != 0) return true; // já sumiu
    const bool isDir = S_ISDIR(st.st_mode);
    if (classify(item.path, name, isDir) == Leftover::None) { error = item.path + ": não é um resto."; return false; }
    return removeTree(item.path, error);
}

} // namespace sfm::cleanup
