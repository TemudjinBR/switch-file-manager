#include "security/oauth.h"
#include <array>
#include <cstdint>
#include <cstring>
#include <vector>
#ifdef HOST_TEST
#include <sys/random.h>
#include <cerrno>
#if defined(__ANDROID__)
#include <cstdio>
// bionic (termux) não declara getrandom em <sys/random.h> (SDK mínimo 24):
// função local equivalente lendo /dev/urandom. Fora do Android, o
// getrandom do cabeçalho continua sendo usado; no Switch nem este bloco
// nem o getrandom existem (ramo #else do csrng).
static ssize_t getrandom(void* data, size_t len, unsigned) {
    FILE* f = fopen("/dev/urandom", "rb");
    if (!f) return -1;
    const size_t n = fread(data, 1, len, f);
    fclose(f);
    return ssize_t(n);
}
#endif
#else
#include <switch.h>
#endif

namespace sfm::oauth {
namespace {
std::string base64url(const uint8_t* data, size_t size) {
    const char* alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";
    std::string out;
    unsigned bits = 0, count = 0;
    for (size_t i = 0; i < size; ++i) {
        bits = (bits << 8) | data[i]; count += 8;
        while (count >= 6) { count -= 6; out += alphabet[(bits >> count) & 63]; }
    }
    if (count) out += alphabet[(bits << (6 - count)) & 63];
    return out;
}
#ifdef HOST_TEST
// SHA-256 portátil para testar o protocolo sem depender do serviço criptográfico libnx.
uint32_t rotate(uint32_t x, unsigned n) { return (x >> n) | (x << (32 - n)); }
std::array<uint8_t, 32> hash(const std::string& value) {
    constexpr uint32_t k[64] = {
        0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
        0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
        0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
        0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
        0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
        0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
        0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
        0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
    uint32_t h[8] = {0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
    std::vector<uint8_t> data(value.begin(), value.end());
    data.push_back(0x80);
    while (data.size() % 64 != 56) data.push_back(0);
    uint64_t length = static_cast<uint64_t>(value.size()) * 8;
    for (int i = 7; i >= 0; --i) data.push_back(static_cast<uint8_t>(length >> (8 * i)));
    for (size_t off = 0; off < data.size(); off += 64) {
        uint32_t w[64];
        for (unsigned i = 0; i < 16; ++i) {
            const auto* p = data.data() + off + i * 4;
            w[i] = (uint32_t(p[0]) << 24) | (uint32_t(p[1]) << 16) | (uint32_t(p[2]) << 8) | p[3];
        }
        for (unsigned i = 16; i < 64; ++i) {
            uint32_t a = rotate(w[i-15],7) ^ rotate(w[i-15],18) ^ (w[i-15] >> 3);
            uint32_t b = rotate(w[i-2],17) ^ rotate(w[i-2],19) ^ (w[i-2] >> 10);
            w[i] = w[i-16] + a + w[i-7] + b;
        }
        uint32_t a=h[0],b=h[1],c=h[2],d=h[3],e=h[4],f=h[5],g=h[6],j=h[7];
        for (unsigned i = 0; i < 64; ++i) {
            uint32_t t1=j+(rotate(e,6)^rotate(e,11)^rotate(e,25))+((e&f)^(~e&g))+k[i]+w[i];
            uint32_t t2=(rotate(a,2)^rotate(a,13)^rotate(a,22))+((a&b)^(a&c)^(b&c));
            j=g;g=f;f=e;e=d+t1;d=c;c=b;b=a;a=t1+t2;
        }
        h[0]+=a;h[1]+=b;h[2]+=c;h[3]+=d;h[4]+=e;h[5]+=f;h[6]+=g;h[7]+=j;
    }
    std::array<uint8_t,32> result{};
    for (unsigned i = 0; i < 8; ++i) for (unsigned j = 0; j < 4; ++j)
        result[i*4+j] = static_cast<uint8_t>(h[i] >> (24-j*8));
    return result;
}
#endif
}
bool randomToken(std::string& out) {
    uint8_t data[32];
#ifdef HOST_TEST
    size_t offset = 0;
    while (offset < sizeof data) {
        ssize_t n = getrandom(data + offset, sizeof data - offset, 0);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) return false;
        offset += static_cast<size_t>(n);
    }
#else
    Result rc = csrngInitialize();
    if (R_FAILED(rc)) return false;
    rc = csrngGetRandomBytes(data, sizeof data);
    csrngExit();
    if (R_FAILED(rc)) return false;
#endif
    out = base64url(data, sizeof data);
    return true;
}
std::string challenge(const std::string& verifier) {
#ifdef HOST_TEST
    auto digest = hash(verifier);
    return base64url(digest.data(), digest.size());
#else
    uint8_t digest[32];
    sha256CalculateHash(digest, verifier.data(), verifier.size());
    return base64url(digest, sizeof digest);
#endif
}
}
