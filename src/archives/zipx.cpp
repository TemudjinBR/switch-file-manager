#include "zipx.h"
#include "security/paths.h"
#include "storage/filesystem.h"
#include "sfm_diag.h"
#define MINIZ_NO_ZLIB_COMPATIBLE_NAMES
#include "miniz.h"
extern "C" {
#include "Aes.h"
#include "Sha1.h"
}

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

// Apaga chaves e senhas de um jeito que o compilador não pode pular.
static inline void wipeSecret(void* p, size_t n) {
    volatile unsigned char* b = static_cast<volatile unsigned char*>(p);
    while (n--) *b++ = 0;
}

namespace zx {

static std::string g_err;
static bool g_wrongPassword = false;
std::string lastError() { return g_err; }
bool lastWrongPassword() { return g_wrongPassword; }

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

// ---------------------------------------------------------------- ZIP com senha
// ZipCrypto (o "clássico", fraco) e AES do WinZip (AE-1/AE-2, 128/192/256 bits).
// AES e SHA-1 vêm do LZMA SDK (domínio público), o mesmo código do 7-Zip.

namespace {

uint32_t crcByte(uint32_t crc, uint8_t b) {
    static uint32_t table[256];
    static bool ready = false;
    if (!ready) {
        for (uint32_t i = 0; i < 256; ++i) {
            uint32_t c = i;
            for (int k = 0; k < 8; ++k) c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
            table[i] = c;
        }
        ready = true;
    }
    return table[(crc ^ b) & 0xFF] ^ (crc >> 8);
}

struct ZipCrypto {
    uint32_t k0 = 305419896, k1 = 591751049, k2 = 878082192;
    explicit ZipCrypto(const std::string& password) { for (unsigned char c : password) update(c); }
    ~ZipCrypto() { wipeSecret(&k0, sizeof k0); wipeSecret(&k1, sizeof k1); wipeSecret(&k2, sizeof k2); }
    void update(uint8_t c) {
        k0 = crcByte(k0, c);
        k1 = (k1 + (k0 & 0xFF)) * 134775813u + 1;
        k2 = crcByte(k2, uint8_t(k1 >> 24));
    }
    void decrypt(uint8_t* data, size_t n) {
        for (size_t i = 0; i < n; ++i) {
            const uint32_t t = (k2 | 2) & 0xFFFF;  // 32 bits: t*(t^1) não cabe em int
            data[i] = uint8_t(data[i] ^ uint8_t((t * (t ^ 1)) >> 8));
            update(data[i]);
        }
    }
};

void cryptoInit() {
    static bool done = false;
    if (done) return;
    AesGenTables();
    Sha1Prepare();
    done = true;
}

struct Hmac {
    CSha1 inner, outer;
    Hmac(const uint8_t* key, size_t keyLen) {
        uint8_t k[64] = {0};
        if (keyLen > 64) {
            CSha1 h; Sha1_Init(&h); Sha1_Update(&h, key, keyLen); Sha1_Final(&h, k);
        } else memcpy(k, key, keyLen);
        uint8_t pad[64];
        for (int i = 0; i < 64; ++i) pad[i] = k[i] ^ 0x36;
        Sha1_Init(&inner); Sha1_Update(&inner, pad, 64);
        for (int i = 0; i < 64; ++i) pad[i] = k[i] ^ 0x5C;
        Sha1_Init(&outer); Sha1_Update(&outer, pad, 64);
        wipeSecret(k, sizeof k);
        wipeSecret(pad, sizeof pad);
    }
    ~Hmac() { wipeSecret(&inner, sizeof inner); wipeSecret(&outer, sizeof outer); }
    void update(const uint8_t* d, size_t n) { Sha1_Update(&inner, d, n); }
    void final(uint8_t out[20]) {
        uint8_t h[20];
        Sha1_Final(&inner, h);
        Sha1_Update(&outer, h, 20);
        Sha1_Final(&outer, out);
        wipeSecret(h, sizeof h);
    }
};

// PBKDF2-HMAC-SHA1, como o WinZip AES pede (1000 rodadas).
void pbkdf2(const std::string& password, const uint8_t* salt, size_t saltLen, uint8_t* out, size_t outLen) {
    const auto* pw = reinterpret_cast<const uint8_t*>(password.data());
    for (uint32_t block = 1, done = 0; done < outLen; ++block) {
        uint8_t u[20], t[20], be[4] = {uint8_t(block >> 24), uint8_t(block >> 16), uint8_t(block >> 8), uint8_t(block)};
        Hmac h(pw, password.size());
        h.update(salt, saltLen);
        h.update(be, 4);
        h.final(u);
        memcpy(t, u, 20);
        for (int r = 1; r < 1000; ++r) {
            Hmac h2(pw, password.size());
            h2.update(u, 20);
            h2.final(u);
            for (int i = 0; i < 20; ++i) t[i] ^= u[i];
        }
        const size_t n = std::min<size_t>(20, outLen - done);
        memcpy(out + done, t, n);
        done += uint32_t(n);
        wipeSecret(u, sizeof u);
        wipeSecret(t, sizeof t);
    }
}

uint16_t rd16(const uint8_t* p) { return uint16_t(p[0] | (p[1] << 8)); }
uint32_t rd32(const uint8_t* p) { return uint32_t(p[0]) | (uint32_t(p[1]) << 8) | (uint32_t(p[2]) << 16) | (uint32_t(p[3]) << 24); }

// O que o cabeçalho local diz sobre um item protegido.
struct Protected {
    uint64_t dataStart = 0;   // primeiro byte dos dados (depois do cabeçalho local)
    uint16_t flags = 0, method = 0, modTime = 0;
    uint32_t crc = 0;
    bool aes = false;
    unsigned aesVersion = 0, aesStrength = 0;
    uint16_t realMethod = 0;  // método de compressão por baixo do AES
};

bool readProtected(FILE* f, const mz_zip_archive_file_stat& st, Protected& out) {
    uint8_t h[30];
    if (fseeko(f, off_t(st.m_local_header_ofs), SEEK_SET) != 0 || fread(h, 1, 30, f) != 30 || rd32(h) != 0x04034b50)
        return false;
    out.flags = rd16(h + 6);
    out.method = rd16(h + 8);
    out.modTime = rd16(h + 10);
    out.crc = uint32_t(st.m_crc32);
    const uint16_t nameLen = rd16(h + 26), extraLen = rd16(h + 28);
    out.dataStart = st.m_local_header_ofs + 30 + nameLen + extraLen;
    out.realMethod = out.method;
    if (out.method == 99) {
        std::vector<uint8_t> extra(extraLen);
        if (fseeko(f, off_t(st.m_local_header_ofs + 30 + nameLen), SEEK_SET) != 0 ||
            fread(extra.data(), 1, extra.size(), f) != extra.size())
            return false;
        for (size_t at = 0; at + 4 <= extra.size();) {
            const uint16_t id = rd16(&extra[at]), size = rd16(&extra[at + 2]);
            if (at + 4 + size > extra.size()) break;
            if (id == 0x9901 && size >= 7) {
                out.aes = true;
                out.aesVersion = rd16(&extra[at + 4]);
                out.aesStrength = extra[at + 8];
                out.realMethod = rd16(&extra[at + 9]);
            }
            at += 4 + size;
        }
        if (!out.aes || out.aesStrength < 1 || out.aesStrength > 3) return false;
    }
    return true;
}

// Inflate em fluxo (Deflate) com o dicionário circular de 32 KiB do miniz.
struct Inflater {
    tinfl_decompressor state;
    std::vector<uint8_t> dict;
    size_t dictOfs = 0;
    bool done = false;
    Inflater() : dict(TINFL_LZ_DICT_SIZE) { tinfl_init(&state); }
    template <class Sink> bool feed(const uint8_t* in, size_t inLen, bool last, Sink&& sink) {
        for (;;) {
            if (done) return inLen == 0 || true;
            size_t inBytes = inLen, outBytes = dict.size() - dictOfs;
            const tinfl_status st = tinfl_decompress(&state, in, &inBytes, dict.data(), dict.data() + dictOfs, &outBytes,
                                                     last ? 0 : TINFL_FLAG_HAS_MORE_INPUT);
            in += inBytes;
            inLen -= inBytes;
            if (outBytes && !sink(dict.data() + dictOfs, outBytes)) return false;
            dictOfs = (dictOfs + outBytes) & (dict.size() - 1);
            if (st == TINFL_STATUS_DONE) { done = true; return true; }
            if (st < 0) return false;
            if (st == TINFL_STATUS_NEEDS_MORE_INPUT) return !last;  // pede mais; no fim é erro
            // TINFL_STATUS_HAS_MORE_OUTPUT: continua esvaziando
        }
    }
};

}  // namespace

// Confere a senha no primeiro item protegido sem extrair nada:
// ZipCrypto pelo byte de verificação; AES pelos 2 bytes de verificação.
// 1 = confere, 0 = não confere, -1 = não deu para conferir.
int checkPassword(const std::string& zipPath, const std::string& password) {
    cryptoInit();
    mz_zip_archive z;
    memset(&z, 0, sizeof z);
    if (!mz_zip_reader_init_file(&z, zipPath.c_str(), 0)) return -1;
    FILE* f = fopen(zipPath.c_str(), "rb");
    // Confere até 3 itens: no ZipCrypto o byte de conferência acerta por acaso
    // 1 vez em 256; com 3 itens, 1 em 16 milhões.
    int result = -1, checked = 0;
    const mz_uint n = mz_zip_reader_get_num_files(&z);
    for (mz_uint i = 0; f && i < n && result != 0 && checked < 3; i++) {
        mz_zip_archive_file_stat st;
        if (!mz_zip_reader_file_stat(&z, i, &st) || st.m_is_directory || !st.m_is_encrypted) continue;
        Protected pr;
        if (!readProtected(f, st, pr)) continue;
        if (pr.aes) {
            const size_t keyLen = 8 + 8 * pr.aesStrength, saltLen = keyLen / 2;
            std::vector<uint8_t> head(saltLen + 2), keys(2 * keyLen + 2);
            if (fseeko(f, off_t(pr.dataStart), SEEK_SET) != 0 || fread(head.data(), 1, head.size(), f) != head.size()) continue;
            pbkdf2(password, head.data(), saltLen, keys.data(), keys.size());
            result = memcmp(keys.data() + 2 * keyLen, head.data() + saltLen, 2) == 0 ? 1 : 0;
            wipeSecret(keys.data(), keys.size());
            ++checked;
        } else {
            uint8_t head[12];
            if (fseeko(f, off_t(pr.dataStart), SEEK_SET) != 0 || fread(head, 1, 12, f) != 12) continue;
            ZipCrypto zc(password);
            zc.decrypt(head, 12);
            const uint8_t expect = (pr.flags & 8) ? uint8_t(pr.modTime >> 8) : uint8_t(pr.crc >> 24);
            result = head[11] == expect ? 1 : 0;
            ++checked;
        }
    }
    if (f) fclose(f);
    mz_zip_reader_end(&z);
    return result;
}

// Extrai um item protegido para out. Devolve false com g_err preenchido.
static bool extractProtected(FILE* zipFile, const mz_zip_archive_file_stat& st, const std::string& password, FILE* out,
                             char* buf, size_t bufSize, Progress* pr, const std::string& name, uint64_t& written, bool& cancelled) {
    cryptoInit();
    Protected info;
    if (!readProtected(zipFile, st, info)) { g_err = "Cabeçalho do item protegido inválido: " + name; return false; }
    if (info.realMethod != 0 && info.realMethod != MZ_DEFLATED) { g_err = "Método de compressão não suportado em " + name + "."; return false; }
    if (info.flags & 0x40) { g_err = "Criptografia forte da PKWARE não é suportada (" + name + ")."; return false; }
    if (fseeko(zipFile, off_t(info.dataStart), SEEK_SET) != 0) { g_err = "Falha ao ler o ZIP."; return false; }
    uint64_t left = st.m_comp_size;
    uint32_t crc = MZ_CRC32_INIT;
    written = 0;
    Inflater inflater;
    auto sink = [&](const uint8_t* d, size_t n) {
        crc = uint32_t(mz_crc32(crc, d, n));
        written += n;
        // Dados (ou senha) errados podem descompactar sem fim: para antes de encher o cartão.
        if (written > st.m_uncomp_size) { g_err = "Tamanho maior que o anunciado em \"" + name + "\"; parcial removido."; return false; }
        if (fwrite(d, 1, n, out) != n) { g_err = "Falha ao gravar (cartão cheio, ou limite de 4 GB por arquivo no formato FAT32)."; return false; }
        if (pr && !pr->tick(n, name.c_str())) { cancelled = true; g_err = "Cancelado."; return false; }
        return true;
    };
    auto deliver = [&](const uint8_t* d, size_t n, bool last) {
        if (info.realMethod == 0) return n == 0 || sink(d, n);
        if (!inflater.feed(d, n, last, sink)) {
            if (g_err.empty()) g_err = "Dados danificados em " + name + " (ou senha incorreta).";
            return false;
        }
        return true;
    };
    auto readExact = [&](uint8_t* d, size_t n) { return fread(d, 1, n, zipFile) == n; };

    if (info.aes) {
        const size_t keyLen = 8 + 8 * info.aesStrength, saltLen = keyLen / 2;
        if (left < saltLen + 2 + 10) { g_err = "Item protegido cortado: " + name; return false; }
        std::vector<uint8_t> head(saltLen + 2), keys(2 * keyLen + 2);
        if (!readExact(head.data(), head.size())) { g_err = "Falha ao ler o ZIP."; return false; }
        pbkdf2(password, head.data(), saltLen, keys.data(), keys.size());
        if (memcmp(keys.data() + 2 * keyLen, head.data() + saltLen, 2) != 0) {
            g_wrongPassword = true;
            g_err = "Senha incorreta.";
            return false;
        }
        alignas(16) UInt32 aesMem[AES_NUM_IVMRK_WORDS + 4];
        UInt32* ivAes = aesMem;
        while (reinterpret_cast<uintptr_t>(ivAes) & 15) ++ivAes;
        uint8_t zero[16] = {0};
        AesCbc_Init(ivAes, zero);  // contador começa em 0; o CTR do 7-Zip soma 1 antes de usar
        Aes_SetKey_Enc(ivAes + 4, keys.data(), unsigned(keyLen));
        Hmac mac(keys.data() + keyLen, keyLen);
        wipeSecret(keys.data(), keys.size());
        uint64_t cipher = left - saltLen - 2 - 10;
        const size_t chunk = bufSize & ~size_t(15);
        bool ok = true;
        while (cipher > 0 && ok) {
            const size_t n = size_t(std::min<uint64_t>(chunk, cipher));
            auto* d = reinterpret_cast<uint8_t*>(buf);
            if (!readExact(d, n)) { g_err = "Falha ao ler o ZIP."; ok = false; break; }
            mac.update(d, n);
            const size_t blocks = n / 16, tail = n % 16;
            if (blocks) g_AesCtr_Code(ivAes, d, blocks);
            if (tail) {  // só no último pedaço
                uint8_t t[16] = {0};
                memcpy(t, d + blocks * 16, tail);
                g_AesCtr_Code(ivAes, t, 1);
                memcpy(d + blocks * 16, t, tail);
            }
            cipher -= n;
            ok = deliver(d, n, cipher == 0);
        }
        wipeSecret(aesMem, sizeof aesMem);
        if (!ok) return false;
        uint8_t stored[10], digest[20];
        if (!readExact(stored, 10)) { g_err = "Falha ao ler o ZIP."; return false; }
        mac.final(digest);
        if (memcmp(stored, digest, 10) != 0) { g_err = "O arquivo \"" + name + "\" não passou na conferência: senha errada ou dados danificados."; return false; }
        if (info.aesVersion == 1 && crc != st.m_crc32) { g_err = "O arquivo \"" + name + "\" está corrompido dentro do ZIP."; return false; }
    } else {
        if (left < 12) { g_err = "Item protegido cortado: " + name; return false; }
        uint8_t head[12];
        if (!readExact(head, 12)) { g_err = "Falha ao ler o ZIP."; return false; }
        ZipCrypto zc(password);
        zc.decrypt(head, 12);
        const uint8_t expect = (info.flags & 8) ? uint8_t(info.modTime >> 8) : uint8_t(info.crc >> 24);
        if (head[11] != expect) { g_wrongPassword = true; g_err = "Senha incorreta."; return false; }
        left -= 12;
        while (left > 0) {
            const size_t n = size_t(std::min<uint64_t>(bufSize, left));
            auto* d = reinterpret_cast<uint8_t*>(buf);
            if (!readExact(d, n)) { g_err = "Falha ao ler o ZIP."; return false; }
            zc.decrypt(d, n);
            left -= n;
            if (!deliver(d, n, left == 0)) return false;
        }
        if (crc != st.m_crc32) {
            // O byte de conferência acerta por acaso 1 vez em 256: CRC errado aqui é senha errada.
            g_wrongPassword = true;
            g_err = "Senha incorreta (ou o arquivo \"" + name + "\" está danificado).";
            return false;
        }
    }
    if (info.realMethod != 0 && !inflater.done) { g_err = "Dados danificados em " + name + "."; return false; }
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

bool extract(const std::string& zipPath, const std::string& destDir, Progress* pr, int& skipped, bool* createdDestination,
             const std::string& password) {
    skipped = 0;
    g_err.clear();
    g_wrongPassword = false;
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
    FILE* zipFile = nullptr;  // aberto só se houver item com senha
    mz_uint n = mz_zip_reader_get_num_files(&z);
    for (mz_uint i = 0; i < n && ok; i++) {
        mz_zip_archive_file_stat st;
        if (!mz_zip_reader_file_stat(&z, i, &st)) { skipped++; continue; }
        std::vector<std::string> comps;
        if (!safeComponents(st.m_filename, comps)) { skipped++; continue; }
        std::string path = destDir;
        for (auto& c : comps) path = joinPath(path, c);

        if (st.m_is_directory) { ok = mkdirs(path); continue; }
        const bool protectedItem = st.m_is_encrypted && !password.empty();
        if (!protectedItem && (st.m_is_encrypted || !st.m_is_supported || (st.m_method != 0 && st.m_method != MZ_DEFLATED))) { skipped++; continue; }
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
        bool fileOk = true;
        uint64_t written = 0;
        if (protectedItem) {
            // Item com senha: miniz não decifra; lemos os bytes crus e deciframos aqui.
            if (!zipFile) zipFile = fopen(zipPath.c_str(), "rb");
            bool cancelled = false;
            fileOk = zipFile && extractProtected(zipFile, st, password, f, buf, BS, pr, comps.back(), written, cancelled);
            if (!zipFile) g_err = "Falha ao reabrir o ZIP para ler os itens com senha.";
            if (fflush(f) != 0 && fileOk) { g_err = "Falha ao descarregar os dados extraídos no cartão."; fileOk = false; }
            if (fileOk && fsync(fileno(f)) != 0) { g_err = "Falha ao sincronizar o arquivo extraído no cartão."; fileOk = false; }
            if (fclose(f) != 0 && fileOk) { g_err = "Falha ao fechar o arquivo extraído."; fileOk = false; }
            if (fileOk && written != st.m_uncomp_size) { g_err = "Tamanho final diferente do esperado em \"" + comps.back() + "\"; parcial removido."; fileOk = false; }
            if (!fileOk) {
                dropPart(part);
                ok = false;
                break;
            }
            if (!publishPart(part, path)) { ok = false; break; }
            continue;
        }
        mz_zip_reader_extract_iter_state* it = mz_zip_reader_extract_iter_new(&z, i, 0);
        if (!it) {
            fclose(f);
            g_err = "Falha ao preparar a leitura do item ZIP: " + comps.back();
            dropPart(part);
            ok = false; break;
        }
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
    if (zipFile) fclose(zipFile);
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
