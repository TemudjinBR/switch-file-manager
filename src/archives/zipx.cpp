#include "zipx.h"
#include "security/paths.h"
#include "storage/filesystem.h"
#include "sfm_diag.h"
#define MINIZ_NO_ZLIB_COMPATIBLE_NAMES
#include "miniz.h"

#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <cerrno>
#include <fcntl.h>
#include <limits>
#include <unistd.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

namespace zx {

static std::string g_err;
std::string lastError() { return g_err; }

static bool isDirPath(const std::string& p) {
    struct stat st;
    return stat(p.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
}

static std::string joinPath(const std::string& a, const std::string& b) {
    if (!a.empty() && a.back() == '/') return a + b;
    return a + "/" + b;
}

static std::string baseOf(std::string p) {
    while (p.size() > 1 && p.back() == '/') p.pop_back();
    size_t i = p.find_last_of('/');
    return i == std::string::npos ? p : p.substr(i + 1);
}

using sfm::security::safeComponents;

static bool diskError(const std::string& stage, const std::string& path, int code) {
    // errno só no log; ao usuário, linguagem simples.
    sfm_diag::event(sfm_diag::Level::Error, "ZIP", stage, code, path);
    g_err = "Falha no cartão ao " + stage + " em " + path + ". Detalhes no log.";
    return false;
}

// Grava em "<nome>.sfm-part" e só dá o nome final no fim. Cancelado ou com
// erro, o parcial (nome exclusivo, criado por nós com O_EXCL) é apagado sem
// depender da identidade do arquivo, que o fsdev do Switch não informa.
static std::string partOf(const std::string& path) { return path + ".sfm-part"; }
// Abre o parcial com O_EXCL. Se sobrou um de uma queda de energia, usa o
// próximo nome livre (nome.2.sfm-part, ...) em vez de recusar para sempre.
static int openPart(const std::string& path, std::string& part) {
    part = partOf(path);
    int fd = open(part.c_str(), O_WRONLY | O_CREAT | O_EXCL, 0600);
    for (int n = 2; fd < 0 && errno == EEXIST && n < 50; ++n) {
        part = path + "." + std::to_string(n) + ".sfm-part";
        fd = open(part.c_str(), O_WRONLY | O_CREAT | O_EXCL, 0600);
    }
    return fd;
}
static bool isOwnPart(const std::string& fsPath, const std::string& zipPath) {
    static const std::string suffix = ".sfm-part";
    return fsPath.size() > zipPath.size() + suffix.size() - 1 && fsPath.compare(0, zipPath.size(), zipPath) == 0 &&
           fsPath.compare(fsPath.size() - suffix.size(), suffix.size(), suffix) == 0;
}
static void dropPart(const std::string& part) {
    if (remove(part.c_str()) != 0 && errno != ENOENT) g_err += " Parcial não removido: " + part;
}
static bool publishPart(const std::string& part, const std::string& path) {
    struct stat current;
    if (lstat(path.c_str(), &current) == 0) {
        // Outro programa (ex.: FTP) criou o destino durante a operação: é dele.
        dropPart(part);
        g_err = "O destino apareceu durante a operação e foi preservado: " + path;
        return false;
    }
    if (rename(part.c_str(), path.c_str()) != 0) {
        const int code = errno;
        dropPart(part);
        return diskError("dar o nome final", path, code);
    }
    return true;
}

static bool mkdirs(const std::string& p) {
    size_t start = p.find(":/");
    start = start == std::string::npos ? 1 : start + 2;
    for (size_t i = start; i <= p.size(); i++) {
        if (i == p.size() || p[i] == '/') {
            std::string sub = p.substr(0, i);
            if (sub.empty() || mkdir(sub.c_str(), 0777) == 0) continue;
            const int code = errno;
            struct stat st;
            if (code != EEXIST || lstat(sub.c_str(), &st) != 0 || !S_ISDIR(st.st_mode))
                return diskError("criar pasta", sub, code);
        }
    }
    return true;
}

bool inspect(const std::string& zipPath, Info& out) {
    mz_zip_archive z;
    memset(&z, 0, sizeof z);
    if (!mz_zip_reader_init_file(&z, zipPath.c_str(), 0)) {
        g_err = "Não foi possível abrir o ZIP (arquivo inválido ou corrompido).";
        return false;
    }
    out = Info();
    mz_uint n = mz_zip_reader_get_num_files(&z);
    for (mz_uint i = 0; i < n; i++) {
        mz_zip_archive_file_stat st;
        if (!mz_zip_reader_file_stat(&z, i, &st)) continue;
        if (st.m_is_directory) { out.dirs++; continue; }
        out.files++;
        out.totalBytes += st.m_uncomp_size;
        if (st.m_uncomp_size > out.maxFileBytes) out.maxFileBytes = st.m_uncomp_size;
        if (st.m_is_encrypted) out.encrypted = true;
    }
    mz_zip_reader_end(&z);
    return true;
}

bool extract(const std::string& zipPath, const std::string& destDir, Progress* pr, int& skipped, bool* createdDestination) {
    skipped = 0;
    g_err.clear();
    if (createdDestination) *createdDestination = false;
    mz_zip_archive z;
    memset(&z, 0, sizeof z);
    if (!mz_zip_reader_init_file(&z, zipPath.c_str(), 0)) {
        g_err = "Não foi possível abrir o ZIP (arquivo inválido ou corrompido).";
        return false;
    }
    // A UI escolhe um nome novo. Somente mkdir exclusivo concede posse para limpeza.
    const auto slash = destDir.find_last_of('/');
    if (slash != std::string::npos && !mkdirs(destDir.substr(0, slash + 1))) {
        mz_zip_reader_end(&z);
        return false;
    }
    if (mkdir(destDir.c_str(), 0777) != 0) {
        const int code = errno;
        mz_zip_reader_end(&z);
        return diskError("criar destino novo", destDir, code);
    }
    if (createdDestination) *createdDestination = true;
    const size_t BS = 1024 * 1024;
    char* buf = (char*)malloc(BS);
    if (!buf) { mz_zip_reader_end(&z); g_err = "Memória insuficiente."; return false; }

    bool ok = true;
    mz_uint n = mz_zip_reader_get_num_files(&z);
    for (mz_uint i = 0; i < n && ok; i++) {
        mz_zip_archive_file_stat st;
        if (!mz_zip_reader_file_stat(&z, i, &st)) { skipped++; continue; }
        std::vector<std::string> comps;
        if (!safeComponents(st.m_filename, comps)) { skipped++; continue; }
        std::string path = destDir;
        for (auto& c : comps) path = joinPath(path, c);

        if (st.m_is_directory) { ok = mkdirs(path); continue; }
        if (st.m_is_encrypted || !st.m_is_supported || (st.m_method != 0 && st.m_method != MZ_DEFLATED)) { skipped++; continue; }
        // Arquivo descompactado >4 GiB: a UI já avisou e o usuário decidiu
        // (seguro em exFAT, risco em FAT32). Falha de gravação limpa o parcial.

        std::string parent = path.substr(0, path.find_last_of('/'));
        if (!mkdirs(parent)) { ok = false; break; }
        // Inclui colisões causadas pela sanitização dos nomes do arquivo ZIP.
        struct stat existing;
        if (lstat(path.c_str(), &existing) == 0) { diskError("criar arquivo extraído", path, EEXIST); ok = false; break; }
        std::string part;
        int fd = openPart(path, part);
        if (fd < 0) { diskError("criar arquivo extraído", part, errno); ok = false; break; }
        FILE* f = fdopen(fd, "wb");
        if (!f) {
            const int code = errno;
            close(fd);
            diskError("abrir arquivo extraído", path, code);
            dropPart(part);
            ok = false; break;
        }
        mz_zip_reader_extract_iter_state* it = mz_zip_reader_extract_iter_new(&z, i, 0);
        if (!it) {
            fclose(f);
            g_err = "Falha ao preparar a leitura do item ZIP: " + comps.back();
            dropPart(part);
            ok = false; break;
        }
        bool fileOk = true;
        uint64_t written = 0;
        for (;;) {
            size_t got = mz_zip_reader_extract_iter_read(it, buf, BS);
            if (got == 0) break;
            written += got;
            if (fwrite(buf, 1, got, f) != got) {
                g_err = "Falha ao gravar (cartão cheio, ou limite de 4 GB por arquivo no formato FAT32).";
                fileOk = false;
                break;
            }
            if (pr && !pr->tick(got, comps.back().c_str())) { g_err = "Cancelado."; fileOk = false; ok = false; break; }
        }
        bool crcOk = mz_zip_reader_extract_iter_free(it);   // confere o CRC ao terminar
        if (fflush(f) != 0) { g_err = "Falha ao descarregar os dados extraídos no cartão."; fileOk = false; }
        if (fileOk && fsync(fileno(f)) != 0) { g_err = "Falha ao sincronizar o arquivo extraído no cartão."; fileOk = false; }
        if (fclose(f) != 0) { g_err = "Falha ao fechar o arquivo extraído."; fileOk = false; }
        if (fileOk && !crcOk) { g_err = "O arquivo \"" + comps.back() + "\" está corrompido dentro do ZIP."; fileOk = false; }
        if (fileOk && written != st.m_uncomp_size) { g_err = "Tamanho final diferente do esperado em \"" + comps.back() + "\"; parcial removido."; fileOk = false; }
        if (!fileOk) {
            dropPart(part);
            ok = false;
        } else if (!publishPart(part, path)) {
            ok = false;
            break;
        }
    }
    free(buf);
    mz_zip_reader_end(&z);
    return ok;
}

struct ReadCtx {
    FILE* f;
    Progress* pr;
    const char* name;
    bool cancelled;
    uint64_t reached;  // maior posição do arquivo que foi lida
};

static size_t readCb(void* opaque, mz_uint64 ofs, void* b, size_t n) {
    ReadCtx* c = (ReadCtx*)opaque;
    if (fseeko(c->f, (off_t)ofs, SEEK_SET) != 0) return 0;
    size_t got = fread(b, 1, n, c->f);
    if (ofs + got > c->reached) c->reached = ofs + got;
    if (got > 0 && c->pr && !c->pr->tick(got, c->name)) { c->cancelled = true; return 0; }
    return got;
}

static bool listDir(const std::string& d, std::vector<std::string>& names) {
    if (!sfm::storage::readDirectory(d, names, g_err)) return false;
    std::sort(names.begin(), names.end());
    return true;
}

static bool treeBytes(const std::string& p, uint64_t& total) {
    struct stat st;
    if (stat(p.c_str(), &st) != 0) return diskError("ler origem", p, errno);
    if (!S_ISDIR(st.st_mode)) {
        if (st.st_size < 0 || uint64_t(st.st_size) > std::numeric_limits<uint64_t>::max() - total)
            return diskError("tamanho inválido", p, EOVERFLOW);
        total += uint64_t(st.st_size);
        return true;
    }
    std::vector<std::string> names;
    if (!listDir(p, names)) return false;
    for (const auto& n : names) if (!treeBytes(joinPath(p, n), total)) return false;
    return true;
}

static bool addTree(mz_zip_archive* z, const std::string& fsPath, const std::string& arcPath, int level, Progress* pr, const std::string& zipPath) {
    if (fsPath == zipPath || isOwnPart(fsPath, zipPath)) return true;  // não coloca o próprio zip dentro dele
    if (isDirPath(fsPath)) {
        std::string dirName = arcPath + "/";
        if (!mz_zip_writer_add_mem(z, dirName.c_str(), nullptr, 0, 0)) { g_err = "Falha ao registrar a pasta no ZIP."; return false; }
        std::vector<std::string> names;
        if (!listDir(fsPath, names)) return false;
        for (auto& n : names)
            if (!addTree(z, joinPath(fsPath, n), arcPath + "/" + n, level, pr, zipPath)) return false;
        return true;
    }
    FILE* f = fopen(fsPath.c_str(), "rb");
    if (!f) { g_err = "Não foi possível abrir: " + baseOf(fsPath); return false; }
    if (fseeko(f, 0, SEEK_END) != 0) {
        const int code = errno; fclose(f); return diskError("medir origem", fsPath, code);
    }
    const off_t end = ftello(f);
    if (end < 0 || fseeko(f, 0, SEEK_SET) != 0) {
        const int code = errno; fclose(f); return diskError("reposicionar origem", fsPath, code);
    }
    uint64_t size = uint64_t(end);
    ReadCtx ctx;
    ctx.f = f;
    ctx.pr = pr;
    std::string nm = baseOf(fsPath);
    ctx.name = nm.c_str();
    ctx.cancelled = false;
    ctx.reached = 0;
    mz_bool r = mz_zip_writer_add_read_buf_callback(z, arcPath.c_str(), readCb, &ctx, size, nullptr, nullptr, 0, (mz_uint)level,
                                                    nullptr, 0, nullptr, 0);
    const bool readOk = !ferror(f);
    const int closed = fclose(f);
    if (!readOk || closed != 0) return diskError("finalizar leitura", fsPath, errno ? errno : EIO);
    if (ctx.cancelled) { g_err = "Cancelado."; return false; }
    if (!r || ctx.reached != size) {
        g_err = "Falha ao compactar: " + nm;
        return false;
    }
    return true;
}

bool compress(const std::vector<std::string>& paths, const std::string& zipPath, int level, Progress* pr) {
    g_err.clear();
    uint64_t total = 0;
    for (const auto& p : paths) if (!treeBytes(p, total)) return false;
    mz_uint flags = total > 0xF0000000ull ? MZ_ZIP_FLAG_WRITE_ZIP64 : 0;

    mz_zip_archive z;
    memset(&z, 0, sizeof z);
    // Abrir exclusivamente evita truncar um ZIP que apareceu após uniqueName().
    struct stat existing;
    if (lstat(zipPath.c_str(), &existing) == 0) return diskError("criar ZIP novo", zipPath, EEXIST);
    std::string part;
    int fd = openPart(zipPath, part);
    if (fd < 0) return diskError("criar ZIP novo", part, errno);
    FILE* output = fdopen(fd, "wb");
    if (!output) {
        const int code = errno; close(fd);
        diskError("abrir ZIP novo", zipPath, code);
        dropPart(part);
        return false;
    }
    if (!mz_zip_writer_init_cfile(&z, output, flags)) {
        fclose(output);
        g_err = "Não foi possível preparar o arquivo ZIP.";
        dropPart(part);
        return false;
    }
    bool ok = true;
    for (auto& p : paths) {
        if (!addTree(&z, p, baseOf(p), level, pr, zipPath)) { ok = false; break; }
    }
    if (ok && !mz_zip_writer_finalize_archive(&z)) { g_err = "Falha ao finalizar o ZIP."; ok = false; }
    if (!mz_zip_writer_end(&z)) { g_err = "Falha ao encerrar o ZIP."; ok = false; }
    // CFILE não fecha o stream: conferir erros tardios de flush/close explicitamente.
    if (fflush(output) != 0) { diskError("descarregar ZIP", zipPath, errno); ok = false; }
    if (fclose(output) != 0) { diskError("fechar ZIP", zipPath, errno); ok = false; }
    if (!ok) { dropPart(part); return false; }
    return publishPart(part, zipPath);
}

}  // namespace zx
