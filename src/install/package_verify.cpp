// Switch File Manager — conferência de NSP/NSZ (PFS0) e XCI/XCZ (HFS0).
#include "games/package_verify.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <memory>

#ifdef __SWITCH__
#include <switch.h>
#endif

namespace sfm::games {
namespace {

#ifdef __SWITCH__
// SHA-256 com a aceleração do processador do Switch.
struct Hasher {
    Sha256Context ctx;
    Hasher() { sha256ContextCreate(&ctx); }
    void update(const void* data, std::size_t n) { sha256ContextUpdate(&ctx, data, n); }
    void final(std::uint8_t out[32]) { sha256ContextGetHash(&ctx, out); }
};
#else
// SHA-256 portátil (FIPS 180-4), só para o teste no computador.
struct Hasher {
    std::uint32_t h[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
    std::uint8_t block[64];
    std::size_t used = 0;
    std::uint64_t total = 0;
    static std::uint32_t rotr(std::uint32_t x, int n) { return (x >> n) | (x << (32 - n)); }
    void compress(const std::uint8_t* p) {
        static const std::uint32_t k[64] = {
            0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5, 0xd807aa98,
            0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786,
            0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da, 0x983e5152, 0xa831c66d, 0xb00327c8,
            0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967, 0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
            0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85, 0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819,
            0xd6990624, 0xf40e3585, 0x106aa070, 0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a,
            0x5b9cca4f, 0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7,
            0xc67178f2};
        std::uint32_t w[64];
        for (int i = 0; i < 16; ++i)
            w[i] = (std::uint32_t(p[i * 4]) << 24) | (std::uint32_t(p[i * 4 + 1]) << 16) | (std::uint32_t(p[i * 4 + 2]) << 8) | p[i * 4 + 3];
        for (int i = 16; i < 64; ++i) {
            const std::uint32_t s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ (w[i - 15] >> 3);
            const std::uint32_t s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }
        std::uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4], f = h[5], g = h[6], hh = h[7];
        for (int i = 0; i < 64; ++i) {
            const std::uint32_t t1 = hh + (rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25)) + ((e & f) ^ (~e & g)) + k[i] + w[i];
            const std::uint32_t t2 = (rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22)) + ((a & b) ^ (a & c) ^ (b & c));
            hh = g; g = f; f = e; e = d + t1; d = c; c = b; b = a; a = t1 + t2;
        }
        h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e; h[5] += f; h[6] += g; h[7] += hh;
    }
    void update(const void* data, std::size_t n) {
        const std::uint8_t* p = static_cast<const std::uint8_t*>(data);
        total += n;
        while (n) {
            const std::size_t take = std::min<std::size_t>(64 - used, n);
            std::memcpy(block + used, p, take);
            used += take; p += take; n -= take;
            if (used == 64) { compress(block); used = 0; }
        }
    }
    void final(std::uint8_t out[32]) {
        const std::uint64_t bits = total * 8;
        const std::uint8_t pad = 0x80, zero = 0;
        update(&pad, 1);
        while (used != 56) update(&zero, 1);
        std::uint8_t len[8];
        for (int i = 0; i < 8; ++i) len[i] = std::uint8_t(bits >> (56 - 8 * i));
        update(len, 8);
        for (int i = 0; i < 8; ++i)
            for (int j = 0; j < 4; ++j) out[i * 4 + j] = std::uint8_t(h[i] >> (24 - 8 * j));
    }
};
#endif

struct Entry { std::string name; std::uint64_t offset, size; };

std::uint32_t le32(const std::uint8_t* p) { return p[0] | (p[1] << 8) | (p[2] << 16) | (std::uint32_t(p[3]) << 24); }
std::uint64_t le64(const std::uint8_t* p) { return le32(p) | (std::uint64_t(le32(p + 4)) << 32); }

struct File {
    FILE* f = nullptr;
    std::uint64_t size = 0;
    explicit File(const std::string& path) {
        f = std::fopen(path.c_str(), "rb");
        if (f && std::fseek(f, 0, SEEK_END) == 0) { const long long end = ftello(f); size = end > 0 ? std::uint64_t(end) : 0; }
    }
    ~File() { if (f) std::fclose(f); }
    bool read(std::uint64_t offset, void* out, std::size_t n) {
        return f && fseeko(f, off_t(offset), SEEK_SET) == 0 && std::fread(out, 1, n, f) == n;
    }
};

