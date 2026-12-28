// Switch File Manager — criptografia usada na instalação de NCAs.
// Escrito para o SFM sobre as APIs do libnx (AES, SPL) e mbedtls (RSA-PSS).
// Mantém os nomes usados pelo código importado do Tinfoil/TinWoo.
#pragma once
#include <stddef.h>
#include <string.h>
#include <switch.h>

#define RSA_2048_BYTES 0x100

namespace Crypto {
// Módulo público fixo que assina o cabeçalho de todo NCA oficial (assinatura 0).
extern const unsigned char NCAHeaderSignature[RSA_2048_BYTES];

// Confere assinatura RSA-2048-PSS/SHA-256 com expoente 65537.
bool rsa2048PssVerify(const void* data, size_t len, const unsigned char* signature, const unsigned char* modulus);

// Chave de cabeçalho NCA derivada pelo SPL do próprio console (nenhuma chave embutida).
class Keys {
  public:
    Keys();
    u8 headerKey[0x20] = {};
};

template <class T> T swapEndian(T value) {
    T result;
    const u8* src = reinterpret_cast<const u8*>(&value);
    u8* dst = reinterpret_cast<u8*>(&result);
    for (size_t i = 0; i < sizeof(T); ++i) dst[i] = src[sizeof(T) - 1 - i];
    return result;
}

// Contador AES-CTR de 16 bytes: metade alta = nonce da seção, metade baixa = bloco.
class AesCtr {
  public:
    AesCtr() = default;
    explicit AesCtr(u64 nonce) : m_high(swapEndian(nonce)) {}
    u64& high() { return m_high; }
    u64& low() { return m_low; }

  private:
    u64 m_high = 0;
    u64 m_low = 0;
};

class Aes128Ctr {
  public:
    Aes128Ctr(const u8* key, const AesCtr& iv) : m_counter(iv) {
        aes128CtrContextCreate(&m_ctx, key, &m_counter);
        seek(0);
    }
    void seek(u64 offset) {
        m_counter.low() = swapEndian(offset >> 4);
        aes128CtrContextResetCtr(&m_ctx, &m_counter);
    }
    void encrypt(void* dst, const void* src, size_t len) { aes128CtrCrypt(&m_ctx, dst, src, len); }
    void decrypt(void* dst, const void* src, size_t len) { encrypt(dst, src, len); }

  private:
    AesCtr m_counter;
    Aes128CtrContext m_ctx;
};

// AES-128-XTS por setor, com numeração de setor big-endian (formato Nintendo).
class AesXtr {
  public:
    AesXtr(const u8* key, bool encryptor) { aes128XtsContextCreate(&m_ctx, key, key + 0x10, encryptor); }
    void encrypt(void* dst, const void* src, size_t len, size_t sector, size_t sectorSize) {
        run(dst, src, len, sector, sectorSize, true);
    }
    void decrypt(void* dst, const void* src, size_t len, size_t sector, size_t sectorSize) {
        run(dst, src, len, sector, sectorSize, false);
    }

  private:
    void run(void* dst, const void* src, size_t len, size_t sector, size_t sectorSize, bool enc) {
        u8* out = static_cast<u8*>(dst);
        const u8* in = static_cast<const u8*>(src);
        for (size_t done = 0; done < len; done += sectorSize, ++sector) {
            aes128XtsContextResetSector(&m_ctx, sector, true);
            if (enc)
                aes128XtsEncrypt(&m_ctx, out + done, in + done, sectorSize);
            else
                aes128XtsDecrypt(&m_ctx, out + done, in + done, sectorSize);
        }
    }
    Aes128XtsContext m_ctx;
};
} // namespace Crypto
