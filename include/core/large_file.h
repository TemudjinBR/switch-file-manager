#pragma once
#include <cstdint>
#include <string>
// Arquivo único acima do limite do FAT32 (4 GiB - 1 byte). O app não detecta
// o formato do cartão (libnx não expõe isso de forma confiável): avisa o
// usuário e deixa ele decidir, em vez de bloquear. A preferência de não
// mostrar o aviso fica em config/aviso-arquivo-grande.txt ("ocultar"/"mostrar").
namespace sfm::largefile {
inline constexpr uint64_t kFat32MaxFile = 0xFFFFFFFFull;
inline bool exceedsFat32(uint64_t size) { return size > kFat32MaxFile; }
inline bool shouldWarn(uint64_t size, bool suppressed) {
    return exceedsFat32(size) && !suppressed;
}
inline bool parseSuppressed(const std::string &content) {
    return content.find("ocultar") != std::string::npos;
}
inline const char *serializeSuppressed(bool suppressed) {
    return suppressed ? "ocultar\n" : "mostrar\n";
}
inline constexpr const char *kTitle = "Arquivo maior que 4 GiB";
inline constexpr const char *kText =
    "Este arquivo tem mais de 4 GiB. Ele é seguro em cartões exFAT, mas "
    "pode falhar ou corromper dados em FAT32. Deseja continuar?";
} // namespace sfm::largefile
