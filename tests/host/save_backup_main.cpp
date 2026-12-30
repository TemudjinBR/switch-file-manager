// Teste de host da parte portátil do backup de saves.
#include "games/save_backup.h"
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dirent.h>
#include <string>
using namespace sfm::games;

// Simula uma pasta que o sistema não deixa ler (sem permissão, cartão com
// erro): SFM_FAIL_DIR=trecho faz opendir falhar para caminhos com esse trecho.
extern "C" DIR* __real_opendir(const char* path);
extern "C" DIR* __wrap_opendir(const char* path) {
    const char* fail = std::getenv("SFM_FAIL_DIR");
    if (fail && *fail && std::strstr(path, fail)) { errno = EACCES; return nullptr; }
    return __real_opendir(path);
}
int main(int argc, char** argv) {
    if (argc < 2) return 2;
    const std::string mode = argv[1];
    std::string error;
    if (mode == "names") {
        std::printf("[%s]\n[%s]\n[%s]\n[%s]\n", safeFolderName("Zelda: Tears/of \"Kingdom\"?").c_str(),
                    backupGameFolder("Mario Kart 8", 0x0100152000022000ull).c_str(), backupGameFolder("", 1).c_str(),
                    safeFolderName("  ..oculto. ").c_str());
        std::printf("[%s]\n", backupStamp(0).c_str());
        return 0;
    }
    if (mode == "copy") {
        int commits = 0, ticks = 0;
        const bool ok = copyTree(argv[2], argv[3], [&](std::uint64_t, std::uint64_t, const std::string&) { ++ticks; return true; },
                                 [&] { ++commits; return true; }, error);
        std::printf("ok=%d commits=%d ticks>0=%d err=%s\n", ok, commits, ticks > 0, error.c_str());
        return 0;
    }
    if (mode == "cancel") {
        const bool ok = copyTree(argv[2], argv[3], [&](std::uint64_t, std::uint64_t, const std::string&) { return false; }, {}, error);
        std::printf("ok=%d err=%s\n", ok, error.c_str());
        return 0;
    }
    if (mode == "refuse") {
        const bool ok = copyTree(argv[2], argv[3], {}, [] { return false; }, error);
        std::printf("ok=%d err=%s\n", ok, error.c_str());
        return 0;
    }
    if (mode == "clear") {
        std::printf("ok=%d\n", clearTree(argv[2], error));
        return 0;
    }
    if (mode == "list") {
        for (const auto& b : listBackups(argv[2])) std::printf("%s\n", b.c_str());
        return 0;
    }
    return 2;
}
