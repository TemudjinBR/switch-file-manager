/* Switch File Manager — estruturas internas do leitor só leitura (MIT). */
#pragma once
#include "rofs.h"

/* Recebe nome (UTF-8) e id; devolve diferente de 0 para parar. */
typedef int (*rofs_entry_cb)(void* user, const char* name, uint64_t id);

typedef struct {
    int type;
    void (*umount)(rofs_vol* vol);
    int (*list_dir)(rofs_vol* vol, uint64_t dir_id, rofs_entry_cb cb, void* user);
    int (*stat_node)(rofs_vol* vol, uint64_t id, rofs_stat* st);
    int (*open_node)(rofs_vol* vol, uint64_t id, void** handle, rofs_stat* st);
    int (*pread)(rofs_vol* vol, void* handle, uint64_t offset, void* buf, size_t len);
    void (*close_node)(rofs_vol* vol, void* handle);
    int (*statvfs)(rofs_vol* vol, uint64_t* block_size, uint64_t* total, uint64_t* free_blocks);
    bool case_insensitive;
} rofs_fs_ops;

struct rofs_vol {
    const rofs_fs_ops* ops;
    rofs_read_fn read;
    void* ctx;
    uint64_t size;
    uint64_t root_id;
    int ext_version;
};

static inline int rofs_vread(rofs_vol* vol, uint64_t offset, void* buf, size_t len) {
    if (len == 0) return 0;
    if (offset > vol->size || len > vol->size - offset) return 5; /* EIO */
    return vol->read(vol->ctx, offset, buf, len);
}

static inline uint16_t rofs_le16(const uint8_t* p) { return (uint16_t)(p[0] | (p[1] << 8)); }
static inline uint32_t rofs_le32(const uint8_t* p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
static inline uint64_t rofs_le64(const uint8_t* p) { return (uint64_t)rofs_le32(p) | ((uint64_t)rofs_le32(p + 4) << 32); }

int rofs_ext_mount(rofs_read_fn read, void* ctx, uint64_t size, rofs_vol** out);
int rofs_ntfs_mount(rofs_read_fn read, void* ctx, uint64_t size, rofs_vol** out);
