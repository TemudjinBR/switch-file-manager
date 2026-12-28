// Teste de host da conferência de pacotes: imprime ok/checked/structural/problemas.
#include "games/package_verify.h"
#include <cstdio>
int main(int argc, char** argv) {
    if (argc < 2) return 2;
    int calls = 0;
    auto r = sfm::games::verifyPackage(argv[1], [&](std::uint64_t done, std::uint64_t total) {
        ++calls;
        return !(argc > 2 && done * 2 >= total); // com 2º argumento: cancela no meio
    });
    std::printf("ok=%d cancelled=%d checked=%zu structural=%zu problems=%zu\n", r.ok, r.cancelled, r.checked,
                r.structural, r.problems.size());
    for (const auto& p : r.problems) std::printf("P:%s\n", p.c_str());
    return 0;
}
