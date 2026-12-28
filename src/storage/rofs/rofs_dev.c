/* Switch File Manager — liga o leitor só leitura (EXT/NTFS) à libusbhsfs:
 * leitura de blocos pelo SCSI da unidade e um devoptab "umsN:" que o resto do
 * app usa como qualquer pasta. Código próprio do SFM (MIT); usa só cabeçalhos
 * da libusbhsfs versão ISC. Gravações devolvem EROFS. */
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <malloc.h>
#include <stdlib.h>
#include <string.h>
#include <sys/iosupport.h>
#include <sys/stat.h>
#include <sys/statvfs.h>

#include "usbhsfs_manager.h"
#include "usbhsfs_mount.h"
#include "usbhsfs_scsi.h"

#include "rofs.h"
#include "rofs_dev.h"

#ifndef NAME_MAX
#define NAME_MAX 255
#endif

typedef struct {
    UsbHsFsDriveLogicalUnitContext* lun;
    u64 first_block, block_count;
    u8* bounce;
    rofs_vol* vol;
} rofsdev_volume;

typedef struct {
    rofs_file* file;
    u64 position;
} rofsdev_file;

typedef struct {
    rofs_dir* dir;
} rofsdev_dir;

/* ---------- leitura de blocos ---------- */

static int block_read(void* ctx, uint64_t offset, void* out, size_t size) {
    rofsdev_volume* v = (rofsdev_volume*)ctx;
    const u32 bl = v->lun->block_length;
    u8* dst = (u8*)out;
    while (size) {
        const u64 block = offset / bl;
        const u32 within = (u32)(offset % bl);
        if (block >= v->block_count) return EIO;
        if (within == 0 && size >= bl) {
            /* Blocos inteiros direto no destino, em lotes. */
            u64 count = size / bl;
            if (count > v->block_count - block) count = v->block_count - block;
            if (count > 0x8000) count = 0x8000;
            if (!usbHsFsScsiReadLogicalUnitBlocks(v->lun, dst, v->first_block + block, (u32)count)) return EIO;
            const size_t n = (size_t)(count * bl);
            dst += n;
            offset += n;
            size -= n;
            continue;
        }
        if (!usbHsFsScsiReadLogicalUnitBlocks(v->lun, v->bounce, v->first_block + block, 1)) return EIO;
        size_t n = bl - within;
        if (n > size) n = size;
        memcpy(dst, v->bounce + within, n);
        dst += n;
        offset += n;
        size -= n;
    }
    return 0;
}

void* sfm_rofsdev_mount(UsbHsFsDriveLogicalUnitContext* lun, u64 first_block, u64 block_count, int type) {
    if (!lun || !block_count || first_block >= lun->block_count) return NULL;
    if (block_count > lun->block_count - first_block) block_count = lun->block_count - first_block;
    rofsdev_volume* v = (rofsdev_volume*)calloc(1, sizeof *v);
    if (!v) return NULL;
    v->lun = lun;
    v->first_block = first_block;
    v->block_count = block_count;
    v->bounce = (u8*)memalign(0x1000, lun->block_length);
    if (!v->bounce || rofs_mount(type, block_read, v, block_count * lun->block_length, &v->vol) != 0) {
        free(v->bounce);
        free(v);
        return NULL;
    }
    return v;
}

void sfm_rofsdev_umount(void* volume) {
    rofsdev_volume* v = (rofsdev_volume*)volume;
    if (!v) return;
    rofs_umount(v->vol);
    free(v->bounce);
    free(v);
}

int sfm_rofsdev_ext_version(void* volume) {
    rofsdev_volume* v = (rofsdev_volume*)volume;
    return v ? rofs_ext_version(v->vol) : 0;
}

/* ---------- devoptab ---------- */

#define ROFSDEV_VARS(vol) \
    DEVOPTAB_INIT_VARS; \
    rofsdev_volume* vol = (rofsdev_volume*)lun_fs_ctx->fs_ctx; \
    if (!vol) DEVOPTAB_SET_ERROR_AND_EXIT(ENODEV)

