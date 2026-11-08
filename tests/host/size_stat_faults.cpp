// Só o harness frontend liga este shim. Não representa um erro provado no libnx.
#include <cerrno>
#include <cstdlib>
#include <string>
#include <sys/stat.h>
extern "C" int __real_stat(const char *, struct stat *);
extern "C" int __wrap_stat(const char *path, struct stat *info) {
    int rc = __real_stat(path, info);
    if (rc == 0 && S_ISREG(info->st_mode) && std::getenv("SFM_TEST_SIZE_STALE_STAT") &&
        std::string(path).find("/tamanhos/") != std::string::npos)
        info->st_size = 0;
    return rc;
}
