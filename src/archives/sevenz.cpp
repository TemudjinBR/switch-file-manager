// 7z: leitura e extração em fluxo sobre o LZMA SDK (domínio público).
//
// O cabeçalho é lido pelo próprio SDK (SzArEx_Open). Os dados NÃO usam
// SzArEx_Extract, que descompacta o bloco sólido inteiro na memória (um 7z de
// 4 GB pediria 4 GB de RAM). Aqui cada bloco vira uma corrente de estágios que
// entrega os bytes aos poucos: leitura do arquivo -> AES (se houver senha) ->
// LZMA/LZMA2/cópia -> filtro de executáveis (BCJ, ARM, Delta...) -> arquivos.
//
// Senha (7zAES): chave = SHA-256 repetido 2^n vezes sobre sal + senha em
// UTF-16LE + contador; dados em AES-256-CBC. O cabeçalho protegido (-mhe) passa
// pelo gancho Sfm7z_FolderHook, chamado pelo 7zDec.c do SDK.
#include "archives/sevenz.h"
#include "security/paths.h"
#include "sfm_diag.h"

extern "C" {
#include "7z.h"
#include "7zCrc.h"
#include "Aes.h"
#include "Bcj2.h"
#include "Bra.h"
#include "Delta.h"
#include "Lzma2Dec.h"
#include "Ppmd7.h"
#include "bzlib.h"
#include "LzmaDec.h"
#include "Sha256.h"
}

#include <sys/stat.h>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <memory>
#include <unistd.h>
#include <vector>

// Apaga chaves e senhas de um jeito que o compilador não pode pular.
static inline void wipeSecret(void* p, size_t n) {
    volatile unsigned char* b = static_cast<volatile unsigned char*>(p);
    while (n--) *b++ = 0;
}

// Exigido pela libbzip2 compilada com BZ_NO_STDIO: falha interna = bug, nunca dado do usuário.
extern "C" void bz_internal_error(int) { abort(); }

