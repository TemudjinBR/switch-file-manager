// Teste de host do RAR em várias partes (0.14.0) com a UnRAR oficial.
// Partes de teste: tests/rar/fixtures (origem no README da pasta).
#include "rar_preflight.h"
#include "rar_extract.h"
#include <cassert>
#include <cstdio>
#include <iostream>
using namespace sfm::restore;
static uint64_t now() { static uint64_t t = 0; return ++t * 500; }
static bool panel(sfm::ui::ExtractionStatus, void*) { return true; }
int main(int argc, char** argv) {
    std::string base = argv[1];
    fs::path out = argv[2];
    for (const char* first : {"/m5.part01.rar"}) {
        auto info = sfm::rar::inspect(base + first);
        std::cout << first << " status=" << int(info.status) << " multi=" << info.multipart << " files=" << info.files
                  << " bytes=" << info.bytes << std::endl;
        assert(info.status == sfm::rar::Status::Ok && info.multipart && info.files >= 1);
        auto r = restoreRar(base + first, out, std::string("x") + (first + 2), nullptr, info.bytes, now, panel, nullptr);
        std::cout << " extract=" << int(r) << std::endl;
        assert(r == Result::Ok);
    }
    auto second = sfm::rar::inspect(base + "/m5.part03.rar");
    std::cout << "part03 status=" << int(second.status) << std::endl;
    assert(second.status == sfm::rar::Status::NotFirstPart);
    auto missing = sfm::rar::inspect(base + "/falta/m5.part01.rar");
    std::cout << "missing status=" << int(missing.status) << std::endl;
    assert(missing.status == sfm::rar::Status::MissingPart);
    auto r2 = restoreRar(base + "/falta/m5.part01.rar", out, "falta", nullptr, 510280, now, panel, nullptr);
    std::cout << "missing extract=" << int(r2) << std::endl;
    assert(r2 == Result::MissingPart);
    std::cout << "ok" << std::endl;
}