/* Tira "umsN:" e junta caminhos relativos à pasta atual. */
static const char* fixed_path(struct _reent* r, const char* path, const char* cwd) {
    static __thread char buf[LIBUSBHSFS_MAX_PATH];
    (void)r;
    if (!path) { errno = EINVAL; return NULL; }
    const char* colon = strchr(path, ':');
    if (colon) path = colon + 1;
    if (path[0] == '/') {
        if (strlen(path) >= sizeof buf) { errno = ENAMETOOLONG; return NULL; }
        strcpy(buf, path);
    } else {
        if (strlen(cwd) + strlen(path) + 2 >= sizeof buf) { errno = ENAMETOOLONG; return NULL; }
        strcpy(buf, cwd);
        if (buf[strlen(buf) - 1] != '/') strcat(buf, "/");
        strcat(buf, path);
    }
    return buf;
}

static void fill_stat(struct stat* st, const rofs_stat* in) {
    memset(st, 0, sizeof *st);
    st->st_ino = (ino_t)in->id;
    st->st_size = (off_t)in->size;
    st->st_nlink = 1;
    st->st_mode = (in->kind == ROFS_DIR ? (S_IFDIR | 0555) : in->kind == ROFS_FILE ? (S_IFREG | 0444) : (S_IFLNK | 0444));
    st->st_atime = st->st_mtime = st->st_ctime = (time_t)in->mtime;
    st->st_blksize = 4096;
    st->st_blocks = (blkcnt_t)((in->size + 511) / 512);
}

static int rofsdev_open(struct _reent* r, void* fd, const char* path, int flags, int mode) {
    (void)mode;
    rofsdev_file* file = (rofsdev_file*)fd;
    ROFSDEV_VARS(vol);
    if (!file) DEVOPTAB_SET_ERROR_AND_EXIT(EINVAL);
    if ((flags & O_ACCMODE) != O_RDONLY || (flags & (O_CREAT | O_TRUNC | O_APPEND))) DEVOPTAB_SET_ERROR_AND_EXIT(EROFS);
    if (!(path = fixed_path(r, path, lun_fs_ctx->cwd))) DEVOPTAB_SET_ERROR_AND_EXIT(errno);
    memset(file, 0, sizeof *file);
    int rc = rofs_open(vol->vol, path, &file->file);
    if (rc) DEVOPTAB_SET_ERROR_AND_EXIT(rc);
end:
    DEVOPTAB_DEINIT_VARS;
    DEVOPTAB_RETURN_INT(0);
}

static int rofsdev_close(struct _reent* r, void* fd) {
    rofsdev_file* file = (rofsdev_file*)fd;
    ROFSDEV_VARS(vol);
    (void)vol;
    if (!file) DEVOPTAB_SET_ERROR_AND_EXIT(EINVAL);
    rofs_close(file->file);
    memset(file, 0, sizeof *file);
end:
    DEVOPTAB_DEINIT_VARS;
    DEVOPTAB_RETURN_INT(0);
}

static ssize_t rofsdev_write(struct _reent* r, void* fd, const char* ptr, size_t len) {
    (void)fd; (void)ptr; (void)len;
    r->_errno = errno = EROFS;
    return -1;
}

static ssize_t rofsdev_read(struct _reent* r, void* fd, char* ptr, size_t len) {
    rofsdev_file* file = (rofsdev_file*)fd;
    size_t got = 0;
    ROFSDEV_VARS(vol);
    (void)vol;
    if (!file || !file->file || !ptr) DEVOPTAB_SET_ERROR_AND_EXIT(EINVAL);
    int rc = rofs_pread(file->file, file->position, ptr, len, &got);
    if (rc) DEVOPTAB_SET_ERROR_AND_EXIT(rc);
    file->position += got;
end:
    DEVOPTAB_DEINIT_VARS;
    DEVOPTAB_RETURN_INT((ssize_t)got);
}

static off_t rofsdev_seek(struct _reent* r, void* fd, off_t pos, int dir) {
    rofsdev_file* file = (rofsdev_file*)fd;
    off_t offset = 0;
    ROFSDEV_VARS(vol);
    (void)vol;
    if (!file || !file->file) DEVOPTAB_SET_ERROR_AND_EXIT(EINVAL);
    rofs_stat st;
    rofs_file_stat(file->file, &st);
    switch (dir) {
        case SEEK_SET: break;
        case SEEK_CUR: offset = (off_t)file->position; break;
        case SEEK_END: offset = (off_t)st.size; break;
        default: DEVOPTAB_SET_ERROR_AND_EXIT(EINVAL);
    }
    if (pos < 0 && offset < -pos) DEVOPTAB_SET_ERROR_AND_EXIT(EINVAL);
    offset += pos;
    file->position = (u64)offset;
end:
    DEVOPTAB_DEINIT_VARS;
    DEVOPTAB_RETURN_INT(offset);
}

