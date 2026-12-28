/* Switch File Manager — parte comum do leitor só leitura (MIT):
 * caminhos, listagem de pastas e arquivos abertos. */
#include "rofs_internal.h"

#include <errno.h>
#include <stdlib.h>
#include <string.h>

struct rofs_file {
    rofs_vol* vol;
    void* handle;
    rofs_stat st;
};

typedef struct {
    char* name;
    rofs_stat st;
} rofs_dirent;

struct rofs_dir {
    rofs_dirent* items;
    size_t count, pos;
};

bool rofs_probe_ext(const uint8_t* first4k) {
    const uint8_t* sb = first4k + 1024;
    if (rofs_le16(sb + 0x38) != 0xEF53) return false;
    const uint32_t log = rofs_le32(sb + 0x18);
    return log <= 6 && rofs_le32(sb + 0x28) != 0 && rofs_le32(sb + 0x20) != 0;
}

bool rofs_probe_ntfs(const uint8_t* first512) {
    return memcmp(first512 + 3, "NTFS    ", 8) == 0 && rofs_le16(first512 + 510) == 0xAA55;
}

int rofs_mount(int type, rofs_read_fn read, void* ctx, uint64_t volume_size, rofs_vol** out) {
    *out = NULL;
    if (!read || volume_size < 4096) return EINVAL;
    if (type == ROFS_TYPE_EXT) return rofs_ext_mount(read, ctx, volume_size, out);
    if (type == ROFS_TYPE_NTFS) return rofs_ntfs_mount(read, ctx, volume_size, out);
    return EINVAL;
}

void rofs_umount(rofs_vol* vol) {
    if (vol) vol->ops->umount(vol);
}

int rofs_type(const rofs_vol* vol) { return vol->ops->type; }
int rofs_ext_version(const rofs_vol* vol) { return vol->ext_version; }

/* ---------- comparação de nomes ---------- */

static uint32_t next_codepoint(const char** s) {
    const unsigned char* p = (const unsigned char*)*s;
    uint32_t c = *p++;
    if (c >= 0xC0 && c < 0xE0 && (p[0] & 0xC0) == 0x80) { c = ((c & 0x1F) << 6) | (p[0] & 0x3F); p += 1; }
    else if (c >= 0xE0 && c < 0xF0 && (p[0] & 0xC0) == 0x80 && (p[1] & 0xC0) == 0x80) {
        c = ((c & 0x0F) << 12) | ((uint32_t)(p[0] & 0x3F) << 6) | (p[1] & 0x3F); p += 2;
    } else if (c >= 0xF0 && (p[0] & 0xC0) == 0x80 && (p[1] & 0xC0) == 0x80 && (p[2] & 0xC0) == 0x80) {
        c = ((c & 0x07) << 18) | ((uint32_t)(p[0] & 0x3F) << 12) | ((uint32_t)(p[1] & 0x3F) << 6) | (p[2] & 0x3F); p += 3;
    }
    *s = (const char*)p;
    return c;
}

static uint32_t fold(uint32_t c) {
    if (c >= 'A' && c <= 'Z') return c + 32;
    if (c >= 0xC0 && c <= 0xDE && c != 0xD7) return c + 32; /* Latin-1: À..Þ */
    return c;
}

static bool name_eq(const char* a, const char* b, bool insensitive) {
    if (!insensitive) return strcmp(a, b) == 0;
    while (*a && *b)
        if (fold(next_codepoint(&a)) != fold(next_codepoint(&b))) return false;
    return *a == *b;
}

/* ---------- resolução de caminhos ---------- */

typedef struct {
    const char* want;
    size_t want_len;
    bool insensitive;
    char buf[1024];
    uint64_t found;
    bool exact, any;
} find_ctx;

static int find_cb(void* user, const char* name, uint64_t id) {
    find_ctx* f = (find_ctx*)user;
    if (strcmp(name, f->buf) == 0) { f->found = id; f->exact = f->any = true; return 1; }
    if (!f->any && name_eq(name, f->buf, f->insensitive)) { f->found = id; f->any = true; }
    return 0;
}

static int resolve(rofs_vol* vol, const char* path, rofs_stat* st) {
    uint64_t id = vol->root_id;
    int rc = vol->ops->stat_node(vol, id, st);
    if (rc) return rc;
    const char* p = path ? path : "";
    for (;;) {
        while (*p == '/') ++p;
        if (!*p) return 0;
        const char* end = strchr(p, '/');
        size_t len = end ? (size_t)(end - p) : strlen(p);
        if (st->kind != ROFS_DIR) return ENOTDIR;
        if (len == 1 && p[0] == '.') { p += len; continue; }
        if (len >= sizeof(((find_ctx*)0)->buf)) return ENAMETOOLONG;
        if (len == 2 && p[0] == '.' && p[1] == '.') return EINVAL; /* o app sempre usa caminho completo */
        find_ctx f;
        memset(&f, 0, sizeof f);
        memcpy(f.buf, p, len);
        f.buf[len] = 0;
        f.insensitive = vol->ops->case_insensitive;
        rc = vol->ops->list_dir(vol, id, find_cb, &f);
        if (rc) return rc;
        if (!f.any) return ENOENT;
        id = f.found;
        rc = vol->ops->stat_node(vol, id, st);
        if (rc) return rc;
        p += len;
    }
}

