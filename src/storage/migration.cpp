#include "storage/migration.h"
#include "core/paths.h"
#include "security/sha256.h"
#include "sfm_diag.h"
#include <algorithm>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <dirent.h>
#include <fcntl.h>
#include <map>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <unistd.h>
#include <vector>

namespace sfm::migration {
namespace {
struct Item {
    std::string from, to, hash;
    uint64_t bytes = 0;
};
Result result;
Progress feedback;
Reporter reporting;
Phase phase;
void emit(const std::string &name, uint64_t completed = 0, uint64_t total = 0) {
    phase = {name, completed, total};
    if (reporting)
        reporting(phase);
}
uint64_t readBytes = 0;
bool tick(uint64_t bytes) {
    readBytes += bytes;
    if (reporting)
        reporting(phase);
    return !feedback || feedback(readBytes);
}
#ifdef HOST_TEST
std::string fault;
int faultCode = 0;
bool crashFault = false;
unsigned writeLimit = 0;
#endif
bool fail(const std::string &stage, int code, const std::string &context = "") {
    emit("Migração suspensa; dados preservados");
    result.stage = stage;
    result.code = code ? code : EIO;
    result.detail = context;
    sfm_diag::event(sfm_diag::Level::Error, "MIGRACAO", stage, result.code,
                    "Migração suspensa; originais preservados", context);
    return false;
}
bool step(const char *stage) {
#ifdef HOST_TEST
    if (fault == stage) {
        fault.clear();
        if (crashFault)
            std::_Exit(77);
        return fail(stage, faultCode);
    }
#endif
    return true;
}
bool directory(const std::string &path) {
    struct stat st {};
    if (lstat(path.c_str(), &st) == 0)
        return S_ISDIR(st.st_mode) ? true : fail("tipo-diretorio", ENOTDIR, path);
    if (errno != ENOENT)
        return fail("acesso-diretorio", errno, path);
    auto slash = path.find_last_of('/');
    if (slash != std::string::npos && slash > 5 && !directory(path.substr(0, slash)))
        return false;
    return mkdir(path.c_str(), 0700) == 0 ? true : fail("criar-diretorio", errno, path);
}
bool digest(const std::string &path, std::string &hash, uint64_t &size) {
    int fd = open(path.c_str(), O_RDONLY
#ifdef O_NOFOLLOW
                                    | O_NOFOLLOW
#endif
    );
    if (fd < 0)
        return fail("abrir-origem", errno, path);
    struct stat st {};
    if (fstat(fd, &st) != 0 || !S_ISREG(st.st_mode)) {
        int e = errno;
        close(fd);
        return fail("tipo-origem", e ? e : EINVAL, path);
    }
    security::Sha256 sha;
    uint8_t b[32768];
    size = 0;
    int cause = 0;
    for (;;) {
        ssize_t n = read(fd, b, sizeof b);
        if (n < 0 && errno == EINTR)
            continue;
        if (n < 0) {
            cause = errno;
            break;
        }
        if (!n)
            break;
        size += uint64_t(n);
        sha.update(b, size_t(n));
        if (!tick(uint64_t(n))) {
            cause = ECANCELED;
            break;
        }
    }
    if (close(fd) != 0 && !cause)
        cause = errno;
    if (cause)
        return fail("ler-origem", cause, path);
    hash = sha.finish();
    return true;
}
bool children(const std::string &path, std::vector<std::string> &names) {
    struct stat info {};
    if (lstat(path.c_str(), &info) != 0)
        return errno == ENOENT ? true : fail("inventariar", errno, path);
    if (!S_ISDIR(info.st_mode))
        return fail("link-ou-tipo-nao-suportado", EINVAL, path);
    DIR *dir = opendir(path.c_str());
    if (!dir)
        return errno == ENOENT ? true : fail("inventariar", errno, path);
    int code = 0;
    for (;;) {
        errno = 0;
        auto *e = readdir(dir);
        if (!e) {
            code = errno;
            break;
        }
        std::string n = e->d_name;
        if (n != "." && n != "..")
            names.push_back(n);
        if (names.size() > 200000) {
            code = EOVERFLOW;
            break;
        }
    }
    if (closedir(dir) != 0 && !code)
        code = errno;
    std::sort(names.begin(), names.end());
    return code ? fail("inventariar", code, path) : true;
}
bool exists(const std::string &path) {
    struct stat st {};
    return lstat(path.c_str(), &st) == 0;
}
bool inventory(const std::string &from, const std::string &to, std::vector<Item> &items, unsigned depth = 0) {
    struct stat st {};
    if (lstat(from.c_str(), &st) != 0)
        return errno == ENOENT ? true : fail("inventariar", errno, from);
    if (depth > 32 || items.size() > 200000)
        return fail("limite-inventario", EOVERFLOW, from);
    if (S_ISDIR(st.st_mode)) {
        std::vector<std::string> names;
        if (!children(from, names))
            return false;
        for (auto &n : names)
            if (!inventory(from + "/" + n, to + "/" + n, items, depth + 1))
                return false;
        return true;
    }
    if (!S_ISREG(st.st_mode))
        return fail("link-ou-tipo-nao-suportado", EINVAL, from);
    Item item{from, to, "", 0};
    if (!digest(from, item.hash, item.bytes))
        return false;
    items.push_back(std::move(item));
    return true;
}
std::string hashText(const std::string &text);
bool put(const std::string &path, const std::string &text) {
    if (!directory(path.substr(0, path.find_last_of('/'))))
        return false;
    std::string temp;
    int fd = -1;
    for (unsigned n = 0; n < 10000; ++n) {
        temp = path + ".pending-" + std::to_string(n);
        fd = open(temp.c_str(), O_WRONLY | O_CREAT | O_EXCL, 0600);
        if (fd >= 0)
            break;
        if (errno != EEXIST)
            return fail("criar-journal", errno, path);
    }
    if (fd < 0)
        return fail("limite-journal", EOVERFLOW, path);
    size_t at = 0;
    int code = 0;
    while (at < text.size()) {
        ssize_t n = write(fd, text.data() + at, text.size() - at);
        if (n < 0 && errno == EINTR)
            continue;
        if (n <= 0) {
            code = n < 0 ? errno : EIO;
            break;
        }
        at += size_t(n);
    }
    if (!code && fsync(fd) != 0)
        code = errno;
    if (close(fd) != 0 && !code)
        code = errno;
    if (code)
        return fail("sincronizar-journal", code, path);
    std::string verified;
    uint64_t count = 0;
    if (!digest(temp, verified, count) || verified != hashText(text) || count != text.size())
        return fail("validar-journal", EILSEQ, path);
    if (exists(path) || rename(temp.c_str(), path.c_str()) != 0)
        return fail("publicar-journal", errno ? errno : EEXIST, path);
    return true;
}
bool small(const std::string &path, std::string &text) {
    int fd = open(path.c_str(), O_RDONLY);
    if (fd < 0)
        return fail("ler-journal", errno, path);
    char b[4097];
    ssize_t n = read(fd, b, sizeof b);
    int code = errno;
    close(fd);
    if (n < 0 || n > 4096)
        return fail("ler-journal", n < 0 ? code : EFBIG, path);
    text.assign(b, size_t(n));
    return true;
}
std::string hashText(const std::string &text) {
    security::Sha256 h;
    h.update(reinterpret_cast<const uint8_t *>(text.data()), text.size());
    return h.finish();
}
bool copy(Item item) {
    if (!step("antes-copia"))
        return false;
    if (exists(item.to)) {
        std::string hash;
        uint64_t size;
        if (!digest(item.to, hash, size))
            return false;
        if (hash == item.hash && size == item.bytes) {
            ++result.identical;
            return true;
        }
        // Não substituir nenhum destino: guardar versão de origem em caminho por conteúdo.
        ++result.conflicts;
        item.to = std::string(paths::kBackupDir) + "/migration/conflicts/" +
                  hashText(item.from).substr(0, 16) + "/" + item.hash;
        if (exists(item.to)) {
            if (!digest(item.to, hash, size))
                return false;
            return hash == item.hash && size == item.bytes ? true : fail("conflito-backup", EEXIST, item.to);
        }
    }
    if (!directory(item.to.substr(0, item.to.find_last_of('/'))))
        return false;
    const std::string temp = item.to + ".sfm-migrating-" + item.hash;
    struct stat st {};
    uint64_t offset = 0;
    if (lstat(temp.c_str(), &st) == 0) {
        if (!S_ISREG(st.st_mode) || st.st_size < 0 || uint64_t(st.st_size) > item.bytes)
            return fail("temporario-invalido", EINVAL, temp);
        offset = uint64_t(st.st_size);
    } else if (errno != ENOENT)
        return fail("examinar-temporario", errno, temp);
    int source = open(item.from.c_str(), O_RDONLY), target = -1;
    if (source < 0)
        return fail("abrir-copia-origem", errno, item.from);
    // Conferir prefixo, em vez de confiar no tamanho deixado pela execução anterior.
    int check = offset ? open(temp.c_str(), O_RDONLY) : -1;
    uint8_t a[32768], b[32768];
    uint64_t validated = 0;
    int code = 0;
    if (offset && check < 0)
        code = errno;
    auto exact = [&](int fd, uint8_t *buffer, size_t wanted) {
        size_t at = 0;
        while (at < wanted) {
            ssize_t n = read(fd, buffer + at, wanted - at);
            if (n < 0 && errno == EINTR)
                continue;
            if (n <= 0) {
                code = n < 0 ? errno : EILSEQ;
                return false;
            }
            at += size_t(n);
        }
        return true;
    };
    while (!code && validated < offset) {
        size_t want = size_t(std::min<uint64_t>(sizeof a, offset - validated));
        if (!exact(source, a, want) || !exact(check, b, want))
            break;
        if (memcmp(a, b, want)) {
            code = EILSEQ;
            break;
        }
        validated += want;
        if (!tick(want)) {
            code = ECANCELED;
            break;
        }
    }
    if (check >= 0 && close(check) != 0 && !code)
        code = errno;
    // Fechar a leitura antes de abrir para escrita: o serviço FS não permite reabrir
    // um arquivo com escritor ativo. fstat usa o descritor, não reabre o caminho.
    if (!code) {
        target = open(temp.c_str(),
                      O_WRONLY | O_CREAT
#ifdef O_NOFOLLOW
                          | O_NOFOLLOW
#endif
                      ,
                      0600);
        if (target < 0) {
            int code = errno;
            close(source);
            return fail("abrir-temporario", code, temp);
        }
        struct stat opened {};
        if (fstat(target, &opened) != 0)
            code = errno;
        else if (!S_ISREG(opened.st_mode) || opened.st_size < 0 || uint64_t(opened.st_size) != offset)
            code = ESTALE;
    }
    if (!code && lseek(target, off_t(offset), SEEK_SET) < 0)
        code = errno;
    uint64_t copiedBytes = offset;
    while (!code) {
        ssize_t n = read(source, a, sizeof a);
        if (n < 0 && errno == EINTR)
            continue;
        if (n < 0) {
            code = errno;
            break;
        }
        if (!n)
            break;
        size_t at = 0;
        while (at < size_t(n)) {
            if (!step("gravar-copia")) {
                code = result.code;
                break;
            }
            if (copiedBytes >= 32768 && !step("copia-meio")) {
                code = result.code;
                break;
            }
            size_t amount = size_t(n) - at;
#ifdef HOST_TEST
            if (writeLimit)
                amount = std::min<size_t>(amount, writeLimit);
#endif
            ssize_t written = write(target, a + at, amount);
            if (written < 0 && errno == EINTR)
                continue;
            if (written <= 0) {
                code = written < 0 ? errno : EIO;
                break;
            }
            at += size_t(written);
            copiedBytes += uint64_t(written);
            if (!tick(uint64_t(written))) {
                code = ECANCELED;
                break;
            }
        }
    }
    if (!code && (!step("sincronizar-copia") || fsync(target) != 0))
        code = result.code ? result.code : errno;
    if (close(source) != 0 && !code)
        code = errno;
    if (target >= 0 && close(target) != 0 && !code)
        code = errno;
    if (code) {
        if (result.code)
            return false;
        return fail("copiar", code, item.from);
    }
    std::string hash;
    uint64_t bytes;
    if (!digest(temp, hash, bytes) || hash != item.hash || bytes != item.bytes)
        return fail("validar-copia", EILSEQ, item.to);
    if (!digest(item.from, hash, bytes) || hash != item.hash || bytes != item.bytes)
        return fail("origem-mudou", ESTALE, item.from);
    if (!step("publicar-copia"))
        return false;
    if (exists(item.to) || rename(temp.c_str(), item.to.c_str()) != 0)
        return fail("publicar-copia", errno ? errno : EEXIST, item.to);
    if (!digest(item.to, hash, bytes) || hash != item.hash || bytes != item.bytes)
        return fail("reler-publicacao", EILSEQ, item.to);
    ++result.copied;
    return true;
}
bool configName(const std::string &n) {
    for (auto base : {"google.json", "token.txt", "drive-account.json", "login.disabled", "favoritos.txt",
                      "historico.txt", "update-settings.json", "logging.conf"})
        if (n == base || n.rfind(std::string(base) + ".", 0) == 0)
            return true;
    return false;
}
bool bundle(const std::string &path) {
    std::vector<std::string> names;
    if (!children(path, names))
        return false;
    for (auto &n : names)
        for (auto base : {"google.json", "token.txt", "drive-account.json", "login.disabled"})
            if (n == base || n.rfind(std::string(base) + ".", 0) == 0)
                return true;
    return false;
}
bool anyConfig(const std::string &path) {
    std::vector<std::string> names;
    if (!children(path, names))
        return false;
    for (auto &n : names)
        if (configName(n))
            return true;
    return false;
}
} // namespace
namespace {
uint32_t u32(const unsigned char *p) {
    return uint32_t(p[0]) | uint32_t(p[1]) << 8 | uint32_t(p[2]) << 16 | uint32_t(p[3]) << 24;
}
uint64_t u64(const unsigned char *p) { return uint64_t(u32(p)) | uint64_t(u32(p + 4)) << 32; }
bool ownMain(const std::string &path) {
    struct stat st {};
    if (lstat(path.c_str(), &st) != 0 || !S_ISREG(st.st_mode) || st.st_size < 0x4000 ||
        st.st_size > 32 * 1024 * 1024)
        return false;
    FILE *f = fopen(path.c_str(), "rb");
    if (!f)
        return false;
    unsigned char h[0x80]{}, a[0x38]{};
    char title[0x200]{};
    bool ok = fread(h, 1, sizeof h, f) == sizeof h && memcmp(h + 0x10, "NRO0", 4) == 0;
    const uint64_t exe = u32(h + 0x18);
    ok = ok && exe >= 0x80 && exe < uint64_t(st.st_size) && fseeko(f, off_t(exe), SEEK_SET) == 0 &&
         fread(a, 1, sizeof a, f) == sizeof a && memcmp(a, "ASET", 4) == 0;
    const uint64_t offset = u64(a + 24), size = u64(a + 32);
    ok = ok && size == 0x4000 && offset >= 0x38 && offset <= uint64_t(st.st_size) - exe &&
         size <= uint64_t(st.st_size) - exe - offset;
    ok = ok && fseeko(f, off_t(exe + offset), SEEK_SET) == 0 &&
         fread(title, 1, sizeof title, f) == sizeof title && memchr(title, 0, sizeof title) &&
         strcmp(title, "Switch File Manager") == 0;
    fclose(f);
    return ok;
}
} // namespace
bool retireLegacyExecutables(std::string &error) {
    if (paths::executingNro != paths::kMainNro || !ownMain(paths::kMainNro)) {
        error = "Caminho ativo não canônico/verificável; nenhuma cópia desativada. Feche e abra o NRO do "
                "pacote canônico.";
        return false;
    }
    for (const std::string root : {paths::kLegacyAppRoot, paths::kLegacyConfigDir}) {
        const std::string path = root + "/SwitchFileManager.nro";
        if (!exists(path))
            continue;
        if (!ownMain(path)) {
            error = "Cópia legada não reconhecida preservada; consultar cópias no SD";
            return false;
        }
        Item item;
        item.from = path;
        if (!digest(path, item.hash, item.bytes)) {
            error = result.stage + " errno=" + std::to_string(result.code);
            return false;
        }
        item.to = std::string(paths::kBackupDir) + "/installations/" + hashText(root).substr(0, 16) + "-" +
                  item.hash + ".nro.saved";
        if (!copy(item)) {
            error = result.stage + " errno=" + std::to_string(result.code);
            return false;
        }
        std::string hash;
        uint64_t bytes;
        if (!digest(path, hash, bytes) || hash != item.hash || bytes != item.bytes) {
            error = "Cópia legada mudou; preservada";
            return false;
        }
        const std::string retired = path + ".sfm-preserved-" + item.hash;
        if (exists(retired)) {
            error = "Nome de preservação já existe; ambas cópias preservadas";
            return false;
        }
        if (rename(path.c_str(), retired.c_str()) != 0) {
            error = "Desativar cópia legada errno=" + std::to_string(errno);
            return false;
        }
        sfm_diag::event(sfm_diag::Level::Info, "INSTALACAO", "copia-legada-preservada", 0,
                        "Backup validado; extensão .nro inativada sem exclusão", root);
    }
    return true;
}

Result run(bool recheck, Progress progress, Reporter reporter) {
    result = {};
    feedback = std::move(progress);
    struct ResetCallbacks {
        ~ResetCallbacks() {
            reporting = {};
            feedback = {};
        }
    } resetCallbacks;
    reporting = std::move(reporter);
    emit("Localizando dados e inventariando arquivos");
    readBytes = 0;
    const std::string root = paths::kAppRoot, cache = paths::kCacheDir,
                      backup = std::string(paths::kBackupDir) + "/migration", done = backup + "/complete.txt",
                      plan = backup + "/plan.txt";
    if (!directory(root) || !directory(backup) || !directory(cache))
        return result;
    const bool completed = exists(done);
    if (completed && !recheck) {
        std::string text;
        if (!small(done, text) || text != "SFM_MIGRATION_1\n") {
            fail("marcador-invalido", EINVAL, done);
            return result;
        }
        if (!exists(paths::kConfigDir) || !directory(paths::kConfigDir)) {
            fail("config-migrada-ausente", ENOENT);
            return result;
        }
        result.ready = true;
        emit("Migração concluída", 1, 1);
        return result;
    }
    if (!directory(root) || !directory(backup) || !directory(cache))
        return result;
    std::vector<std::string> roots = {paths::kLegacyConfigDir, paths::kLegacyAppRoot, root};
    std::string chosen;
    if (completed)
        chosen = "canonical";
    else if (exists(plan)) {
        if (!small(plan, chosen))
            return result;
        if (chosen != "canonical" && chosen != "empty" &&
            std::find(roots.begin(), roots.end(), chosen) == roots.end()) {
            fail("plano-invalido", EINVAL);
            return result;
        }
    } else {
        if (bundle(paths::kConfigDir))
            chosen = "canonical";
        else {
            for (auto &origin : roots)
                if (bundle(origin)) {
                    chosen = origin;
                    break;
                }
            if (chosen.empty()) {
                if (anyConfig(paths::kConfigDir))
                    chosen = "canonical";
                else
                    for (auto &origin : roots)
                        if (anyConfig(origin)) {
                            chosen = origin;
                            break;
                        }
            }
            if (chosen.empty())
                chosen = "empty";
        }
        if (result.code || !put(plan, chosen))
            return result;
    }
    std::vector<Item> items;
    std::string stage = cache + "/migration-config", downloadStage = cache + "/migration-downloads";
    const std::string originalConfig = backup + "/config-before";
    if (!completed && chosen != "canonical") {
        const std::string origin = exists(originalConfig) ? originalConfig : paths::kConfigDir;
        std::vector<std::string> names;
        if (!children(origin, names))
            return result;
        for (const auto &name : names) {
            bool auth = false;
            for (auto base : {"google.json", "token.txt", "drive-account.json", "login.disabled"})
                if (name == base || name.rfind(std::string(base) + ".", 0) == 0)
                    auth = true;
            if (!auth && !inventory(origin + "/" + name, stage + "/" + name, items))
                return result;
        }
    }
    for (unsigned i = 0; i < roots.size(); ++i) {
        std::vector<std::string> names;
        if (!children(roots[i], names))
            return result;
        for (auto &name : names) {
            const std::string from = roots[i] + "/" + name,
                              archived = backup + "/origin-" + std::to_string(i) + "/" + name;
            if (configName(name)) {
                std::string to = roots[i] == chosen ? stage + "/" + name : archived;
                // Preferências do atualizador viviam na raiz com espaços, fora do bundle OAuth.
                if (name.rfind("update-settings.json", 0) == 0 && roots[i] == paths::kLegacyAppRoot &&
                    !exists(std::string(paths::kConfigDir) + "/update-settings.json") &&
                    !exists(stage + "/" + name))
                    to = stage + "/" + name;
                if (!inventory(from, to, items))
                    return result;
            } else if (name == "downloads" && roots[i] != root) {
                if (!inventory(from,
                               roots[i] == chosen && !exists(paths::kDownloadDir) ? downloadStage : archived,
                               items))
                    return result;
            } else if (name == "logs" && roots[i] != root) {
                if (!inventory(from, archived, items))
                    return result;
            } else if (name.rfind(".sfm-update-", 0) == 0) {
                if (!inventory(from, archived, items))
                    return result;
            }
        }
    }
    std::map<std::string, size_t> planned;
    std::vector<Item> unique;
    for (auto item : items) {
        auto found = planned.find(item.to);
        if (found != planned.end()) {
            if (unique[found->second].hash == item.hash && unique[found->second].bytes == item.bytes)
                continue;
            item.to = backup + "/conflicts/" + hashText(item.from).substr(0, 16) + "/" + item.hash;
            ++result.conflicts;
        }
        planned[item.to] = unique.size();
        unique.push_back(std::move(item));
    }
    items = std::move(unique);
    std::sort(items.begin(), items.end(), [](const Item &a, const Item &b) { return a.to < b.to; });
    // Staging vinculado ao inventário: fontes alteradas após uma queda não são misturadas
    // com arquivos de uma geração anterior. Todas as gerações ficam preservadas.
    security::Sha256 snapshot;
    for (const auto &item : items)
        if (paths::contained(item.to, stage) || paths::contained(item.to, downloadStage)) {
            const std::string row = item.to + "\n" + item.hash + "\n" + std::to_string(item.bytes) + "\n";
            snapshot.update(reinterpret_cast<const uint8_t *>(row.data()), row.size());
        }
    const std::string generation = snapshot.finish().substr(0, 32), oldStage = stage,
                      oldDownloads = downloadStage;
    stage += "-" + generation;
    downloadStage += "-" + generation;
    for (auto &item : items) {
        if (paths::contained(item.to, oldStage))
            item.to = stage + item.to.substr(oldStage.size());
        else if (paths::contained(item.to, oldDownloads))
            item.to = downloadStage + item.to.substr(oldDownloads.size());
    }
    emit("Verificando acesso e espaço no cartão");
    uint64_t needed = 0;
    for (const auto &item : items) {
        std::string target = item.to, hash;
        uint64_t bytes = 0;
        if (exists(target)) {
            if (!digest(target, hash, bytes))
                return result;
            if (hash == item.hash && bytes == item.bytes)
                continue;
            target = backup + "/conflicts/" + hashText(item.from).substr(0, 16) + "/" + item.hash;
            if (exists(target))
                continue;
        }
        uint64_t reserve = item.bytes;
        struct stat temp {};
        if (lstat((target + ".sfm-migrating-" + item.hash).c_str(), &temp) == 0 && S_ISREG(temp.st_mode) &&
            temp.st_size >= 0 && uint64_t(temp.st_size) <= reserve)
            reserve -= uint64_t(temp.st_size);
        if (UINT64_MAX - needed < reserve) {
            fail("espaco-inventario", EOVERFLOW);
            return result;
        }
        needed += reserve;
    }
    struct statvfs v {};
    if (!step("espaco") || statvfs(root.c_str(), &v) != 0) {
        if (!result.code)
            fail("espaco", errno);
        return result;
    }
    uint64_t unit = v.f_frsize ? v.f_frsize : v.f_bsize,
             free =
                 unit && uint64_t(v.f_bavail) > UINT64_MAX / unit ? UINT64_MAX : uint64_t(v.f_bavail) * unit;
    if (needed > free || free - needed < (1u << 20)) {
        fail("espaco", ENOSPC);
        return result;
    }
    std::string report = "SFM_MIGRATION_INVENTORY_1\nOrigem ativa: " + chosen +
                         "\nPolítica: originais preservados; bundle OAuth único; conflitos em backups.\n";
    for (const auto &item : items) {
        auto escaped = [](std::string text) {
            for (char &c : text)
                if (c == '\n' || c == '\r' || c == '\t')
                    c = '?';
            return text;
        };
        report += std::to_string(item.bytes) + "\t" + item.hash + "\t" + escaped(item.from) + "\t" +
                  escaped(item.to) + "\n";
    }
    const std::string inventoryPath = backup + "/inventario-" + hashText(report) + ".txt";
    if (!exists(inventoryPath) && !put(inventoryPath, report))
        return result;
    emit("Copiando e conferindo arquivos", 0, items.size());
    for (auto &item : items) {
        if (!copy(item))
            return result;
        emit("Copiando e conferindo arquivos", phase.completed + 1, items.size());
    }
    emit("Conferindo novamente os originais", 0, items.size());
    for (const auto &item : items) {
        std::string hash;
        uint64_t bytes;
        if (!digest(item.from, hash, bytes) || hash != item.hash || bytes != item.bytes) {
            fail("inventario-mudou", ESTALE, item.from);
            return result;
        }
        emit("Conferindo novamente os originais", phase.completed + 1, items.size());
    }
    emit("Ativando a organização verificada");
    if (!step("antes-ativar"))
        return result;
    if (!completed && exists(stage)) {
        if (chosen != "canonical") {
            bool alreadyActive = exists(paths::kConfigDir);
            for (const auto &item : items)
                if (paths::contained(item.to, stage)) {
                    const std::string target = std::string(paths::kConfigDir) + item.to.substr(stage.size());
                    std::string hash;
                    uint64_t bytes = 0;
                    if (!exists(target)) {
                        alreadyActive = false;
                        continue;
                    }
                    if (!digest(target, hash, bytes))
                        return result;
                    if (hash != item.hash || bytes != item.bytes)
                        alreadyActive = false;
                }
            if (!alreadyActive) {
                if (exists(paths::kConfigDir)) {
                    if (exists(originalConfig) || bundle(paths::kConfigDir)) {
                        fail("config-alterada-preservada", ESTALE);
                        return result;
                    }
                    if (rename(paths::kConfigDir, originalConfig.c_str()) != 0) {
                        fail("reservar-config-anterior", errno);
                        return result;
                    }
                    if (!step("config-reservada"))
                        return result;
                }
                if (rename(stage.c_str(), paths::kConfigDir) != 0) {
                    const int code = errno;
                    if (!exists(paths::kConfigDir) && exists(originalConfig))
                        rename(originalConfig.c_str(), paths::kConfigDir);
                    fail("ativar-config", code);
                    return result;
                }
                if (!step("config-publicada"))
                    return result;
            }
        } else {
            // Só preferências independentes: nunca acrescentar credenciais de outra origem.
            std::vector<Item> remaining;
            if (!inventory(stage, paths::kConfigDir, remaining))
                return result;
            for (auto &item : remaining)
                if (!copy(item))
                    return result;
        }
    }
    if (!directory(paths::kConfigDir))
        return result;
    const std::string downloads = downloadStage;
    if (!completed && exists(downloads) && !exists(paths::kDownloadDir) &&
        rename(downloads.c_str(), paths::kDownloadDir) != 0) {
        fail("ativar-downloads", errno);
        return result;
    }
    if (!step("concluir"))
        return result;
    if (!exists(done) && !put(done, "SFM_MIGRATION_1\n"))
        return result;
    result.ready = true;
    emit("Migração concluída", 1, 1);
    result.stage = "concluida";
    sfm_diag::event(sfm_diag::Level::Info, "MIGRACAO", result.stage, 0,
                    "Originais preservados; copiados=" + std::to_string(result.copied) + " iguais=" +
                        std::to_string(result.identical) + " conflitos=" + std::to_string(result.conflicts),
                    "politica=" + chosen);
    return result;
}
#ifdef HOST_TEST
void testFault(const std::string &stage, int code, bool crash) {
    if (stage == "escrita-parcial") {
        writeLimit = 7;
        return;
    }
    fault = stage;
    faultCode = code;
    crashFault = crash;
}
#endif
} // namespace sfm::migration
