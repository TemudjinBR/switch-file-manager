#pragma once
#include <cerrno>
#include <cstring>
#include <string_view>
#if defined(__SWITCH__)
#include <switch.h>
#include <switch/result.h>
#elif defined(__linux__)
#include <fcntl.h>
#include <linux/fs.h>
#include <sys/syscall.h>
#include <unistd.h>
#endif

namespace sfm::restore {
enum class PublishedDir { Ok, Exists, Blocked };
#if defined(__SWITCH__)
// Only take absolute paths for the app's mounted SD card.
// No EXDEV fallback, copying into the final folder, or removal of a destination.
inline const char* sdFsPath(const char* path) {
    std::string_view p(path);
    if (p.rfind("sdmc:/", 0) != 0 || p.size() <= 6 || p.size() - 5 >= FS_MAX_PATH)
        return nullptr;
    auto rel = p.substr(6);
    if (rel.find('\\') != rel.npos || rel.find(':') != rel.npos) return nullptr;
    while (!rel.empty()) {
        const auto sep = rel.find('/');
        const auto part = rel.substr(0, sep);
        if (part.empty() || part == "." || part == "..") return nullptr;
        if (sep == rel.npos) return path + 5;
        rel.remove_prefix(sep + 1);
    }
    return nullptr;
}
#endif
inline PublishedDir publishDir(const char* source, const char* target) {
#if defined(__SWITCH__)
    const char* a = sdFsPath(source);
    const char* b = sdFsPath(target);
    if (!a || !b || std::strcmp(a,b)==0) return PublishedDir::Blocked;
    // These FS results are mapped to ENOENT and EEXIST in libnx fs_dev.c.
    constexpr unsigned notFound = 0x202, exists = 0x402;
    FsFileSystem sd{};
    if (R_FAILED(fsOpenSdCardFileSystem(&sd))) return PublishedDir::Blocked;
    FsDirEntryType type{};
    const auto found = fsFsGetEntryType(&sd,b,&type);
    PublishedDir result = PublishedDir::Blocked;
    if (R_SUCCEEDED(found)) result = PublishedDir::Exists;
    else if (R_VALUE(found) == notFound) {
        const auto rc = fsFsRenameDirectory(&sd,a,b);
        if (R_SUCCEEDED(rc)) result = PublishedDir::Ok;
        else if (R_VALUE(rc) == exists) result = PublishedDir::Exists;
    }
    fsFsClose(&sd);
    return result;
#elif defined(__linux__)
    if (syscall(SYS_renameat2,AT_FDCWD,source,AT_FDCWD,target,RENAME_NOREPLACE)==0)
        return PublishedDir::Ok;
    return errno == EEXIST ? PublishedDir::Exists : PublishedDir::Blocked;
#else
    (void)source; (void)target;
    return PublishedDir::Blocked;
#endif
}
}
