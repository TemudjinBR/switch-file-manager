// Simula somente a exclusividade de abertura para escrita do FS do Switch.
#include <cerrno>
#include <cstdarg>
#include <cstdlib>
#include <fcntl.h>
#include <map>
#include <mutex>
#include <string>
#include <unistd.h>
namespace {
std::mutex lock;
std::map<int, std::string> writers;
} // namespace
extern "C" int __real_open(const char *, int, ...);
extern "C" int __real_close(int);
extern "C" int __wrap_open(const char *path, int flags, ...) {
    mode_t mode = 0;
    if (flags & O_CREAT) {
        va_list ap;
        va_start(ap, flags);
        mode = va_arg(ap, int);
        va_end(ap);
    }
    std::lock_guard<std::mutex> guard(lock);
    if (std::string(path).find(".sfm-migrating-") != std::string::npos) {
        for (const auto &entry : writers)
            if (entry.second == path) {
                errno = EACCES;
                return -1;
            }
    }
    int fd = __real_open(path, flags, mode);
    if (fd >= 0 && (flags & O_ACCMODE) != O_RDONLY)
        writers[fd] = path;
    return fd;
}
extern "C" int __wrap_close(int fd) {
    std::lock_guard<std::mutex> guard(lock);
    writers.erase(fd);
    return __real_close(fd);
}