int rofs_stat_path(rofs_vol* vol, const char* path, rofs_stat* st) { return resolve(vol, path, st); }

/* ---------- arquivos ---------- */

int rofs_open(rofs_vol* vol, const char* path, rofs_file** out) {
    *out = NULL;
    rofs_stat st;
    int rc = resolve(vol, path, &st);
    if (rc) return rc;
    if (st.kind == ROFS_DIR) return EISDIR;
    if (st.kind != ROFS_FILE) return EINVAL;
    rofs_file* f = (rofs_file*)calloc(1, sizeof *f);
    if (!f) return ENOMEM;
    f->vol = vol;
    rc = vol->ops->open_node(vol, st.id, &f->handle, &f->st);
    if (rc) { free(f); return rc; }
    *out = f;
    return 0;
}

int rofs_pread(rofs_file* file, uint64_t offset, void* buf, size_t len, size_t* got) {
    *got = 0;
    if (offset >= file->st.size || len == 0) return 0;
    if (len > file->st.size - offset) len = (size_t)(file->st.size - offset);
    int rc = file->vol->ops->pread(file->vol, file->handle, offset, buf, len);
    if (rc) return rc;
    *got = len;
    return 0;
}

void rofs_file_stat(const rofs_file* file, rofs_stat* st) { *st = file->st; }

void rofs_close(rofs_file* file) {
    if (!file) return;
    file->vol->ops->close_node(file->vol, file->handle);
    free(file);
}

/* ---------- pastas ---------- */

typedef struct {
    rofs_dir* dir;
    size_t cap;
    int error;
} list_ctx;

static int list_cb(void* user, const char* name, uint64_t id) {
    list_ctx* l = (list_ctx*)user;
    if (l->dir->count == l->cap) {
        size_t cap = l->cap ? l->cap * 2 : 64;
        rofs_dirent* items = (rofs_dirent*)realloc(l->dir->items, cap * sizeof *items);
        if (!items) { l->error = ENOMEM; return 1; }
        l->dir->items = items;
        l->cap = cap;
    }
    char* copy = strdup(name);
    if (!copy) { l->error = ENOMEM; return 1; }
    l->dir->items[l->dir->count].name = copy;
    l->dir->items[l->dir->count].st.id = id;
    l->dir->count++;
    return 0;
}

int rofs_opendir(rofs_vol* vol, const char* path, rofs_dir** out) {
    *out = NULL;
    rofs_stat st;
    int rc = resolve(vol, path, &st);
    if (rc) return rc;
    if (st.kind != ROFS_DIR) return ENOTDIR;
    rofs_dir* dir = (rofs_dir*)calloc(1, sizeof *dir);
    if (!dir) return ENOMEM;
    list_ctx l = {dir, 0, 0};
    rc = vol->ops->list_dir(vol, st.id, list_cb, &l);
    if (!rc) rc = l.error;
    for (size_t i = 0; !rc && i < dir->count; ++i) {
        const uint64_t id = dir->items[i].st.id;
        if (vol->ops->stat_node(vol, id, &dir->items[i].st) != 0) {
            /* Entrada ilegível: aparece como "outro", sem derrubar a pasta. */
            memset(&dir->items[i].st, 0, sizeof dir->items[i].st);
            dir->items[i].st.kind = ROFS_OTHER;
            dir->items[i].st.id = id;
        }
    }
    if (rc) { rofs_closedir(dir); return rc; }
    *out = dir;
    return 0;
}

int rofs_readdir(rofs_dir* dir, char* name, size_t name_size, rofs_stat* st) {
    while (dir->pos < dir->count) {
        const rofs_dirent* e = &dir->items[dir->pos++];
        const size_t len = strlen(e->name);
        if (len + 1 > name_size) continue;
        memcpy(name, e->name, len + 1);
        if (st) *st = e->st;
        return 0;
    }
    return ENOENT;
}

void rofs_rewinddir(rofs_dir* dir) { dir->pos = 0; }

void rofs_closedir(rofs_dir* dir) {
    if (!dir) return;
    for (size_t i = 0; i < dir->count; ++i) free(dir->items[i].name);
    free(dir->items);
    free(dir);
}

int rofs_statvfs(rofs_vol* vol, uint64_t* block_size, uint64_t* total_blocks, uint64_t* free_blocks) {
    return vol->ops->statvfs(vol, block_size, total_blocks, free_blocks);
}
