// Reproduz a reabertura por caminho de fsdev_stat (libnx 4.12.0),
// que pode ser recusada enquanto o parcial está aberto para escrita.
#include <cerrno>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <fcntl.h>
#include <map>
#include <mutex>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
static std::map<int, std::string> writers;
static std::mutex writersLock;
extern "C" int __real_open(const char *, int, ...);
extern "C" int __real_close(int);
extern "C" int __real_lstat(const char *, struct stat *);
extern "C" int __real_fstat(int, struct stat *);
extern "C" int __wrap_open(const char *path, int flags, ...) {
    mode_t mode = 0;
    if (flags & O_CREAT) {
        va_list a;
        va_start(a, flags);
        mode = va_arg(a, int);
        va_end(a);
    }
    int fd = __real_open(path, flags, mode);
    if (fd >= 0 && (flags & (O_WRONLY | O_RDWR))) {
        std::lock_guard<std::mutex> guard(writersLock);
        writers[fd] = path;
    }
    return fd;
}
extern "C" int __wrap_close(int fd) {
    {
        std::lock_guard<std::mutex> guard(writersLock);
        writers.erase(fd);
    }
    return __real_close(fd);
}
extern "C" int __wrap_lstat(const char *path, struct stat *info) {
    std::lock_guard<std::mutex> guard(writersLock);
    if (std::getenv("SFM_TEST_FSDEV_EXCLUSIVE") && std::string(path).find("/partial-") != std::string::npos)
        for (const auto &p : writers)
            if (p.second == path) {
                errno = EACCES;
                return -1;
            }
    return __real_lstat(path, info);
}
extern "C" int __wrap_fstat(int fd, struct stat *info) {
    std::lock_guard<std::mutex> guard(writersLock);
    if (std::getenv("SFM_TEST_PARTIAL_FSTAT_ERROR") && writers.count(fd) &&
        writers[fd].find("/partial-") != std::string::npos) {
        errno = std::atoi(std::getenv("SFM_TEST_PARTIAL_FSTAT_ERROR"));
        return -1;
    }
    if (std::getenv("SFM_TEST_SIZE_FSTAT_ERROR")) {
        char link[64], path[4096]{};
        snprintf(link, sizeof link, "/proc/self/fd/%d", fd);
        ssize_t length = readlink(link, path, sizeof(path) - 1);
        if (length > 0 && std::string(path, size_t(length)).find("/tamanhos/e-2m.bin") != std::string::npos) {
            errno = EACCES;
            return -1;
        }
    }
    return __real_fstat(fd, info);
}
