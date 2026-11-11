#include "storage/migration.h"
#include "core/paths.h"
#include <iostream>
int main(int argc, char **argv) {
    if (argc > 1 && std::string(argv[1]) == "retire") {
        sfm::paths::setExecutable(argc > 2 ? argv[2] : sfm::paths::kMainNro);
        std::string error;
        bool ok = sfm::migration::retireLegacyExecutables(error);
        std::cout << error;
        return ok ? 0 : 1;
    }
    bool phases = argc > 1 && (std::string(argv[1]) == "phases" || std::string(argv[1]) == "phases-fail");
    if (phases && std::string(argv[1]) == "phases-fail")
        sfm::migration::testFault("gravar-copia", 5);
    if (argc > 1 && !phases)
        sfm::migration::testFault(argv[1], argc > 2 ? atoi(argv[2]) : 5, argc > 3);
    auto r = sfm::migration::run(false, {},
                                 phases ? sfm::migration::Reporter([](const sfm::migration::Phase &p) {
                                     std::cout << p.name << "|" << p.completed << "|" << p.total << "\n";
                                 })
                                        : sfm::migration::Reporter{});
    std::cout << r.ready << " " << r.code << " " << r.stage << " " << r.detail;
    return r.ready ? 0 : 1;
}