static int rofsdev_fstat(struct _reent* r, void* fd, struct stat* st) {
    rofsdev_file* file = (rofsdev_file*)fd;
    ROFSDEV_VARS(vol);
    (void)vol;
    if (!file || !file->file || !st) DEVOPTAB_SET_ERROR_AND_EXIT(EINVAL);
    rofs_stat info;
    rofs_file_stat(file->file, &info);
    fill_stat(st, &info);
end:
    DEVOPTAB_DEINIT_VARS;
    DEVOPTAB_RETURN_INT(0);
}

static int rofsdev_stat(struct _reent* r, const char* path, struct stat* st) {
    ROFSDEV_VARS(vol);
    if (!st) DEVOPTAB_SET_ERROR_AND_EXIT(EINVAL);
    if (!(path = fixed_path(r, path, lun_fs_ctx->cwd))) DEVOPTAB_SET_ERROR_AND_EXIT(errno);
    rofs_stat info;
    int rc = rofs_stat_path(vol->vol, path, &info);
    if (rc) DEVOPTAB_SET_ERROR_AND_EXIT(rc);
    fill_stat(st, &info);
end:
    DEVOPTAB_DEINIT_VARS;
    DEVOPTAB_RETURN_INT(0);
}

static int rofsdev_chdir(struct _reent* r, const char* path) {
    ROFSDEV_VARS(vol);
    if (!(path = fixed_path(r, path, lun_fs_ctx->cwd))) DEVOPTAB_SET_ERROR_AND_EXIT(errno);
    rofs_stat info;
    int rc = rofs_stat_path(vol->vol, path, &info);
    if (rc) DEVOPTAB_SET_ERROR_AND_EXIT(rc);
    if (info.kind != ROFS_DIR) DEVOPTAB_SET_ERROR_AND_EXIT(ENOTDIR);
    snprintf(lun_fs_ctx->cwd, LIBUSBHSFS_MAX_PATH, "%s", path);
    usbHsFsMountSetDefaultDevoptabDevice(lun_fs_ctx);
end:
    DEVOPTAB_DEINIT_VARS;
    DEVOPTAB_RETURN_INT(0);
}

static DIR_ITER* rofsdev_diropen(struct _reent* r, DIR_ITER* dirState, const char* path) {
    rofsdev_dir* dir = dirState ? (rofsdev_dir*)dirState->dirStruct : NULL;
    DIR_ITER* ret = NULL;
    ROFSDEV_VARS(vol);
    if (!dir) DEVOPTAB_SET_ERROR_AND_EXIT(EINVAL);
    if (!(path = fixed_path(r, path, lun_fs_ctx->cwd))) DEVOPTAB_SET_ERROR_AND_EXIT(errno);
    memset(dir, 0, sizeof *dir);
    int rc = rofs_opendir(vol->vol, path, &dir->dir);
    if (rc) DEVOPTAB_SET_ERROR_AND_EXIT(rc);
    ret = dirState;
end:
    DEVOPTAB_DEINIT_VARS;
    DEVOPTAB_RETURN_PTR(ret);
}

static int rofsdev_dirreset(struct _reent* r, DIR_ITER* dirState) {
    rofsdev_dir* dir = dirState ? (rofsdev_dir*)dirState->dirStruct : NULL;
    ROFSDEV_VARS(vol);
    (void)vol;
    if (!dir || !dir->dir) DEVOPTAB_SET_ERROR_AND_EXIT(EINVAL);
    rofs_rewinddir(dir->dir);
end:
    DEVOPTAB_DEINIT_VARS;
    DEVOPTAB_RETURN_INT(0);
}

static int rofsdev_dirnext(struct _reent* r, DIR_ITER* dirState, char* filename, struct stat* filestat) {
    rofsdev_dir* dir = dirState ? (rofsdev_dir*)dirState->dirStruct : NULL;
    ROFSDEV_VARS(vol);
    (void)vol;
    if (!dir || !dir->dir || !filename || !filestat) DEVOPTAB_SET_ERROR_AND_EXIT(EINVAL);
    rofs_stat info;
    int rc = rofs_readdir(dir->dir, filename, NAME_MAX + 1, &info);
    if (rc) DEVOPTAB_SET_ERROR_AND_EXIT(rc);
    fill_stat(filestat, &info);
end:
    DEVOPTAB_DEINIT_VARS;
    DEVOPTAB_RETURN_INT(0);
}

