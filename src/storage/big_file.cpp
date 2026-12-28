// Switch File Manager — criação de arquivo grande (ver storage/big_file.h).
#include "storage/big_file.h"

#include <cerrno>
#include <fcntl.h>
#include <unistd.h>

#if defined(__SWITCH__) && !defined(HOST_TEST)
#include <switch.h>
#endif

namespace sfm::storage {
int createLargeFile(const char* path, int flags) {
    flags &= ~(O_CREAT | O_EXCL);
#if defined(__SWITCH__) && !defined(HOST_TEST)
    FsFileSystem* fs = nullptr;
    char fsPath[FS_MAX_PATH] = {};
    if (fsdevTranslatePath(path, &fs, fsPath) < 0) return -1;
    const Result rc = fsFsCreateFile(fs, fsPath, 0, FsCreateOption_BigFile);
    if (R_FAILED(rc)) {
        // 2002-0002 = caminho já existe; demais: erro de E/S.
        errno = R_MODULE(rc) == 2 && R_DESCRIPTION(rc) == 2 ? EEXIST : EIO;
        return -1;
    }
    return open(path, flags);
#else
    return open(path, flags | O_CREAT | O_EXCL, 0600);
#endif
}
} // namespace sfm::storage
