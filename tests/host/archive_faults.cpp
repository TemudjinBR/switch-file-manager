// Falhas POSIX locais; sem SD/contas reais. Não integra o executável do Switch.
#include <cstdio>
#include <cstdlib>
#include <cerrno>
#include <cstring>
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
static bool fired = false;
static bool fault(const char* stage) {
    const char* value = std::getenv("SFM_ARCHIVE_FAULT");
    if (fired || !value || std::strcmp(value, stage)) return false;
    fired = true;
    return true;
}
static bool writable(FILE* f) {
    int fd = fileno(f);
    return fd > 2 && (fcntl(fd, F_GETFL) & O_ACCMODE) != O_RDONLY;
}
extern "C" int __real_fflush(FILE*);
extern "C" int __real_fclose(FILE*);
extern "C" dirent* __real_readdir(DIR*);
extern "C" int __real_closedir(DIR*);
extern "C" int __wrap_fflush(FILE* f) {
    int result = __real_fflush(f);
    if (f && writable(f) && fault("flush")) { errno = ENOSPC; return EOF; }
    return result;
}
extern "C" int __wrap_fclose(FILE* f) {
    bool fail = writable(f) && fault("close");
    int result = __real_fclose(f);
    if (fail) { errno = EIO; return EOF; }
    return result;
}
extern "C" dirent* __wrap_readdir(DIR* d) {
    if (fault("readdir")) { errno = EIO; return nullptr; }
    return __real_readdir(d);
}
extern "C" int __wrap_closedir(DIR* d) {
    int result = __real_closedir(d);
    if (fault("closedir")) { errno = EIO; return -1; }
    return result;
}

extern "C" int __real_mkdir(const char*, mode_t);
extern "C" int __wrap_mkdir(const char* path, mode_t mode) {
    const size_t n = std::strlen(path);
    // fsdev usa raiz com barra; não tentar criar o nome de dispositivo "sdmc:".
    if (n && path[n - 1] == ':' && fault("fsdev-root")) { errno = EINVAL; return -1; }
    return __real_mkdir(path, mode);
}

extern "C" int __real_fstat(int, struct stat*);
extern "C" int __wrap_fstat(int fd, struct stat* st) {
    int result = __real_fstat(fd, st);
    const char* mode = std::getenv("SFM_ARCHIVE_FAULT");
    if (!result && mode && !std::strcmp(mode, "identity-unavailable")) {
        st->st_ino = 0; st->st_dev = 0;
    }
    return result;
}

extern "C" int __real_fsync(int);
extern "C" int __wrap_fsync(int fd) {
    if (fd > 2 && fault("fsync")) { errno = EIO; return -1; }
    return __real_fsync(fd);
}
