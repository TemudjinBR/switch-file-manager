#pragma once
// Arquivo grande no microSD: acima de 4 GiB - 1 byte o FAT32 não guarda um
// arquivo único. No Switch, o arquivo é criado como "arquivo de concatenação"
// (pasta com o bit de arquivo e partes de até 4 GiB), que o sistema e os apps
// enxergam como um arquivo só. No host, é um arquivo comum.
#include <cstdint>

namespace sfm::storage {
// Cria o arquivo (falha com errno = EEXIST se já existir) e o abre com flags
// (sem O_CREAT/O_EXCL). Devolve o descritor, ou -1 com errno.
int createLargeFile(const char* path, int flags);
inline constexpr std::uint64_t kSingleFileMax = 0xFFFFFFFFull;
} // namespace sfm::storage
