#pragma once
// Conferência dos cabeçalhos PFS0/HFS0 (NSP, XCI) antes de usar os números
// que vêm do arquivo. O arquivo pode vir do celular, de um link, do cabo USB
// ou da rede: um cabeçalho corrompido ou montado de má-fé não pode fazer o
// app reservar gigabytes de memória nem ler fora da tabela de nomes.
// Mesmos limites usados na conferência de pacotes (src/install/package_verify.cpp).
#include <cstdint>
#include <cstring>
#include <stdexcept>
#include <string>
#include <vector>

namespace tin::install::check {

inline constexpr std::uint32_t kMaxFiles = 10000;
inline constexpr std::uint32_t kMaxStrings = 4u << 20;

// Confere magia e limites do cabeçalho base. Devolve o tamanho restante
// (entradas + tabela de nomes) que pode ser lido com segurança.
inline std::size_t remainingSize(std::uint32_t magic, std::uint32_t expectedMagic, std::uint32_t numFiles,
                                 std::uint32_t stringTableSize, std::size_t entrySize, const char* what) {
    if (magic != expectedMagic) throw std::runtime_error(std::string(what) + ": cabeçalho inválido (arquivo corrompido?)");
    if (numFiles == 0 || numFiles > kMaxFiles)
        throw std::runtime_error(std::string(what) + ": número de partes inválido (arquivo corrompido?)");
    if (stringTableSize == 0 || stringTableSize > kMaxStrings)
        throw std::runtime_error(std::string(what) + ": tabela de nomes inválida (arquivo corrompido?)");
    return std::size_t(numFiles) * entrySize + stringTableSize;
}

// Confere que cada nome começa dentro da tabela e termina (byte zero) dentro
// dela. `entryNameOffset` é a posição de stringTableOffset dentro da entrada.
inline void names(const std::vector<std::uint8_t>& bytes, std::size_t baseSize, std::uint32_t numFiles,
                  std::uint32_t stringTableSize, std::size_t entrySize, std::size_t entryNameOffset, const char* what) {
    const std::size_t tableStart = baseSize + std::size_t(numFiles) * entrySize;
    if (bytes.size() < tableStart + stringTableSize)
        throw std::runtime_error(std::string(what) + ": cabeçalho cortado (arquivo incompleto?)");
    for (std::uint32_t i = 0; i < numFiles; ++i) {
        std::uint32_t offset = 0;
        std::memcpy(&offset, bytes.data() + baseSize + std::size_t(i) * entrySize + entryNameOffset, sizeof offset);
        if (offset >= stringTableSize ||
            !std::memchr(bytes.data() + tableStart + offset, 0, stringTableSize - offset))
            throw std::runtime_error(std::string(what) + ": nome de parte inválido (arquivo corrompido?)");
    }
}

} // namespace tin::install::check