namespace sfm::sevenz {
namespace {

constexpr UInt32 kCopy = 0, kLzma2 = 0x21, kLzma = 0x30101, kAes = 0x06F10701, kBcj = 0x3030103, kPpc = 0x3030205,
                 kIa64 = 0x3030401, kArm = 0x3030501, kArmt = 0x3030701, kSparc = 0x3030805, kArm64 = 0xa,
                 kRiscv = 0xb, kDelta = 3, kBcj2 = 0x303011B, kPpmd = 0x30401, kBzip2 = 0x040202,
                 kDeflate = 0x040108, kDeflate64 = 0x040109;

UInt32 le32(const Byte* p) { return UInt32(p[0]) | (UInt32(p[1]) << 8) | (UInt32(p[2]) << 16) | (UInt32(p[3]) << 24); }

void* allocFn(ISzAllocPtr, size_t size) { return size ? malloc(size) : nullptr; }
void freeFn(ISzAllocPtr, void* address) { free(address); }
const ISzAlloc kAlloc = {allocFn, freeFn};

void initOnce() {
    static bool done = false;
    if (done) return;
    CrcGenerateTable();
    AesGenTables();
    Sha256Prepare();
    done = true;
}

// ---------------------------------------------------------------- senha

struct PasswordState {
    std::string utf16;      // senha em UTF-16LE (formato do 7-Zip)
    bool asked = false;     // um bloco protegido apareceu
    bool tooHard = false;   // número de rodadas acima do limite seguro
    struct Cached { std::string props; Byte key[32]; };
    std::vector<Cached> keys;
    void clear() {
        for (auto& c : utf16) static_cast<volatile char&>(c) = 0;
        utf16.clear();
        for (auto& k : keys) wipeSecret(k.key, sizeof k.key);
        keys.clear();
        asked = tooHard = false;
    }
};
PasswordState g_pass;

std::string toUtf16Le(const std::string& utf8) {
    std::string out;
    for (size_t i = 0; i < utf8.size();) {
        unsigned char c = utf8[i];
        uint32_t cp = 0;
        int n = 0;
        if (c < 0x80) { cp = c; n = 1; }
        else if ((c >> 5) == 6) { cp = c & 0x1F; n = 2; }
        else if ((c >> 4) == 14) { cp = c & 0x0F; n = 3; }
        else if ((c >> 3) == 30) { cp = c & 0x07; n = 4; }
        else { cp = '?'; n = 1; }
        if (i + n > utf8.size()) { cp = '?'; n = 1; }
        for (int k = 1; k < n; ++k) cp = (cp << 6) | (static_cast<unsigned char>(utf8[i + k]) & 0x3F);
        i += n;
        auto put = [&](uint32_t u) { out.push_back(char(u & 0xFF)); out.push_back(char(u >> 8)); };
        if (cp >= 0x10000) { cp -= 0x10000; put(0xD800 + (cp >> 10)); put(0xDC00 + (cp & 0x3FF)); }
        else put(cp);
    }
    return out;
}

std::string utf16ToUtf8(const UInt16* s, size_t len) {
    std::string out;
    for (size_t i = 0; i < len; ++i) {
        uint32_t cp = s[i];
        if (cp == 0) break;
        if (cp >= 0xD800 && cp <= 0xDBFF && i + 1 < len && s[i + 1] >= 0xDC00 && s[i + 1] <= 0xDFFF) {
            cp = 0x10000 + ((cp - 0xD800) << 10) + (s[i + 1] - 0xDC00);
            ++i;
        }
        if (cp < 0x80) out.push_back(char(cp));
        else if (cp < 0x800) { out.push_back(char(0xC0 | (cp >> 6))); out.push_back(char(0x80 | (cp & 0x3F))); }
        else if (cp < 0x10000) {
            out.push_back(char(0xE0 | (cp >> 12))); out.push_back(char(0x80 | ((cp >> 6) & 0x3F)));
            out.push_back(char(0x80 | (cp & 0x3F)));
        } else {
            out.push_back(char(0xF0 | (cp >> 18))); out.push_back(char(0x80 | ((cp >> 12) & 0x3F)));
            out.push_back(char(0x80 | ((cp >> 6) & 0x3F))); out.push_back(char(0x80 | (cp & 0x3F)));
        }
    }
    return out;
}

// Deriva a chave do 7zAES a partir das propriedades do coder. false = sem senha
// ou propriedades inválidas (g_pass.asked indica que faltou a senha).
bool deriveKey(const Byte* props, size_t size, Byte key[32], Byte iv[16]) {
    g_pass.asked = true;
    if (size < 1) return false;
    const unsigned b0 = props[0];
    const unsigned power = b0 & 0x3F;
    unsigned saltSize = 0, ivSize = 0;
    if (b0 & 0xC0) {
        if (size < 2) return false;
        const unsigned b1 = props[1];
        saltSize = ((b0 >> 7) & 1) + (b1 >> 4);
        ivSize = ((b0 >> 6) & 1) + (b1 & 0x0F);
        if (2 + saltSize + ivSize != size) return false;
    } else if (size != 1) return false;
    const Byte* salt = props + 2;
    memset(iv, 0, 16);
    memcpy(iv, salt + saltSize, ivSize);
    if (g_pass.utf16.empty()) return false;
    const std::string cacheKey(reinterpret_cast<const char*>(props), size);
    for (const auto& c : g_pass.keys)
        if (c.props == cacheKey) { memcpy(key, c.key, 32); return true; }
    if (power == 0x3F) {
        wipeSecret(key, 32);
        size_t pos = 0;
        for (unsigned i = 0; i < saltSize && pos < 32; ++i) key[pos++] = salt[i];
        for (size_t i = 0; i < g_pass.utf16.size() && pos < 32; ++i) key[pos++] = Byte(g_pass.utf16[i]);
    } else {
        // O 7-Zip aceita até 2^24 rodadas; acima disso só serve para travar o console.
        if (power > 24) { g_pass.tooHard = true; return false; }
        CSha256 sha;
        Sha256_Init(&sha);
        Byte counter[8] = {0};
        const uint64_t rounds = uint64_t(1) << power;
        for (uint64_t r = 0; r < rounds; ++r) {
            Sha256_Update(&sha, salt, saltSize);
            Sha256_Update(&sha, reinterpret_cast<const Byte*>(g_pass.utf16.data()), g_pass.utf16.size());
            Sha256_Update(&sha, counter, 8);
            for (int i = 0; i < 8 && ++counter[i] == 0; ++i) {}
        }
        Sha256_Final(&sha, key);
    }
    PasswordState::Cached cached;
    cached.props = cacheKey;
    memcpy(cached.key, key, 32);
    g_pass.keys.push_back(cached);
    return true;
}

// ---------------------------------------------------------------- estágios

struct Stage {
    virtual ~Stage() {}
    // Entrega até want bytes. got == 0 com SZ_OK = fim do fluxo.
    virtual SRes read(Byte* out, size_t want, size_t& got) = 0;
};

// Lê o fluxo compactado direto do arquivo, numa faixa fixa.
struct PackSource : Stage {
    ILookInStreamPtr stream;
    UInt64 pos, left;
    PackSource(ILookInStreamPtr s, UInt64 start, UInt64 size) : stream(s), pos(start), left(size) {}
    SRes read(Byte* out, size_t want, size_t& got) override {
        got = 0;
        if (left == 0 || want == 0) return SZ_OK;
        const size_t n = size_t(want < left ? want : left);
        SRes res = LookInStream_SeekTo(stream, pos);
        if (res != SZ_OK) return res;
        res = LookInStream_Read2(stream, out, n, SZ_ERROR_INPUT_EOF);
        if (res != SZ_OK) return res;
        pos += n;
        left -= n;
        got = n;
        return SZ_OK;
    }
};

// Base para estágios que consomem a entrada em blocos.
struct Buffered : Stage {
    std::unique_ptr<Stage> up;
    std::vector<Byte> in;
    size_t inPos = 0, inLen = 0;
    bool inEnd = false;
    explicit Buffered(Stage* u, size_t size = 1 << 16) : up(u), in(size) {}
    SRes refill() {
        if (inPos < inLen) memmove(in.data(), in.data() + inPos, inLen - inPos);
        inLen -= inPos;
        inPos = 0;
        while (!inEnd && inLen < in.size()) {
            size_t got = 0;
            const SRes res = up->read(in.data() + inLen, in.size() - inLen, got);
            if (res != SZ_OK) return res;
            if (got == 0) inEnd = true;
            inLen += got;
        }
        return SZ_OK;
    }
};

struct AesStage : Buffered {
    alignas(16) UInt32 aes[AES_NUM_IVMRK_WORDS + 4];
    UInt32* ivAes;
    std::vector<Byte> outBuf;
    size_t outPos = 0, outLen = 0;
    AesStage(Stage* u, const Byte key[32], const Byte iv[16]) : Buffered(u), outBuf(1 << 16) {
        // AesCbc exige ponteiro alinhado em 16 bytes.
        ivAes = aes;
        while (reinterpret_cast<uintptr_t>(ivAes) & 15) ++ivAes;
        AesCbc_Init(ivAes, iv);
        Aes_SetKey_Dec(ivAes + 4, key, 32);
    }
    ~AesStage() override { wipeSecret(aes, sizeof aes); }
    SRes read(Byte* out, size_t want, size_t& got) override {
        got = 0;
        if (outPos == outLen) {
            if (inPos == inLen && inEnd) return SZ_OK;
            const SRes res = refill();
            if (res != SZ_OK) return res;
            const size_t blocks = inLen / AES_BLOCK_SIZE;
            if (blocks == 0) return inLen == 0 ? SZ_OK : SZ_ERROR_DATA;  // sobra < 16 bytes no fim
            const size_t n = blocks * AES_BLOCK_SIZE;
            memcpy(outBuf.data(), in.data(), n);
            g_AesCbc_Decode(ivAes, outBuf.data(), blocks);
            inPos = n;
            outPos = 0;
            outLen = n;
        }
        got = want < outLen - outPos ? want : outLen - outPos;
        memcpy(out, outBuf.data() + outPos, got);
        outPos += got;
        return SZ_OK;
    }
};

struct CopyStage : Stage {
    std::unique_ptr<Stage> up;
    UInt64 left;
    CopyStage(Stage* u, UInt64 size) : up(u), left(size) {}
    SRes read(Byte* out, size_t want, size_t& got) override {
        got = 0;
        if (left == 0) return SZ_OK;
        if (want > left) want = size_t(left);
        const SRes res = up->read(out, want, got);
        if (res != SZ_OK) return res;
        if (got == 0) return SZ_ERROR_INPUT_EOF;
        left -= got;
        return SZ_OK;
    }
};

struct LzmaStage : Buffered {
    CLzmaDec dec;
    UInt64 left;
    bool ready = false;
    LzmaStage(Stage* u, UInt64 size) : Buffered(u), left(size) { LzmaDec_CONSTRUCT(&dec) }
    ~LzmaStage() override { if (ready) LzmaDec_Free(&dec, &kAlloc); }
    SRes init(const Byte* props, unsigned size) {
        const SRes res = LzmaDec_Allocate(&dec, props, size, &kAlloc);
        if (res != SZ_OK) return res;
        ready = true;
        LzmaDec_Init(&dec);
        return SZ_OK;
    }
    SRes read(Byte* out, size_t want, size_t& got) override {
        got = 0;
        while (left > 0 && got < want) {
            if (inPos == inLen && !inEnd) { const SRes r = refill(); if (r != SZ_OK) return r; }
            SizeT outSize = SizeT(want - got < left ? want - got : left);
            SizeT srcLen = inLen - inPos;
            ELzmaStatus status;
            const SRes res = LzmaDec_DecodeToBuf(&dec, out + got, &outSize, in.data() + inPos, &srcLen,
                                                 LZMA_FINISH_ANY, &status);
            inPos += srcLen;
            got += outSize;
            left -= outSize;
            if (res != SZ_OK) return res;
            if (status == LZMA_STATUS_FINISHED_WITH_MARK && left > 0) return SZ_ERROR_DATA;
            if (outSize == 0 && srcLen == 0) {
                if (inEnd && inPos == inLen) return SZ_ERROR_INPUT_EOF;
                if (got > 0) break;
            }
        }
        return SZ_OK;
    }
};

// PPMd (variante H do 7-Zip): decodifica um byte por vez a partir do buffer.
struct PpmdStage : Buffered {
    struct ByteIn { IByteIn vt; PpmdStage* self; } byteIn;
    CPpmd7 ppmd;
    UInt64 left;
    bool ready = false, started = false, extra = false;
    SRes upstream = SZ_OK;
    PpmdStage(Stage* u, UInt64 size) : Buffered(u), left(size) {
        byteIn.vt.Read = readByte;
        byteIn.self = this;
        Ppmd7_Construct(&ppmd);
    }
    ~PpmdStage() override { if (ready) Ppmd7_Free(&ppmd, &kAlloc); }
    static Byte readByte(IByteInPtr p) {
        PpmdStage* self = reinterpret_cast<const ByteIn*>(p)->self;
        if (self->inPos == self->inLen) {
            if (!self->inEnd) { const SRes r = self->refill(); if (r != SZ_OK) self->upstream = r; }
            if (self->inPos == self->inLen) { self->extra = true; return 0; }
        }
        return self->in[self->inPos++];
    }
    SRes init(const Byte* props, unsigned size) {
        if (size < 5 || size > 7) return SZ_ERROR_UNSUPPORTED;  // como o 7-Zip: 5 bytes, o py7zr grava 7
        const unsigned order = props[0];
        const UInt32 mem = le32(props + 1);
        if (order < PPMD7_MIN_ORDER || order > PPMD7_MAX_ORDER || mem < PPMD7_MIN_MEM_SIZE || mem > PPMD7_MAX_MEM_SIZE)
            return SZ_ERROR_UNSUPPORTED;
        if (!Ppmd7_Alloc(&ppmd, mem, &kAlloc)) return SZ_ERROR_MEM;
        ready = true;
        Ppmd7_Init(&ppmd, order);
        return SZ_OK;
    }
    SRes read(Byte* out, size_t want, size_t& got) override {
        got = 0;
        if (left == 0) return SZ_OK;
        if (!started) {
            started = true;
            ppmd.rc.dec.Stream = &byteIn.vt;
            if (!Ppmd7z_RangeDec_Init(&ppmd.rc.dec)) return upstream != SZ_OK ? upstream : SZ_ERROR_DATA;
        }
        while (got < want && left > 0) {
            const int sym = Ppmd7z_DecodeSymbol(&ppmd);
            if (extra || sym < 0) return upstream != SZ_OK ? upstream : SZ_ERROR_DATA;
            out[got++] = Byte(sym);
            --left;
        }
        if (left == 0 && !Ppmd7z_RangeDec_IsFinishedOK(&ppmd.rc.dec)) return SZ_ERROR_DATA;
        return SZ_OK;
    }
};

// BZip2 pela libbzip2 (aceita vários fluxos seguidos, como o 7-Zip multitarefa grava).
struct Bzip2Stage : Buffered {
    bz_stream strm;
    UInt64 left;
    bool ready = false;
    explicit Bzip2Stage(Stage* u, UInt64 size) : Buffered(u), left(size) { memset(&strm, 0, sizeof strm); }
    ~Bzip2Stage() override { if (ready) BZ2_bzDecompressEnd(&strm); }
    SRes init() {
        const int r = BZ2_bzDecompressInit(&strm, 0, 0);
        if (r == BZ_MEM_ERROR) return SZ_ERROR_MEM;
        if (r != BZ_OK) return SZ_ERROR_UNSUPPORTED;
        ready = true;
        return SZ_OK;
    }
    SRes read(Byte* out, size_t want, size_t& got) override {
        got = 0;
        while (left > 0 && got < want) {
            if (inPos == inLen && !inEnd) { const SRes r = refill(); if (r != SZ_OK) return r; }
            if (inPos == inLen && inEnd) return SZ_ERROR_INPUT_EOF;
            const size_t room = size_t(want - got < left ? want - got : left);
            strm.next_in = reinterpret_cast<char*>(in.data() + inPos);
            strm.avail_in = unsigned(inLen - inPos);
            strm.next_out = reinterpret_cast<char*>(out + got);
            strm.avail_out = unsigned(room < (1u << 30) ? room : (1u << 30));
            const unsigned before = strm.avail_out;
            const int r = BZ2_bzDecompress(&strm);
            inPos = inLen - strm.avail_in;
            const size_t made = before - strm.avail_out;
            got += made;
            left -= made;
            if (r == BZ_STREAM_END) {
                if (left == 0) break;
                BZ2_bzDecompressEnd(&strm);  // outro fluxo bzip2 logo em seguida
                ready = false;
                memset(&strm, 0, sizeof strm);
                const SRes again = init();
                if (again != SZ_OK) return again;
                continue;
            }
            if (r == BZ_MEM_ERROR) return SZ_ERROR_MEM;
            if (r != BZ_OK) return SZ_ERROR_DATA;
            if (made == 0 && inPos == inLen && inEnd) return SZ_ERROR_INPUT_EOF;
        }
        return SZ_OK;
    }
};

struct Lzma2Stage : Buffered {
    CLzma2Dec dec;
    UInt64 left;
    bool ready = false;
    Lzma2Stage(Stage* u, UInt64 size) : Buffered(u), left(size) { Lzma2Dec_CONSTRUCT(&dec) }
    ~Lzma2Stage() override { if (ready) Lzma2Dec_Free(&dec, &kAlloc); }
    SRes init(Byte prop) {
        const SRes res = Lzma2Dec_Allocate(&dec, prop, &kAlloc);
        if (res != SZ_OK) return res;
        ready = true;
        Lzma2Dec_Init(&dec);
        return SZ_OK;
    }
    SRes read(Byte* out, size_t want, size_t& got) override {
        got = 0;
        while (left > 0 && got < want) {
            if (inPos == inLen && !inEnd) { const SRes r = refill(); if (r != SZ_OK) return r; }
            SizeT outSize = SizeT(want - got < left ? want - got : left);
            SizeT srcLen = inLen - inPos;
            ELzmaStatus status;
            const SRes res = Lzma2Dec_DecodeToBuf(&dec, out + got, &outSize, in.data() + inPos, &srcLen,
                                                  LZMA_FINISH_ANY, &status);
            inPos += srcLen;
            got += outSize;
            left -= outSize;
            if (res != SZ_OK) return res;
            if (status == LZMA_STATUS_FINISHED_WITH_MARK && left > 0) return SZ_ERROR_DATA;
            if (outSize == 0 && srcLen == 0) {
                if (inEnd && inPos == inLen) return SZ_ERROR_INPUT_EOF;
                if (got > 0) break;
            }
        }
        return SZ_OK;
    }
};

// Filtros de executáveis: convertem endereços de volta. Precisam de alguns bytes
// à frente, então guardam a sobra para a próxima rodada.
struct BranchStage : Stage {
    std::unique_ptr<Stage> up;
    UInt32 method, pc, x86State = Z7_BRANCH_CONV_ST_X86_STATE_INIT_VAL;
    unsigned delta = 1;
    Byte deltaState[DELTA_STATE_SIZE];
    std::vector<Byte> buf;
    size_t outPos = 0, ready = 0, len = 0;
    bool end = false;
    UInt64 left;
    BranchStage(Stage* u, UInt32 m, UInt32 startPc, unsigned d, UInt64 size)
        : up(u), method(m), pc(startPc), delta(d), buf(1 << 16), left(size) { Delta_Init(deltaState); }
    size_t convert(Byte* data, size_t size) {
        switch (method) {
        case kBcj: return size_t(z7_BranchConvSt_X86_Dec(data, size, pc, &x86State) - data);
        case kArm: return size_t(z7_BranchConv_ARM_Dec(data, size, pc) - data);
        case kArmt: return size_t(z7_BranchConv_ARMT_Dec(data, size, pc) - data);
        case kArm64: return size_t(z7_BranchConv_ARM64_Dec(data, size, pc) - data);
        case kPpc: return size_t(z7_BranchConv_PPC_Dec(data, size, pc) - data);
        case kSparc: return size_t(z7_BranchConv_SPARC_Dec(data, size, pc) - data);
        case kIa64: return size_t(z7_BranchConv_IA64_Dec(data, size, pc) - data);
        case kRiscv: return size_t(z7_BranchConv_RISCV_Dec(data, size, pc) - data);
        default: Delta_Decode(deltaState, delta, data, size); return size;
        }
    }
    SRes read(Byte* out, size_t want, size_t& got) override {
        got = 0;
        if (left == 0) return SZ_OK;
        if (outPos == ready) {
            memmove(buf.data(), buf.data() + ready, len - ready);
            len -= ready;
            outPos = ready = 0;
            while (!end && len < buf.size()) {
                size_t n = 0;
                const SRes res = up->read(buf.data() + len, buf.size() - len, n);
                if (res != SZ_OK) return res;
                if (n == 0) end = true;
                len += n;
            }
            size_t done = convert(buf.data(), len);
            if (end) done = len;  // o fim do fluxo fica como está (regra do formato)
            pc += UInt32(done);
            ready = done;
            if (ready == 0) return end ? SZ_ERROR_INPUT_EOF : SZ_ERROR_DATA;
        }
        size_t n = ready - outPos;
        if (n > want) n = want;
        if (n > left) n = size_t(left);
        memcpy(out, buf.data() + outPos, n);
        outPos += n;
        left -= n;
        got = n;
        return SZ_OK;
    }
};

// BCJ2 (usado pelo 7-Zip no modo Ultra em executáveis): 4 entradas.
struct Bcj2Stage : Stage {
    std::unique_ptr<Stage> ins[BCJ2_NUM_STREAMS];
    std::vector<Byte> mem[BCJ2_NUM_STREAMS];
    bool end[BCJ2_NUM_STREAMS] = {false, false, false, false};
    CBcj2Dec dec;
    UInt64 left;
    Bcj2Stage(Stage* s[BCJ2_NUM_STREAMS], UInt64 size) : left(size) {
        for (unsigned i = 0; i < BCJ2_NUM_STREAMS; ++i) {
            ins[i].reset(s[i]);
            mem[i].resize(1 << 16);
            dec.bufs[i] = dec.lims[i] = mem[i].data();
        }
        Bcj2Dec_Init(&dec);
    }
    SRes refill(unsigned s) {
        const size_t keep = size_t(dec.lims[s] - dec.bufs[s]);
        memmove(mem[s].data(), dec.bufs[s], keep);
        size_t have = keep;
        const bool word = BCJ2_IS_32BIT_STREAM(s);
        while (!end[s] && have < mem[s].size() && (have == keep || (word && (have & 3)))) {
            size_t got = 0;
            const SRes res = ins[s]->read(mem[s].data() + have, mem[s].size() - have, got);
            if (res != SZ_OK) return res;
            if (got == 0) end[s] = true;
            have += got;
        }
        if (word) have &= ~size_t(3);
        dec.bufs[s] = mem[s].data();
        dec.lims[s] = mem[s].data() + have;
        return have > 0 ? SZ_OK : SZ_ERROR_DATA;
    }
    SRes read(Byte* out, size_t want, size_t& got) override {
        got = 0;
        if (left == 0) return SZ_OK;
        if (want > left) want = size_t(left);
        dec.dest = out;
        dec.destLim = out + want;
        for (unsigned guard = 0; guard < 1000000; ++guard) {
            const SRes res = Bcj2Dec_Decode(&dec);
            if (res != SZ_OK) return res;
            if (dec.dest == dec.destLim) break;
            if (dec.state >= BCJ2_NUM_STREAMS) return SZ_ERROR_DATA;
            const SRes r = refill(dec.state);
            if (r != SZ_OK) {
                if (dec.dest != out) break;  // entrega o que já saiu
                return r;
            }
        }
        got = size_t(dec.dest - out);
        left -= got;
        return got > 0 ? SZ_OK : SZ_ERROR_DATA;
    }
};

// ---------------------------------------------------------------- blocos (folders)

std::string methodName(UInt32 m) {
    switch (m) {
    case kBcj2: return "BCJ2";
    case kPpmd: return "PPMd";
    case kBzip2: return "BZip2";
    case kDeflate: return "Deflate";
    case kDeflate64: return "Deflate64";
    default: {
        char text[32];
        snprintf(text, sizeof text, "método %X", unsigned(m));
        return text;
    }
    }
}

bool knownMethod(UInt32 m) {
    switch (m) {
    case kCopy: case kLzma: case kLzma2: case kAes: case kBcj: case kArm: case kArmt: case kArm64:
    case kPpc: case kSparc: case kIa64: case kRiscv: case kDelta: case kBcj2: case kPpmd: case kBzip2: return true;
    default: return false;
    }
}

// O bloco é um pequeno grafo: cada coder tem 1 saída e N entradas (BCJ2 tem 4);
// as ligações (bonds) levam a saída de um coder à entrada de outro, e as
// entradas sem ligação vêm direto do arquivo (pack streams).
struct Graph {
    const CSzFolder& f;
    UInt32 firstIn[SZ_NUM_CODERS_IN_FOLDER_MAX + 1] = {};
    explicit Graph(const CSzFolder& folder) : f(folder) {
        for (UInt32 c = 0; c < f.NumCoders; ++c) firstIn[c + 1] = firstIn[c] + f.Coders[c].NumStreams;
    }
    // Para cada entrada: >=0 coder que a alimenta; -1-k: pack stream k; -1000 inválida.
    long source(UInt32 in) const {
        for (UInt32 b = 0; b < f.NumBonds; ++b)
            if (f.Bonds[b].InIndex == in) return long(f.Bonds[b].OutIndex);
        for (UInt32 k = 0; k < f.NumPackStreams; ++k)
            if (f.PackStreams[k] == in) return -1 - long(k);
        return -1000;
    }
};

struct Plan {
    std::string problem;
    bool encrypted = false;
};

void checkCoder(const Graph& g, UInt32 c, unsigned depth, Plan& plan) {
    if (!plan.problem.empty()) return;
    if (depth > SZ_NUM_CODERS_IN_FOLDER_MAX || c >= g.f.NumCoders) { plan.problem = "estrutura de bloco"; return; }
    const CSzCoderInfo& coder = g.f.Coders[c];
    if (coder.MethodID == kAes) plan.encrypted = true;
    if (!knownMethod(coder.MethodID)) { plan.problem = methodName(coder.MethodID); return; }
    const UInt32 need = coder.MethodID == kBcj2 ? 4 : 1;
    if (coder.NumStreams != need) { plan.problem = "estrutura de bloco"; return; }
    for (UInt32 j = 0; j < need; ++j) {
        const long src = g.source(g.firstIn[c] + j);
        if (src == -1000) { plan.problem = "estrutura de bloco"; return; }
        if (src >= 0) checkCoder(g, UInt32(src), depth + 1, plan);
    }
}

Plan planFolder(const CSzFolder& f) {
    Plan plan;
    Graph g(f);
    checkCoder(g, f.UnpackStream, 0, plan);
    // Uma pasta com AES em qualquer coder conta como protegida, mesmo sem chegar a ele.
    for (UInt32 c = 0; c < f.NumCoders; ++c) plan.encrypted = plan.encrypted || f.Coders[c].MethodID == kAes;
    return plan;
}

uint64_t dictionaryOf(const CSzCoderInfo& c, const Byte* props) {
    if (c.MethodID == kLzma && c.PropsSize >= 5) return le32(props + c.PropsOffset + 1);
    if (c.MethodID == kLzma2 && c.PropsSize >= 1) {
        const unsigned p = props[c.PropsOffset];
        if (p >= 40) return 0xFFFFFFFFull;
        return uint64_t(2 | (p & 1)) << (p / 2 + 11);
    }
    if (c.MethodID == kPpmd && c.PropsSize >= 5) return le32(props + c.PropsOffset + 1);  // memória do modelo
    if (c.MethodID == kBzip2) return 4u << 20;  // um bloco de 900 KB pede uns 3,6 MB
    return 0;
}

struct Builder {
    const Graph& g;
    const Byte* codersData;
    const UInt64* unpackSizes;
    const UInt64* packPositions;
    ILookInStreamPtr stream;
    UInt64 startPos;
    SRes res = SZ_OK;