static int rofsdev_dirclose(struct _reent* r, DIR_ITER* dirState) {
    rofsdev_dir* dir = dirState ? (rofsdev_dir*)dirState->dirStruct : NULL;
    ROFSDEV_VARS(vol);
    (void)vol;
    if (!dir) DEVOPTAB_SET_ERROR_AND_EXIT(EINVAL);
    rofs_closedir(dir->dir);
    memset(dir, 0, sizeof *dir);
end:
    DEVOPTAB_DEINIT_VARS;
    DEVOPTAB_RETURN_INT(0);
}

static int rofsdev_statvfs(struct _reent* r, const char* path, struct statvfs* buf) {
    (void)path;
    ROFSDEV_VARS(vol);
    if (!buf) DEVOPTAB_SET_ERROR_AND_EXIT(EINVAL);
    uint64_t bs = 0, total = 0, avail = 0;
    rofs_statvfs(vol->vol, &bs, &total, &avail);
    memset(buf, 0, sizeof *buf);
    buf->f_bsize = buf->f_frsize = (unsigned long)bs;
    buf->f_blocks = total;
    buf->f_bfree = buf->f_bavail = avail;
    buf->f_flag = ST_RDONLY | ST_NOSUID;
    buf->f_namemax = NAME_MAX;
end:
    DEVOPTAB_DEINIT_VARS;
    DEVOPTAB_RETURN_INT(0);
}

static int rofsdev_readonly_path(struct _reent* r, const char* a) { (void)a; r->_errno = errno = EROFS; return -1; }
static int rofsdev_readonly_two(struct _reent* r, const char* a, const char* b) { (void)a; (void)b; r->_errno = errno = EROFS; return -1; }
static int rofsdev_readonly_mkdir(struct _reent* r, const char* a, int m) { (void)a; (void)m; r->_errno = errno = EROFS; return -1; }
static int rofsdev_readonly_truncate(struct _reent* r, void* fd, off_t len) { (void)fd; (void)len; r->_errno = errno = EROFS; return -1; }
static int rofsdev_fsync(struct _reent* r, void* fd) { (void)r; (void)fd; return 0; }
static int rofsdev_readonly_chmod(struct _reent* r, const char* a, mode_t m) { (void)a; (void)m; r->_errno = errno = EROFS; return -1; }
static int rofsdev_readonly_fchmod(struct _reent* r, void* fd, mode_t m) { (void)fd; (void)m; r->_errno = errno = EROFS; return -1; }
static int rofsdev_readonly_utimes(struct _reent* r, const char* a, const struct timeval t[2]) { (void)a; (void)t; r->_errno = errno = EROFS; return -1; }

static const devoptab_t rofsdev_devoptab = {
    .name = NULL,
    .structSize = sizeof(rofsdev_file),
    .open_r = rofsdev_open,
    .close_r = rofsdev_close,
    .write_r = rofsdev_write,
    .read_r = rofsdev_read,
    .seek_r = rofsdev_seek,
    .fstat_r = rofsdev_fstat,
    .stat_r = rofsdev_stat,
    .link_r = rofsdev_readonly_two,
    .unlink_r = rofsdev_readonly_path,
    .chdir_r = rofsdev_chdir,
    .rename_r = rofsdev_readonly_two,
    .mkdir_r = rofsdev_readonly_mkdir,
    .dirStateSize = sizeof(rofsdev_dir),
    .diropen_r = rofsdev_diropen,
    .dirreset_r = rofsdev_dirreset,
    .dirnext_r = rofsdev_dirnext,
    .dirclose_r = rofsdev_dirclose,
    .statvfs_r = rofsdev_statvfs,
    .ftruncate_r = rofsdev_readonly_truncate,
    .fsync_r = rofsdev_fsync,
    .deviceData = NULL,
    .chmod_r = rofsdev_readonly_chmod,
    .fchmod_r = rofsdev_readonly_fchmod,
    .rmdir_r = rofsdev_readonly_path,
    .lstat_r = rofsdev_stat,
    .utimes_r = rofsdev_readonly_utimes,
};

const devoptab_t* sfm_rofsdev_get_devoptab(void) { return &rofsdev_devoptab; }
