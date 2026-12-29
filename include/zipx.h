// ZIP: extrair e compactar (usa a biblioteca miniz, domínio público)
#pragma once
#include <stdint.h>
#include <string>
#include <vector>

namespace zx {

// bytes = quantidade processada agora; name = item atual. Retorne false para cancelar.
struct Progress {
    virtual bool tick(uint64_t bytes, const char* name) = 0;
    virtual ~Progress() {}
};

struct Info {
    uint64_t totalBytes = 0;  // tamanho descompactado
    uint64_t maxFileBytes = 0;  // maior arquivo descompactado (limite FAT32)
    uint32_t files = 0;
    uint32_t dirs = 0;
    bool encrypted = false;   // tem itens protegidos por senha
};

std::string lastError();

bool inspect(const std::string& zipPath, Info& out);
// Extrai para destDir NOVO; recusa destino existente. createdDestination informa posse
// para limpeza pela UI, inclusive em falhas. skipped recebe quantos itens foram ignorados
// (caminhos perigosos, protegidos por senha ou formato não suportado).
// password: senha para os itens protegidos (ZipCrypto ou AES do WinZip). Vazia =
// itens com senha são pulados e contados em skipped.
bool extract(const std::string& zipPath, const std::string& destDir, Progress* pr, int& skipped, bool* createdDestination = nullptr,
             const std::string& password = std::string());
// true quando o último extract parou porque a senha não confere.
bool lastWrongPassword();
// Confere a senha no primeiro item protegido sem extrair: 1 confere, 0 não, -1 sem como conferir.
int checkPassword(const std::string& zipPath, const std::string& password);
// Compacta os caminhos (arquivos ou pastas) em zipPath. level: 0 = sem compressão, 1 = rápido, 6 = normal.
bool compress(const std::vector<std::string>& paths, const std::string& zipPath, int level, Progress* pr);

}  // namespace zx
