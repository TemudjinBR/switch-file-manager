// Testes no computador do leitor de 7z e do ZIP com senha.
#include "archives/sevenz.h"
#include "zipx.h"
#include <iostream>
#include <string>

namespace {
struct Count : zx::Progress {
    uint64_t bytes = 0;
    long cancelAfter = -1;
    bool tick(uint64_t n, const char*) override {
        bytes += n;
        return cancelAfter < 0 || bytes < uint64_t(cancelAfter);
    }
};
}

int main(int argc, char** argv) {
    namespace sz = sfm::sevenz;
    if (argc < 3) return 2;
    const std::string cmd = argv[1];
    std::string error;
    if (cmd == "7z-inspect") {
        sz::Info info;
        const auto s = sz::inspect(argv[2], argc > 3 ? argv[3] : "", info, error);
        std::cout << "status=" << int(s) << " files=" << info.files << " dirs=" << info.dirs << " total=" << info.totalBytes
                  << " max=" << info.maxFileBytes << " encrypted=" << info.encrypted << " header=" << info.headerEncrypted
                  << " supported=" << info.supported << " method=" << info.unsupported << " dict=" << info.dictionaryBytes
                  << "\n" << error << "\n";
        return 0;
    }
    if (cmd == "7z-check" && argc == 4) {
        const auto s = sz::checkPassword(argv[2], argv[3], error);
        std::cout << "status=" << int(s) << "\n" << error << "\n";
        return 0;
    }
    if ((cmd == "7z-extract" || cmd == "7z-cancel") && argc >= 4) {
        Count progress;
        if (cmd == "7z-cancel") progress.cancelAfter = 200000;
        int skipped = 0;
        bool created = false;
        const auto s = sz::extract(argv[2], argv[3], argc > 4 ? argv[4] : "", &progress, skipped, error, &created);
        std::cout << "status=" << int(s) << " skipped=" << skipped << " created=" << created << " bytes=" << progress.bytes
                  << "\n" << error << "\n";
        return s == sz::Status::Ok ? 0 : 1;
    }
    if (cmd == "zip-check" && argc == 4) {
        std::cout << "check=" << zx::checkPassword(argv[2], argv[3]) << "\n";
        return 0;
    }
    if (cmd == "zip-extract" && argc >= 4) {
        Count progress;
        int skipped = 0;
        bool created = false;
        const bool ok = zx::extract(argv[2], argv[3], &progress, skipped, &created, argc > 4 ? argv[4] : "");
        std::cout << "ok=" << ok << " skipped=" << skipped << " wrong=" << zx::lastWrongPassword()
                  << " bytes=" << progress.bytes << "\n" << zx::lastError() << "\n";
        return ok ? 0 : 1;
    }
    return 2;
}
