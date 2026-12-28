// Switch File Manager — conferir NSP/NSZ/XCI/XCZ antes de instalar.
// Cada NCA leva no nome os 16 primeiros bytes do seu SHA-256 (ID do conteúdo):
// o app recalcula o hash e compara, sem precisar de chaves. NCZ (comprimido)
// tem o hash do conteúdo descomprimido: nele só a estrutura é conferida.
#pragma once
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace sfm::games {

struct VerifyResult {
    bool ok = false;           // tudo o que pôde ser conferido está certo
    bool cancelled = false;
    std::size_t checked = 0;   // NCAs com hash conferido
    std::size_t structural = 0;// NCZs só com estrutura conferida
    std::vector<std::string> problems;
};

// `progress(feitos, total)`; falso cancela.
VerifyResult verifyPackage(const std::string& path,
                           const std::function<bool(std::uint64_t, std::uint64_t)>& progress);

} // namespace sfm::games