// Partição PFS0 ou HFS0 em `base`; devolve as entradas com posição absoluta.
bool readPartition(File& file, std::uint64_t base, bool hfs, std::vector<Entry>& out, std::string& error) {
    std::uint8_t head[16];
    if (!file.read(base, head, sizeof head) || std::memcmp(head, hfs ? "HFS0" : "PFS0", 4) != 0) {
        error = "o cabeçalho do arquivo não foi reconhecido";
        return false;
    }
    const std::uint32_t count = le32(head + 4), strings = le32(head + 8);
    const std::size_t entrySize = hfs ? 0x40 : 0x18;
    if (count == 0 || count > 10000 || strings > (1u << 22)) { error = "lista de conteúdo inválida"; return false; }
    std::vector<std::uint8_t> table(std::size_t(count) * entrySize + strings + 1, 0);
    if (!file.read(base + 16, table.data(), table.size() - 1)) { error = "o arquivo acaba antes da lista de conteúdo"; return false; }
    const std::uint64_t data = base + 16 + std::uint64_t(count) * entrySize + strings;
    const char* names = reinterpret_cast<const char*>(table.data() + std::size_t(count) * entrySize);
    for (std::uint32_t i = 0; i < count; ++i) {
        const std::uint8_t* e = table.data() + std::size_t(i) * entrySize;
        const std::uint32_t nameOffset = le32(e + 16);
        if (nameOffset >= strings) { error = "nome inválido na lista de conteúdo"; return false; }
        out.push_back({names + nameOffset, data + le64(e), le64(e + 8)});
    }
    return true;
}

bool hexId(const std::string& name, std::uint8_t id[16]) {
    if (name.size() < 32) return false;
    for (int i = 0; i < 16; ++i) {
        unsigned v = 0;
        for (int k = 0; k < 2; ++k) {
            const char c = name[i * 2 + k];
            v <<= 4;
            if (c >= '0' && c <= '9') v |= unsigned(c - '0');
            else if (c >= 'a' && c <= 'f') v |= unsigned(c - 'a' + 10);
            else if (c >= 'A' && c <= 'F') v |= unsigned(c - 'A' + 10);
            else return false;
        }
        id[i] = std::uint8_t(v);
    }
    return true;
}

bool endsWith(const std::string& s, const char* suffix) {
    const std::size_t n = std::strlen(suffix);
    return s.size() >= n && s.compare(s.size() - n, n, suffix) == 0;
}

} // namespace

VerifyResult verifyPackage(const std::string& path, const std::function<bool(std::uint64_t, std::uint64_t)>& progress) {
    VerifyResult result;
    File file(path);
    if (!file.f) { result.problems.push_back("Não foi possível abrir o arquivo."); return result; }
    std::vector<Entry> entries;
    std::string error;
    std::uint8_t head[0x200];
    const bool xci = file.read(0, head, sizeof head) && std::memcmp(head + 0x100, "HEAD", 4) == 0;
    if (xci) {
        std::vector<Entry> root;
        if (!readPartition(file, le64(head + 0x130), true, root, error)) { result.problems.push_back("Cartucho: " + error + "."); return result; }
        bool secure = false;
        for (const auto& part : root) {
            if (part.name != "secure") continue;
            secure = true;
            if (part.offset + part.size > file.size) { result.problems.push_back("O arquivo está incompleto (falta o fim)."); return result; }
            if (!readPartition(file, part.offset, true, entries, error)) { result.problems.push_back("Partição secure: " + error + "."); return result; }
        }
        if (!secure) { result.problems.push_back("Cartucho sem a partição secure."); return result; }
    } else if (!readPartition(file, 0, false, entries, error)) {
        result.problems.push_back("Pacote: " + error + ".");
        return result;
    }
    std::uint64_t total = 0, done = 0;
    for (const auto& e : entries) {
        if (e.offset + e.size > file.size || e.offset + e.size < e.offset) {
            result.problems.push_back(e.name + ": o arquivo está incompleto (download cortado?).");
            continue;
        }
        if (endsWith(e.name, ".nca")) total += e.size;
    }
    if (!result.problems.empty()) return result;
    std::unique_ptr<std::uint8_t[]> buffer(new std::uint8_t[1 << 20]);
    for (const auto& e : entries) {
        if (endsWith(e.name, ".ncz")) { ++result.structural; continue; }
        if (!endsWith(e.name, ".nca")) continue;
        std::uint8_t want[16];
        if (!hexId(e.name, want)) { ++result.structural; continue; }
        Hasher hasher;
        for (std::uint64_t pos = 0; pos < e.size;) {
            const std::size_t n = std::size_t(std::min<std::uint64_t>(1 << 20, e.size - pos));
            if (!file.read(e.offset + pos, buffer.get(), n)) { result.problems.push_back(e.name + ": erro de leitura."); return result; }
            hasher.update(buffer.get(), n);
            pos += n;
            done += n;
            if (progress && !progress(done, total)) { result.cancelled = true; return result; }
        }
        std::uint8_t got[32];
        hasher.final(got);
        if (std::memcmp(got, want, 16) != 0) result.problems.push_back(e.name + ": conteúdo diferente do esperado (arquivo corrompido).");
        else ++result.checked;
    }
    if (result.checked == 0 && result.structural == 0) result.problems.push_back("Nenhum conteúdo de jogo (NCA) no arquivo.");
    result.ok = result.problems.empty();
    return result;
}

} // namespace sfm::games