    Stage* input(UInt32 in, unsigned depth) {
        const long src = g.source(in);
        if (src >= 0) return coder(UInt32(src), depth + 1);
        if (src == -1000) { res = SZ_ERROR_UNSUPPORTED; return nullptr; }
        const UInt32 k = UInt32(-1 - src);
        return new PackSource(stream, startPos + packPositions[k], packPositions[k + 1] - packPositions[k]);
    }

    Stage* coder(UInt32 ci, unsigned depth) {
        if (depth > SZ_NUM_CODERS_IN_FOLDER_MAX || ci >= g.f.NumCoders) { res = SZ_ERROR_UNSUPPORTED; return nullptr; }
        const CSzCoderInfo& c = g.f.Coders[ci];
        const Byte* props = codersData + c.PropsOffset;
        const UInt64 size = unpackSizes[ci];
        if (c.MethodID == kBcj2) {
            Stage* ins[BCJ2_NUM_STREAMS] = {nullptr, nullptr, nullptr, nullptr};
            for (unsigned j = 0; j < BCJ2_NUM_STREAMS; ++j) {
                ins[j] = input(g.firstIn[ci] + j, depth);
                if (!ins[j]) { for (auto* s : ins) delete s; return nullptr; }
            }
            return new Bcj2Stage(ins, size);
        }
        Stage* s = input(g.firstIn[ci], depth);
        if (!s) return nullptr;
        switch (c.MethodID) {
        case kCopy: return new CopyStage(s, size);
        case kAes: {
            Byte key[32], iv[16];
            if (!deriveKey(props, c.PropsSize, key, iv)) { delete s; res = SZ_ERROR_DATA; return nullptr; }
            Stage* out = new CopyStage(new AesStage(s, key, iv), size);
            wipeSecret(key, sizeof key);
            return out;
        }
        case kLzma: {
            auto* l = new LzmaStage(s, size);
            if ((res = l->init(props, c.PropsSize)) != SZ_OK) { delete l; return nullptr; }
            return l;
        }
        case kPpmd: {
            auto* l = new PpmdStage(s, size);
            if ((res = l->init(props, c.PropsSize)) != SZ_OK) { delete l; return nullptr; }
            return l;
        }
        case kBzip2: {
            auto* l = new Bzip2Stage(s, size);
            if ((res = l->init()) != SZ_OK) { delete l; return nullptr; }
            return l;
        }
        case kLzma2: {
            auto* l = new Lzma2Stage(s, size);
            if (c.PropsSize != 1) { delete l; res = SZ_ERROR_UNSUPPORTED; return nullptr; }
            if ((res = l->init(props[0])) != SZ_OK) { delete l; return nullptr; }
            return l;
        }
        case kDelta:
            if (c.PropsSize != 1) { delete s; res = SZ_ERROR_UNSUPPORTED; return nullptr; }
            return new BranchStage(s, c.MethodID, 0, unsigned(props[0]) + 1, size);
        default: {
            UInt32 pc = 0;
            if ((c.MethodID == kArm64 || c.MethodID == kRiscv) && c.PropsSize == 4) pc = le32(props);
            else if (c.PropsSize != 0) { delete s; res = SZ_ERROR_UNSUPPORTED; return nullptr; }
            return new BranchStage(s, c.MethodID, pc, 1, size);
        }
        }
    }
};

// Monta a corrente de um bloco. Devolve nullptr com res preenchido em erro.
Stage* buildChain(const CSzFolder& f, const Byte* codersData, const UInt64* unpackSizes, const UInt64* packPositions,
                  ILookInStreamPtr stream, UInt64 startPos, SRes& res) {
    const Plan plan = planFolder(f);
    if (!plan.problem.empty()) { res = SZ_ERROR_UNSUPPORTED; return nullptr; }
    Graph g(f);
    Builder b{g, codersData, unpackSizes, packPositions, stream, startPos};
    Stage* s = b.coder(f.UnpackStream, 0);
    res = s ? SZ_OK : (b.res == SZ_OK ? SZ_ERROR_UNSUPPORTED : b.res);
    return s;
}

SRes readFull(Stage& s, Byte* out, size_t size) {
    size_t done = 0;
    while (done < size) {
        size_t got = 0;
        const SRes res = s.read(out + done, size - done, got);
        if (res != SZ_OK) return res;
        if (got == 0) return SZ_ERROR_INPUT_EOF;
        done += got;
    }
    return SZ_OK;
}

// ---------------------------------------------------------------- arquivo

// Um 7z dividido (.7z.001, .7z.002, ...) é só o arquivo cortado em pedaços:
// o fluxo lê as partes em sequência como se fossem um arquivo só. Só uma parte
// fica aberta por vez (o console limita arquivos abertos por app).
struct FileStream {
    ISeekInStream vt;
    FILE* file = nullptr;          // parte aberta agora (nullptr = nada aberto)
    int openIndex = -1;
    std::vector<std::string> paths;
    std::vector<UInt64> starts;    // posição de cada parte no todo
    UInt64 total = 0, pos = 0;
    ~FileStream() { if (file) fclose(file); }
    bool add(const std::string& path) {
        struct stat st{};
        if (stat(path.c_str(), &st) != 0 || !S_ISREG(st.st_mode)) return false;
        paths.push_back(path);
        starts.push_back(total);
        total += UInt64(st.st_size);
        return true;
    }
    bool openPart(size_t k) {
        if (int(k) == openIndex && file) return true;
        if (file) { fclose(file); file = nullptr; openIndex = -1; }
        file = fopen(paths[k].c_str(), "rb");
        if (!file) return false;
        openIndex = int(k);
        return true;
    }
};

SRes fileRead(ISeekInStreamPtr p, void* buf, size_t* size) {
    FileStream* self = const_cast<FileStream*>(Z7_CONTAINER_FROM_VTBL_CONST(p, FileStream, vt));
    size_t want = *size, done = 0;
    *size = 0;
    while (want > 0 && self->pos < self->total) {
        size_t k = self->paths.size() - 1;
        while (k > 0 && self->starts[k] > self->pos) --k;
        const UInt64 partEnd = k + 1 < self->paths.size() ? self->starts[k + 1] : self->total;
        const UInt64 avail = partEnd - self->pos;
        const size_t n = size_t(want < avail ? want : avail);
        if (!self->openPart(k)) return SZ_ERROR_READ;
        if (fseeko(self->file, off_t(self->pos - self->starts[k]), SEEK_SET) != 0) return SZ_ERROR_READ;
        const size_t got = fread(static_cast<Byte*>(buf) + done, 1, n, self->file);
        done += got;
        want -= got;
        self->pos += got;
        if (got < n) { *size = done; return ferror(self->file) ? SZ_ERROR_READ : SZ_OK; }
    }
    *size = done;
    return SZ_OK;
}

SRes fileSeek(ISeekInStreamPtr p, Int64* pos, ESzSeek origin) {
    FileStream* self = const_cast<FileStream*>(Z7_CONTAINER_FROM_VTBL_CONST(p, FileStream, vt));
    const Int64 base = origin == SZ_SEEK_SET ? 0 : origin == SZ_SEEK_CUR ? Int64(self->pos) : Int64(self->total);
    const Int64 next = base + *pos;
    if (next < 0) return SZ_ERROR_READ;
    self->pos = UInt64(next);
    *pos = next;
    return SZ_OK;
}

// "nome.7z.001" -> "nome.7z."; vazio se não for a primeira parte de um 7z dividido.
std::string volumeStem(const std::string& path) {
    if (path.size() < 8) return std::string();
    std::string tail = path.substr(path.size() - 7);
    for (auto& c : tail) c = char(tolower(static_cast<unsigned char>(c)));
    return tail == ".7z.001" ? path.substr(0, path.size() - 3) : std::string();
}

struct Archive {
    FileStream file;
    CLookToRead2 look;
    std::vector<Byte> lookBuf;
    CSzArEx db;
    bool opened = false;
    Archive() : lookBuf(1 << 18) {
        file.vt.Read = fileRead;
        file.vt.Seek = fileSeek;
        LookToRead2_CreateVTable(&look, False);
        look.buf = lookBuf.data();
        look.bufSize = lookBuf.size();
        look.realStream = &file.vt;
        LookToRead2_INIT(&look)
        SzArEx_Init(&db);
    }
    ~Archive() {
        if (opened) SzArEx_Free(&db, &kAlloc);
    }
    std::string missingPart;  // ".003" quando falta uma parte do meio de um 7z dividido
    size_t parts() const { return file.paths.size(); }
    SRes open(const std::string& path) {
        if (!file.add(path) || !file.openPart(0)) return SZ_ERROR_READ;
        const std::string stem = volumeStem(path);
        auto partName = [&](unsigned n) {
            char number[8];
            snprintf(number, sizeof number, "%03u", n);
            return stem + number;
        };
        for (unsigned n = 2; !stem.empty() && n <= 999; ++n) {
            if (file.add(partName(n))) continue;
            // Acabaram as partes, ou falta uma do meio (a seguinte existe)?
            struct stat st{};
            if (n < 999 && stat(partName(n + 1).c_str(), &st) == 0) {
                missingPart = partName(n).substr(stem.size() - 1);
                return SZ_ERROR_READ;
            }
            break;
        }
        const SRes res = SzArEx_Open(&db, &look.vt, &kAlloc, &kAlloc);
        opened = res == SZ_OK;
        return res;
    }
    bool folder(UInt32 index, CSzFolder& out, const Byte*& data) const {
        data = db.db.CodersData + db.db.FoCodersOffsets[index];
        CSzData sd;
        sd.Data = data;
        sd.Size = db.db.FoCodersOffsets[size_t(index) + 1] - db.db.FoCodersOffsets[index];
        return SzGetNextFolderItem(&out, &sd) == SZ_OK;
    }
    Stage* chain(UInt32 index, SRes& res) {
        CSzFolder f;
        const Byte* data = nullptr;
        if (!folder(index, f, data)) { res = SZ_ERROR_ARCHIVE; return nullptr; }
        return buildChain(f, data, db.db.CoderUnpackSizes + db.db.FoToCoderUnpackSizes[index],
                          db.db.PackPositions + db.db.FoStartPackStreamIndex[index], &look.vt, db.dataPos, res);
    }
};

Status statusFor(SRes res, bool encrypted) {
    switch (res) {
    case SZ_OK: return Status::Ok;
    case SZ_ERROR_MEM: return Status::NoMemory;
    case SZ_ERROR_UNSUPPORTED: return Status::Unsupported;
    case SZ_ERROR_READ: case SZ_ERROR_WRITE: return Status::IoError;
    case SZ_ERROR_DATA: case SZ_ERROR_CRC: case SZ_ERROR_INPUT_EOF: case SZ_ERROR_ARCHIVE: case SZ_ERROR_FAIL:
        if (encrypted && g_pass.utf16.empty()) return Status::NeedPassword;
        return encrypted ? Status::WrongPassword : Status::Corrupt;
    case SZ_ERROR_NO_ARCHIVE: return Status::Corrupt;
    default: return encrypted ? Status::WrongPassword : Status::Corrupt;
    }
}

std::string messageFor(Status s, const std::string& detail = std::string()) {
    switch (s) {
    case Status::NeedPassword: return "Este 7z tem senha.";
    case Status::WrongPassword: return "Senha incorreta (ou o arquivo 7z está danificado).";
    case Status::Unsupported:
        return "Este 7z usa um método que o app não lê" + (detail.empty() ? std::string(".") : " (" + detail + ").") +
               " O app lê LZMA, LZMA2, PPMd, BZip2, cópia, filtros de executáveis e senha AES.";
    case Status::NoMemory:
        return "Este 7z precisa de mais memória do que o app tem agora" + (detail.empty() ? std::string(".") : " (" + detail + ").") +
               " Abra o app por cima de um jogo (segurando R ao abrir o jogo) para ter mais memória.";
    case Status::Corrupt: return "O arquivo 7z está danificado ou incompleto.";
    case Status::IoError: return "Falha ao ler o 7z ou ao gravar no cartão.";
    case Status::Cancelled: return "Cancelado.";
    default: return std::string();
    }
}

std::string sizeText(uint64_t bytes) {
    char text[32];
    if (bytes >= (1ull << 30)) snprintf(text, sizeof text, "%.1f GB", bytes / 1073741824.0);
    else snprintf(text, sizeof text, "%llu MB", (unsigned long long)((bytes + (1u << 20) - 1) >> 20));
    return text;
}

struct PasswordScope {
    explicit PasswordScope(const std::string& password) {
        initOnce();
        g_pass.clear();
        g_pass.utf16 = toUtf16Le(password);
    }
    ~PasswordScope() { g_pass.clear(); }
};

// Abre e coleta as informações; usado por inspect, checkPassword e extract.
Status openArchive(Archive& a, const std::string& path, Info& info, std::string& error) {
    info = Info();
    const SRes res = a.open(path);
    if (res != SZ_OK) {
        if (!a.missingPart.empty()) {
            error = "Falta a parte " + a.missingPart + " deste 7z dividido. Ponha todas as partes na mesma pasta.";
            return Status::IoError;
        }
        if (!a.file.file) { error = "Não foi possível abrir o arquivo 7z."; return Status::IoError; }
        info.headerEncrypted = g_pass.asked;
        Status s = statusFor(res, g_pass.asked);
        if (g_pass.tooHard) s = Status::Unsupported;
        error = g_pass.tooHard ? "A proteção deste 7z pede mais rodadas de senha do que o console aguenta."
                               : messageFor(s);
        if (!g_pass.tooHard && !volumeStem(path).empty() && (s == Status::Corrupt || s == Status::IoError))
            error += " Confira se todas as partes (.001, .002...) estão na mesma pasta.";
        return s;
    }
    info.headerEncrypted = g_pass.asked;
    for (UInt32 i = 0; i < a.db.NumFiles; ++i) {
        if (SzArEx_IsDir(&a.db, i)) { ++info.dirs; continue; }
        ++info.files;
        const uint64_t size = SzArEx_GetFileSize(&a.db, i);
        info.totalBytes += size;
        if (size > info.maxFileBytes) info.maxFileBytes = size;
    }
    for (UInt32 fo = 0; fo < a.db.db.NumFolders; ++fo) {
        CSzFolder f;
        const Byte* data = nullptr;
        if (!a.folder(fo, f, data)) { error = messageFor(Status::Corrupt); return Status::Corrupt; }
        const Plan plan = planFolder(f);
        info.encrypted = info.encrypted || plan.encrypted;
        if (!plan.problem.empty() && info.supported) { info.supported = false; info.unsupported = plan.problem; }
        for (UInt32 c = 0; c < f.NumCoders; ++c) {
            const uint64_t d = dictionaryOf(f.Coders[c], data);
            if (d > info.dictionaryBytes) info.dictionaryBytes = d;
        }
    }
    info.encrypted = info.encrypted || info.headerEncrypted;
    return Status::Ok;
}

std::string joinPath(const std::string& a, const std::string& b) {
    return (!a.empty() && a.back() == '/') ? a + b : a + "/" + b;
}

bool mkdirs(const std::string& p) {
    size_t start = p.find(":/");
    start = start == std::string::npos ? 1 : start + 2;
    for (size_t i = start; i <= p.size(); i++) {
        if (i == p.size() || p[i] == '/') {
            const std::string sub = p.substr(0, i);
            if (sub.empty() || mkdir(sub.c_str(), 0777) == 0) continue;
            struct stat st;
            if (errno != EEXIST || lstat(sub.c_str(), &st) != 0 || !S_ISDIR(st.st_mode)) return false;
        }
    }
    return true;
}

}  // namespace

bool isSevenZipName(const std::string& name) {
    if (name.size() < 4) return false;
    std::string ext = name.substr(name.size() - 3);
    for (auto& c : ext) c = char(tolower(static_cast<unsigned char>(c)));
    return ext == ".7z" || !volumeStem(name).empty();
}

Status inspect(const std::string& path, const std::string& password, Info& out, std::string& error) {
    PasswordScope scope(password);
    Archive a;
    error.clear();
    const Status s = openArchive(a, path, out, error);
    if (s == Status::Ok && !out.supported) error = messageFor(Status::Unsupported, out.unsupported);
    return s;
}

// Proteção com rodadas demais não é senha errada: avisa em vez de pedir de novo.
static Status explainTooHard(Status s, std::string& error) {
    if (s == Status::WrongPassword && g_pass.tooHard) {
        error = "A proteção deste 7z pede mais rodadas de senha do que o console aguenta.";
        return Status::Unsupported;
    }
    return s;
}

static Status checkPasswordBody(const std::string& path, std::string& error) {
    Archive a;
    Info info;
    error.clear();
    Status s = openArchive(a, path, info, error);
    if (s != Status::Ok) return s;
    if (!info.supported) { error = messageFor(Status::Unsupported, info.unsupported); return Status::Unsupported; }
    for (UInt32 fo = 0; fo < a.db.db.NumFolders; ++fo) {
        CSzFolder f;
        const Byte* data = nullptr;
        if (!a.folder(fo, f, data) || !planFolder(f).encrypted) continue;
        // Decodifica o começo do bloco: com a chave errada o LZMA acusa erro
        // quase sempre nos primeiros bytes. O CRC no fim da extração confirma.
        SRes res = SZ_OK;
        std::unique_ptr<Stage> chain(a.chain(fo, res));
        if (!chain) { s = statusFor(res, true); error = messageFor(s); return s; }
        const uint64_t total = SzAr_GetFolderUnpackSize(&a.db.db, fo);
        std::vector<Byte> buf(size_t(total < (1u << 20) ? total : (1u << 20)));
        res = readFull(*chain, buf.data(), buf.size());
        if (res != SZ_OK) {
            s = res == SZ_ERROR_MEM ? Status::NoMemory : Status::WrongPassword;
            error = messageFor(s, s == Status::NoMemory ? sizeText(info.dictionaryBytes) : std::string());
            return s;
        }
        // Primeiro arquivo inteiro dentro do trecho lido: confere o CRC também.
        const UInt32 first = a.db.FolderToFile[fo];
        for (UInt32 i = first; i < a.db.NumFiles && a.db.FileToFolder[i] == fo; ++i) {
            const uint64_t size = SzArEx_GetFileSize(&a.db, i);
            const uint64_t at = a.db.UnpackPositions[i] - a.db.UnpackPositions[first];
            if (size == 0) continue;
            if (at + size <= buf.size() && SzBitWithVals_Check(&a.db.CRCs, i) &&
                CrcCalc(buf.data() + at, size_t(size)) != a.db.CRCs.Vals[i]) {
                error = messageFor(Status::WrongPassword);
                return Status::WrongPassword;
            }
            break;
        }
        return Status::Ok;
    }
    return Status::Ok;
}

Status checkPassword(const std::string& path, const std::string& password, std::string& error) {
    PasswordScope scope(password);
    return explainTooHard(checkPasswordBody(path, error), error);
}

static Status extractBody(const std::string& path, const std::string& destDir,
                          zx::Progress* progress, int& skipped, std::string& error, bool* createdDestination) {
    skipped = 0;
    error.clear();
    if (createdDestination) *createdDestination = false;
    Archive a;
    Info info;
    Status s = openArchive(a, path, info, error);
    if (s != Status::Ok) return s;
    if (!info.supported) { error = messageFor(Status::Unsupported, info.unsupported); return Status::Unsupported; }

    const auto slash = destDir.find_last_of('/');
    if (slash != std::string::npos && !mkdirs(destDir.substr(0, slash + 1))) {
        error = "Falha no cartão ao criar a pasta de destino.";
        return Status::IoError;
    }
    if (mkdir(destDir.c_str(), 0777) != 0) {
        error = errno == EEXIST ? "A pasta de destino já existe." : "Falha no cartão ao criar a pasta de destino.";
        return Status::IoError;
    }
    if (createdDestination) *createdDestination = true;

    std::vector<Byte> buf(1 << 20);
    std::vector<UInt16> name;
    std::unique_ptr<Stage> chain;
    UInt32 chainFolder = UInt32(-1);
    bool folderEncrypted = false;

    for (UInt32 i = 0; i < a.db.NumFiles; ++i) {
        const size_t len = SzArEx_GetFileNameUtf16(&a.db, i, nullptr);
        name.assign(len + 1, 0);
        SzArEx_GetFileNameUtf16(&a.db, i, name.data());
        std::string raw = utf16ToUtf8(name.data(), len);
        for (auto& c : raw) if (c == '\\') c = '/';
        std::vector<std::string> comps;
        const bool safe = sfm::security::safeComponents(raw, comps) && !comps.empty();
        std::string target = destDir;
        for (const auto& c : comps) target = joinPath(target, c);

        if (SzArEx_IsDir(&a.db, i)) {
            if (!safe) { ++skipped; continue; }
            if (!mkdirs(target)) { error = "Falha no cartão ao criar a pasta " + comps.back() + "."; return Status::IoError; }
            continue;
        }
        const uint64_t size = SzArEx_GetFileSize(&a.db, i);
        const UInt32 fo = a.db.FileToFolder[i];
        if (fo != UInt32(-1) && fo != chainFolder) {
            SRes res = SZ_OK;
            chain.reset(a.chain(fo, res));
            if (!chain) {
                s = statusFor(res, info.encrypted);
                error = messageFor(s, s == Status::NoMemory ? sizeText(info.dictionaryBytes) : std::string());
                return s;
            }
            CSzFolder f;
            const Byte* data = nullptr;
            folderEncrypted = a.folder(fo, f, data) && planFolder(f).encrypted;
            chainFolder = fo;
        }
        if (!safe) {
            // Caminho perigoso: lê e descarta, para o próximo arquivo do bloco começar no lugar certo.
            ++skipped;
            uint64_t left = size;
            while (left > 0) {
                const size_t n = size_t(left < buf.size() ? left : buf.size());
                const SRes res = readFull(*chain, buf.data(), n);
                if (res != SZ_OK) { s = statusFor(res, folderEncrypted); error = messageFor(s); return s; }
                left -= n;
            }
            continue;
        }
        const std::string parent = target.substr(0, target.find_last_of('/'));
        if (!mkdirs(parent)) { error = "Falha no cartão ao criar a pasta de " + comps.back() + "."; return Status::IoError; }
        struct stat existing;
        if (lstat(target.c_str(), &existing) == 0) { error = "Dois itens do 7z têm o mesmo nome: " + comps.back() + "."; return Status::IoError; }
        std::string part = target + ".sfm-part";
        int fd = open(part.c_str(), O_WRONLY | O_CREAT | O_EXCL, 0600);
        for (int n = 2; fd < 0 && errno == EEXIST && n < 50; ++n) {
            part = target + "." + std::to_string(n) + ".sfm-part";
            fd = open(part.c_str(), O_WRONLY | O_CREAT | O_EXCL, 0600);
        }
        if (fd < 0) { error = "Falha no cartão ao criar " + comps.back() + "."; return Status::IoError; }
        FILE* out = fdopen(fd, "wb");
        if (!out) { close(fd); remove(part.c_str()); error = "Falha no cartão ao criar " + comps.back() + "."; return Status::IoError; }

        UInt32 crc = CRC_INIT_VAL;
        uint64_t left = size;
        Status fileStatus = Status::Ok;
        while (left > 0) {
            const size_t n = size_t(left < buf.size() ? left : buf.size());
            const SRes res = readFull(*chain, buf.data(), n);
            if (res != SZ_OK) {
                fileStatus = statusFor(res, folderEncrypted);
                error = messageFor(fileStatus, fileStatus == Status::NoMemory ? sizeText(info.dictionaryBytes) : std::string());
                break;
            }
            crc = CrcUpdate(crc, buf.data(), n);
            if (fwrite(buf.data(), 1, n, out) != n) {
                fileStatus = Status::IoError;
                error = "Falha ao gravar (cartão cheio, ou limite de 4 GB por arquivo no formato FAT32).";
                break;
            }
            left -= n;
            if (progress && !progress->tick(n, comps.back().c_str())) { fileStatus = Status::Cancelled; error = "Cancelado."; break; }
        }
        if (fflush(out) != 0 || fsync(fileno(out)) != 0) {
            if (fileStatus == Status::Ok) { fileStatus = Status::IoError; error = "Falha ao gravar no cartão."; }
        }
        if (fclose(out) != 0 && fileStatus == Status::Ok) { fileStatus = Status::IoError; error = "Falha ao fechar o arquivo extraído."; }
        if (fileStatus == Status::Ok && SzBitWithVals_Check(&a.db.CRCs, i) && CRC_GET_DIGEST(crc) != a.db.CRCs.Vals[i]) {
            fileStatus = folderEncrypted ? Status::WrongPassword : Status::Corrupt;
            error = folderEncrypted ? messageFor(Status::WrongPassword)
                                    : "O arquivo \"" + comps.back() + "\" está corrompido dentro do 7z.";
        }
        if (fileStatus != Status::Ok) {
            remove(part.c_str());
            sfm_diag::event(sfm_diag::Level::Error, "7Z", "extrair", 0, comps.back());
            return fileStatus;
        }
        if (lstat(target.c_str(), &existing) == 0 || rename(part.c_str(), target.c_str()) != 0) {
            remove(part.c_str());
            error = "Falha no cartão ao dar o nome final a " + comps.back() + ".";
            return Status::IoError;
        }
    }
    return Status::Ok;
}

Status extract(const std::string& path, const std::string& destDir, const std::string& password,
               zx::Progress* progress, int& skipped, std::string& error, bool* createdDestination) {
    PasswordScope scope(password);
    return explainTooHard(extractBody(path, destDir, progress, skipped, error, createdDestination), error);
}

}  // namespace sfm::sevenz

// Chamado pelo 7zDec.c (SzAr_DecodeFolder) para pastas com AES, como o
// cabeçalho protegido. Devolve 1 quando cuidou da pasta.
extern "C" int Sfm7z_FolderHook(const CSzAr* p, UInt32 folderIndex, const CSzFolder* folder, const Byte* codersData,
                                ILookInStreamPtr inStream, UInt64 startPos, Byte* outBuffer, size_t outSize, SRes* res) {
    using namespace sfm::sevenz;
    bool aes = false;
    for (UInt32 i = 0; i < folder->NumCoders; ++i) aes = aes || folder->Coders[i].MethodID == kAes;
    if (!aes) return 0;
    std::unique_ptr<Stage> chain(buildChain(*folder, codersData, p->CoderUnpackSizes + p->FoToCoderUnpackSizes[folderIndex],
                                            p->PackPositions + p->FoStartPackStreamIndex[folderIndex], inStream, startPos, *res));
    if (!chain) return 1;
    *res = readFull(*chain, outBuffer, outSize);
    return 1;
}
