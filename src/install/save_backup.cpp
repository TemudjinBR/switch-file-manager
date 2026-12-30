// Switch File Manager — parte portátil do backup de saves.
#include "games/save_backup.h"

#include <algorithm>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <dirent.h>
#include <fcntl.h>
#include <memory>
#include <sys/stat.h>
#include <unistd.h>

namespace sfm::games {
namespace {

std::string join(const std::string& a, const std::string& b) {
    if (a.empty()) return b;
    return a.back() == '/' ? a + b : a + "/" + b;
}

// Lista a pasta. Falha ao abrir ou no meio da leitura é erro: uma pasta que não
// pôde ser lida nunca pode passar por vazia (o backup ficaria sem ela e diria "ok").
bool names(const std::string& dir, std::vector<std::string>& out) {
    out.clear();
    DIR* d = opendir(dir.c_str());
    if (!d) return false;
    int code = 0;
    for (;;) {
        errno = 0;
        dirent* e = readdir(d);
        if (!e) { code = errno; break; }
        if (std::strcmp(e->d_name, ".") != 0 && std::strcmp(e->d_name, "..") != 0) out.push_back(e->d_name);
    }
    if (closedir(d) != 0 && !code) code = errno;
    std::sort(out.begin(), out.end());
    return code == 0;
}

std::vector<std::string> names(const std::string& dir) {
    std::vector<std::string> out;
    names(dir, out);
    return out;
}

bool isDir(const std::string& path) {
    struct stat st {};
    return stat(path.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
}

bool makeDirs(const std::string& path) {
    std::string cur;
    for (std::size_t i = 0; i <= path.size(); ++i) {
        if (i == path.size() || (path[i] == '/' && i > 0 && path[i - 1] != ':')) {
            cur = path.substr(0, i);
            if (!cur.empty() && !isDir(cur) && mkdir(cur.c_str(), 0777) != 0 && errno != EEXIST) return false;
        }
    }
    return isDir(path);
}

bool copyFile(const std::string& src, const std::string& dst, std::uint64_t& done, std::uint64_t total,
              const CopyProgress& progress, const std::string& label, std::string& error) {
    const int in = open(src.c_str(), O_RDONLY);
    if (in < 0) { error = "Não foi possível ler " + label + "."; return false; }
    const int out = open(dst.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (out < 0) { close(in); error = "Não foi possível gravar " + label + "."; return false; }
    std::unique_ptr<char[]> buf(new char[256 * 1024]);
    bool ok = true;
    for (;;) {
        const ssize_t n = read(in, buf.get(), 256 * 1024);
        if (n < 0) { ok = false; error = "Erro ao ler " + label + "."; break; }
        if (n == 0) break;
        for (ssize_t w = 0; w < n;) {
            const ssize_t put = write(out, buf.get() + w, std::size_t(n - w));
            if (put <= 0) { ok = false; error = "Erro ao gravar " + label + " (sem espaço?)."; break; }
            w += put;
        }
        if (!ok) break;
        done += std::uint64_t(n);
        if (progress && !progress(done, total, label)) { ok = false; error = "Cancelado."; break; }
    }
    close(in);
    if (close(out) != 0 && ok) { ok = false; error = "Erro ao fechar " + label + "."; }
    return ok;
}

bool copyRec(const std::string& src, const std::string& dst, const std::string& rel, std::uint64_t& done,
             std::uint64_t total, const CopyProgress& progress, const std::function<bool()>& afterFile,
             std::size_t& copied, std::string& error) {
    if (!makeDirs(dst)) { error = "Não foi possível criar a pasta " + (rel.empty() ? dst : rel) + "."; return false; }
    std::vector<std::string> list;
    if (!names(src, list)) { error = "Não foi possível ler a pasta " + (rel.empty() ? std::string("principal do save") : rel) + "."; return false; }
    for (const auto& n : list) {
        const std::string s = join(src, n), d = join(dst, n), r = rel.empty() ? n : rel + "/" + n;
        if (isDir(s)) {
            if (!copyRec(s, d, r, done, total, progress, afterFile, copied, error)) return false;
        } else {
            if (!copyFile(s, d, done, total, progress, r, error)) return false;
            if (afterFile && !afterFile()) { error = "O console recusou gravar " + r + "."; return false; }
            ++copied;
        }
    }
    return true;
}

bool removeRec(const std::string& path) {
    if (isDir(path)) {
        std::vector<std::string> list;
        if (!names(path, list)) return false;
        for (const auto& n : list)
            if (!removeRec(join(path, n))) return false;
        return rmdir(path.c_str()) == 0;
    }
    return unlink(path.c_str()) == 0;
}

} // namespace

std::string safeFolderName(const std::string& raw) {
    std::string out;
    for (unsigned char c : raw) {
        if (c < 0x20 || c == 0x7F || std::strchr("/\\:*?\"<>|", c)) out += ' ';
        else out += char(c);
    }
    while (!out.empty() && (out.back() == ' ' || out.back() == '.')) out.pop_back();
    std::size_t start = 0;
    while (start < out.size() && (out[start] == ' ' || out[start] == '.')) ++start;
    out = out.substr(start);
    if (out.size() > 80) out.resize(80);
    return out;
}

std::string backupGameFolder(const std::string& gameName, std::uint64_t appId) {
    char id[20];
    std::snprintf(id, sizeof id, "%016llX", static_cast<unsigned long long>(appId));
    const std::string name = safeFolderName(gameName);
    return (name.empty() ? std::string("Jogo") : name) + " [" + id + "]";
}

std::string backupStamp(std::time_t when) {
    std::tm tm {};
    localtime_r(&when, &tm);
    char buf[32];
    std::strftime(buf, sizeof buf, "%Y-%m-%d_%H-%M-%S", &tm);
    return buf;
}

bool treeSize(const std::string& path, std::uint64_t& bytes, std::size_t& files) {
    struct stat st {};
    if (stat(path.c_str(), &st) != 0) return false;
    if (!S_ISDIR(st.st_mode)) { bytes += std::uint64_t(st.st_size); ++files; return true; }
    std::vector<std::string> list;
    if (!names(path, list)) return false;
    for (const auto& n : list)
        if (!treeSize(join(path, n), bytes, files)) return false;
    return true;
}

bool copyTree(const std::string& src, const std::string& dst, const CopyProgress& progress,
              const std::function<bool()>& afterFile, std::string& error) {
    std::uint64_t total = 0, done = 0;
    std::size_t files = 0, copied = 0;
    if (!treeSize(src, total, files)) {
        error = "Não foi possível ler todos os arquivos da origem. Nada foi copiado.";
        return false;
    }
    if (!copyRec(src, dst, "", done, total, progress, afterFile, copied, error)) return false;
    // Conferência final: o número de arquivos copiados tem de bater com o contado antes.
    if (copied != files) {
        error = "A cópia ficou com " + std::to_string(copied) + " de " + std::to_string(files) + " arquivos. O backup não está completo.";
        return false;
    }
    return true;
}

bool clearTree(const std::string& dir, std::string& error) {
    std::vector<std::string> list;
    if (!names(dir, list)) { error = "Não foi possível ler a pasta para apagar."; return false; }
    for (const auto& n : list)
        if (!removeRec(join(dir, n))) { error = "Não foi possível apagar " + n + "."; return false; }
    return true;
}

std::vector<std::string> listBackups(const std::string& gameFolder) {
    std::vector<std::pair<std::string, std::string>> found; // (data, usuário/data)
    for (const auto& user : names(gameFolder)) {
        const std::string u = join(gameFolder, user);
        if (!isDir(u)) continue;
        for (const auto& stamp : names(u))
            if (isDir(join(u, stamp))) found.push_back({stamp, user + "/" + stamp});
    }
    std::sort(found.begin(), found.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    std::vector<std::string> out;
    for (auto& f : found) out.push_back(f.second);
    return out;
}

} // namespace sfm::games
