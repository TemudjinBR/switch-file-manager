// Falhas de filesystem exclusivamente em fixtures HOST_TEST, nunca no Switch.
#include <atomic>
#include <cassert>
#include <cerrno>
#include <cstdarg>
#include <cstdlib>
#include <fcntl.h>
#include <string>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <unistd.h>
static std::string publishedPath;
static std::atomic<bool> published{false}, consumed{false};
static std::atomic<int> checking{-1};
static std::string fault() {
    const char *v = std::getenv("SFM_FTP_STORAGE_FAULT");
    return v ? v : "";
}
extern "C" long __real_syscall(long, ...);
extern "C" int __real_open(const char *, int, ...);
extern "C" int __real_fstat(int, struct stat *);
extern "C" int __real_stat(const char *, struct stat *);
extern "C" int __real_lstat(const char *, struct stat *);
extern "C" ssize_t __real_read(int, void *, size_t);
extern "C" int __real_close(int);
extern "C" long __wrap_syscall(long n, ...) {
    assert(n == SYS_renameat2);
    va_list a;
    va_start(a, n);
    int fromfd = va_arg(a, int);
    const char *from = va_arg(a, const char *);
    int tofd = va_arg(a, int);
    const char *to = va_arg(a, const char *);
    unsigned flags = va_arg(a, unsigned);
    va_end(a);
    std::string src = from, dst = to, mode = fault();
    bool part = src.size() >= 9 && src.substr(src.size() - 9) == ".sfm-part";
    bool backup = dst.find(".sfm-backup") != std::string::npos;
    if ((part && mode == "rename-error") || (backup && mode == "backup-error")) {
        errno = EIO;
        return -1;
    }
    if ((part && mode == "rename-noop") || (backup && mode == "backup-noop"))
        return 0;
    long rc = __real_syscall(n, fromfd, from, tofd, to, flags);
    if (rc == 0 && ((part && (mode == "rename-corrupt" || mode == "rename-short")) ||
                    (backup && mode == "backup-corrupt"))) {
        int fd = __real_open(to, O_WRONLY);
        assert(fd >= 0);
        if (mode == "rename-short")
            assert(ftruncate(fd, 1) == 0);
        else {
            const char byte = '!';
            assert(pwrite(fd, &byte, 1, 0) == 1);
        }
        assert(__real_close(fd) == 0);
    }
    if (rc == 0 && part) {
        publishedPath = dst;
        published = true;
    }
    return rc;
}
extern "C" int __wrap_open(const char *path, int flags, ...) {
    mode_t mode = 0;
    if (flags & O_CREAT) {
        va_list a;
        va_start(a, flags);
        mode = va_arg(a, int);
        va_end(a);
    }
    bool target = published && path == publishedPath && (flags & O_ACCMODE) == O_RDONLY;
    if (target && fault() == "post-open" && !consumed.exchange(true)) {
        errno = EACCES;
        return -1;
    }
    int fd = __real_open(path, flags, mode);
    if (target && fd >= 0)
        checking = fd;
    return fd;
}
extern "C" int __wrap_fstat(int fd, struct stat *info) {
    if (fd == checking && fault() == "post-fstat" && !consumed.exchange(true)) {
        errno = EIO;
        return -1;
    }
    return __real_fstat(fd, info);
}
extern "C" ssize_t __wrap_read(int fd, void *data, size_t size) {
    if (fd == checking && (fault() == "post-read" || fault() == "read-eintr") && !consumed.exchange(true)) {
        errno = fault() == "read-eintr" ? EINTR : EIO;
        return -1;
    }
    return __real_read(fd, data, size);
}
extern "C" int __wrap_close(int fd) {
    bool target = fd == checking;
    int rc = __real_close(fd);
    if (target) {
        checking = -1;
        if (fault() == "post-close" && !consumed.exchange(true)) {
            errno = EIO;
            return -1;
        }
    }
    return rc;
}
static bool hidden(const char *path) {
    return published && path == publishedPath && fault() == "path-hidden";
}
extern "C" int __wrap_stat(const char *path, struct stat *info) {
    if (hidden(path)) {
        errno = EIO;
        return -1;
    }
    return __real_stat(path, info);
}
extern "C" int __wrap_lstat(const char *path, struct stat *info) {
    if (hidden(path)) {
        errno = EIO;
        return -1;
    }
    return __real_lstat(path, info);
}
