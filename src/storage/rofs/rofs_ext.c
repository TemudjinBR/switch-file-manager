/* Switch File Manager — leitor EXT2/EXT3/EXT4 só leitura (MIT).
 * Escrito para o SFM a partir da descrição pública do formato (superbloco,
 * descritores de grupo, inodes, extents, blocos indiretos e diretórios).
 * Não grava nada no disco e não reaplica o journal. */
#include "rofs_internal.h"

#include <errno.h>
#include <stdlib.h>
#include <string.h>

#define EXT_INCOMPAT_COMPRESSION 0x0001u
#define EXT_INCOMPAT_FILETYPE    0x0002u
#define EXT_INCOMPAT_RECOVER     0x0004u
#define EXT_INCOMPAT_JOURNAL_DEV 0x0008u
#define EXT_INCOMPAT_META_BG     0x0010u
#define EXT_INCOMPAT_EXTENTS     0x0040u
#define EXT_INCOMPAT_64BIT       0x0080u
#define EXT_INCOMPAT_MMP         0x0100u
#define EXT_INCOMPAT_FLEX_BG     0x0200u
#define EXT_INCOMPAT_EA_INODE    0x0400u
#define EXT_INCOMPAT_DIRDATA     0x1000u
#define EXT_INCOMPAT_CSUM_SEED   0x2000u
#define EXT_INCOMPAT_LARGEDIR    0x4000u
#define EXT_INCOMPAT_INLINE_DATA 0x8000u
#define EXT_INCOMPAT_ENCRYPT     0x10000u
#define EXT_INCOMPAT_CASEFOLD    0x20000u
#define EXT_INCOMPAT_SUPPORTED (EXT_INCOMPAT_FILETYPE | EXT_INCOMPAT_RECOVER | EXT_INCOMPAT_META_BG | \
    EXT_INCOMPAT_EXTENTS | EXT_INCOMPAT_64BIT | EXT_INCOMPAT_MMP | EXT_INCOMPAT_FLEX_BG | EXT_INCOMPAT_EA_INODE | \
    EXT_INCOMPAT_CSUM_SEED | EXT_INCOMPAT_LARGEDIR | EXT_INCOMPAT_INLINE_DATA | EXT_INCOMPAT_ENCRYPT | EXT_INCOMPAT_CASEFOLD)

#define EXT_RO_SPARSE_SUPER 0x0001u
#define EXT_RO_HUGE_FILE    0x0008u

#define EXT_INODE_EXTENTS 0x80000u
#define EXT_INODE_INLINE  0x10000000u

typedef struct {
    rofs_vol base;
    uint32_t block_size, inode_size, desc_size;
    uint32_t inodes_per_group, blocks_per_group, inodes_count;
    uint32_t first_data_block, first_meta_bg;
    uint32_t incompat, ro_compat;
    uint64_t blocks_count, free_blocks, group_count;
} ext_vol;

typedef struct {
    uint32_t ino;
    uint16_t mode;
    uint32_t flags;
    uint64_t size;
    int64_t mtime;
    uint8_t block[60];
    /* Dados embutidos além dos 60 bytes (atributo system.data no inode). */
    uint8_t inline_extra[1024];
    uint32_t inline_extra_len;
} ext_inode;

typedef struct {
    ext_inode inode;
    /* Último trecho achado: logic..logic+count -> phys (0 = buraco). */
    uint64_t cache_logic, cache_count, cache_phys;
    /* Blocos indiretos/de extent lidos por último, um por nível. */
    uint64_t level_block[6];
    uint8_t* level_data[6];
} ext_file;

static bool has_super(const ext_vol* v, uint64_t group) {
    if (!(v->ro_compat & EXT_RO_SPARSE_SUPER) || group <= 1) return true;
    for (uint64_t base = 3; base <= 7; base += 2) {
        uint64_t n = base;
        while (n < group) n *= base;
        if (n == group) return true;
    }
    return false;
}

static int read_desc(ext_vol* v, uint64_t group, uint8_t* desc) {
    if (group >= v->group_count) return EIO;
    const uint64_t per_block = v->block_size / v->desc_size;
    const uint64_t index = group / per_block;
    uint64_t block;
    if (!(v->incompat & EXT_INCOMPAT_META_BG) || index < v->first_meta_bg) {
        block = v->first_data_block + 1 + index;
    } else {
        const uint64_t first = index * per_block;
        block = v->first_data_block + first * v->blocks_per_group + (has_super(v, first) ? 1 : 0);
    }
    const uint64_t offset = block * v->block_size + (group % per_block) * v->desc_size;
    memset(desc, 0, 64);
    return rofs_vread(&v->base, offset, desc, v->desc_size > 64 ? 64 : v->desc_size);
}

static int read_inode(ext_vol* v, uint32_t ino, ext_inode* out) {
    if (ino == 0 || ino > v->inodes_count) return EIO;
    uint8_t desc[64];
    const uint64_t group = (ino - 1) / v->inodes_per_group;
    int rc = read_desc(v, group, desc);
    if (rc) return rc;
    uint64_t table = rofs_le32(desc + 0x08);
    if (v->desc_size >= 64) table |= (uint64_t)rofs_le32(desc + 0x28) << 32;
    const uint64_t offset = table * v->block_size + (uint64_t)((ino - 1) % v->inodes_per_group) * v->inode_size;
    uint8_t raw[128];
    rc = rofs_vread(&v->base, offset, raw, sizeof raw);
    if (rc) return rc;
    out->ino = ino;
    out->mode = rofs_le16(raw + 0x00);
    out->size = rofs_le32(raw + 0x04) | ((uint64_t)rofs_le32(raw + 0x6C) << 32);
    out->mtime = (int32_t)rofs_le32(raw + 0x10);
    out->flags = rofs_le32(raw + 0x20);
    memcpy(out->block, raw + 0x28, 60);
    out->inline_extra_len = 0;
    if ((out->flags & EXT_INODE_INLINE) && out->size > 60 && v->inode_size > 128) {
        /* Atributos estendidos dentro do inode: procura system.data. */
        uint8_t full[1024];
        const uint32_t isize = v->inode_size > sizeof full ? (uint32_t)sizeof full : v->inode_size;
        rc = rofs_vread(&v->base, offset, full, isize);
        if (rc) return rc;
        const uint32_t start = 128 + rofs_le16(full + 0x80);
        if (start + 4 <= isize && rofs_le32(full + start) == 0xEA020000u) {
            const uint32_t first = start + 4;
            for (uint32_t pos = first; pos + 16 <= isize && rofs_le32(full + pos) != 0;) {
                const uint8_t* e = full + pos;
                const uint8_t name_len = e[0], index = e[1];
                const uint16_t value_offs = rofs_le16(e + 2);
                const uint32_t value_size = rofs_le32(e + 8);
                if (pos + 16 + name_len > isize) break;
                if (index == 7 && name_len == 4 && memcmp(e + 16, "data", 4) == 0) {
                    if (first + value_offs + value_size > isize) return EIO;
                    memcpy(out->inline_extra, full + first + value_offs, value_size);
                    out->inline_extra_len = value_size;
                    break;
                }
                pos += (16 + name_len + 3) & ~3u;
            }
        }
    }
    return 0;
}

static int kind_of(uint16_t mode) {
    switch (mode & 0xF000) {
        case 0x4000: return ROFS_DIR;
        case 0x8000: return ROFS_FILE;
        default: return ROFS_OTHER;
    }
}

/* Bloco auxiliar por nível, guardado no arquivo aberto. */
static int level_read(ext_vol* v, ext_file* f, int level, uint64_t block, const uint8_t** data) {
    if (level < 0 || level >= 6) return EIO;
    if (!f->level_data[level]) {
        f->level_data[level] = (uint8_t*)malloc(v->block_size);
        if (!f->level_data[level]) return ENOMEM;
        f->level_block[level] = UINT64_MAX;
    }
    if (f->level_block[level] != block) {
        if (block == 0 || block >= v->blocks_count) return EIO;
        int rc = rofs_vread(&v->base, block * v->block_size, f->level_data[level], v->block_size);
        if (rc) { f->level_block[level] = UINT64_MAX; return rc; }
        f->level_block[level] = block;
    }
    *data = f->level_data[level];
    return 0;
}

/* Extents: acha o bloco físico de `logic` e quantos blocos seguem contíguos. */
static int map_extents(ext_vol* v, ext_file* f, uint64_t logic, uint64_t* phys, uint64_t* count) {
    const uint8_t* node = f->inode.block;
    size_t node_size = 60;
    for (int level = 0; level < 6; ++level) {
        if (node_size < 12 || rofs_le16(node) != 0xF30A) return EIO;
        const uint16_t entries = rofs_le16(node + 2);
        const uint16_t depth = rofs_le16(node + 6);
        if ((size_t)12 + (size_t)entries * 12 > node_size) return EIO;
        if (depth == 0) {
            uint64_t next_start = UINT64_MAX;
            for (uint16_t i = 0; i < entries; ++i) {
                const uint8_t* e = node + 12 + i * 12;
                const uint64_t first = rofs_le32(e);
                uint32_t len = rofs_le16(e + 4);
                const bool uninit = len > 32768;
                if (uninit) len -= 32768;
                const uint64_t start = ((uint64_t)rofs_le16(e + 6) << 32) | rofs_le32(e + 8);
                if (logic >= first && logic < first + len) {
                    *phys = uninit ? 0 : start + (logic - first);
                    *count = first + len - logic;
                    return 0;
                }
                if (first > logic && first < next_start) next_start = first;
            }
            *phys = 0; /* buraco */
            *count = next_start == UINT64_MAX ? UINT32_MAX : next_start - logic;
            return 0;
        }
        int chosen = -1;
        for (uint16_t i = 0; i < entries; ++i) {
            if (rofs_le32(node + 12 + i * 12) <= logic) chosen = i;
            else break;
        }
        if (chosen < 0) { *phys = 0; *count = 1; return 0; }
        const uint8_t* idx = node + 12 + chosen * 12;
        const uint64_t child = rofs_le32(idx + 4) | ((uint64_t)rofs_le16(idx + 8) << 32);
        int rc = level_read(v, f, level, child, &node);
        if (rc) return rc;
        node_size = v->block_size;
    }
    return EIO;
}

/* Blocos diretos e indiretos (EXT2/EXT3). */
static int map_indirect(ext_vol* v, ext_file* f, uint64_t logic, uint64_t* phys, uint64_t* count) {
    const uint64_t per = v->block_size / 4;
    const uint8_t* table = f->inode.block;
    uint64_t index = logic, entries = 12;
    int levels = 0;
    if (index < 12) {
        levels = 0;
    } else {
        index -= 12;
        uint64_t span = per;
        uint32_t slot = 12;
        while (levels < 3 && index >= span) { index -= span; span *= per; ++slot; ++levels; }
        if (levels == 3) return EFBIG;
        ++levels;
        uint64_t block = rofs_le32(f->inode.block + slot * 4);
        uint64_t sub = span;
        for (int level = 0; level < levels; ++level) {
            if (block == 0) { *phys = 0; *count = 1; return 0; }
            const uint8_t* data;
            int rc = level_read(v, f, level, block, &data);
            if (rc) return rc;
            sub /= per;
            const uint64_t pos = index / sub;
            index %= sub;
            if (level + 1 == levels) { table = data; entries = per; index = pos; break; }
            block = rofs_le32(data + pos * 4);
        }
    }
    const uint32_t first = rofs_le32(table + index * 4);
    uint64_t run = 1;
    while (index + run < entries && rofs_le32(table + (index + run) * 4) == (first ? first + run : 0)) ++run;
    *phys = first;
    *count = run;
    return 0;
}

static int map_block(ext_vol* v, ext_file* f, uint64_t logic, uint64_t* phys, uint64_t* count) {
    if (logic >= f->cache_logic && logic < f->cache_logic + f->cache_count) {
        const uint64_t skip = logic - f->cache_logic;
        *phys = f->cache_phys ? f->cache_phys + skip : 0;
        *count = f->cache_count - skip;
        return 0;
    }
    int rc = (f->inode.flags & EXT_INODE_EXTENTS) ? map_extents(v, f, logic, phys, count)
                                                  : map_indirect(v, f, logic, phys, count);
    if (rc) return rc;
    if (*phys && *phys + *count > v->blocks_count) return EIO;
    f->cache_logic = logic;
    f->cache_count = *count;
    f->cache_phys = *phys;
    return 0;
}

static int file_read(ext_vol* v, ext_file* f, uint64_t offset, uint8_t* out, size_t len) {
    if (f->inode.flags & EXT_INODE_INLINE) {
        const uint64_t total = 60 + (uint64_t)f->inode.inline_extra_len;
        if (offset > total || len > total - offset) return f->inode.size > total ? ENOTSUP : EIO;
        while (len) {
            const uint8_t* src = offset < 60 ? f->inode.block + offset : f->inode.inline_extra + (offset - 60);
            const size_t n = offset < 60 ? (size_t)(60 - offset < len ? 60 - offset : len) : len;
            memcpy(out, src, n);
            out += n;
            offset += n;
            len -= n;
        }
        return 0;
    }
    const uint64_t bs = v->block_size;
    while (len) {
        uint64_t phys = 0, count = 0;
        int rc = map_block(v, f, offset / bs, &phys, &count);
        if (rc) return rc;
        const uint64_t within = offset % bs;
        uint64_t avail = count * bs - within;
        const size_t n = (size_t)(avail < len ? avail : len);
        if (phys == 0) memset(out, 0, n);
        else if ((rc = rofs_vread(&v->base, phys * bs + within, out, n))) return rc;
        out += n;
        offset += n;
        len -= n;
    }
    return 0;
}

static void file_free(ext_file* f) {
    if (!f) return;
    for (int i = 0; i < 6; ++i) free(f->level_data[i]);
    free(f);
}

/* ---------- operações ---------- */

static void ext_umount(rofs_vol* vol) { free(vol); }

static int ext_stat_node(rofs_vol* vol, uint64_t id, rofs_stat* st) {
    ext_inode inode;
    if (id > UINT32_MAX) return EIO;
    int rc = read_inode((ext_vol*)vol, (uint32_t)id, &inode);
    if (rc) return rc;
    st->kind = kind_of(inode.mode);
    st->size = st->kind == ROFS_DIR ? 0 : inode.size;
    st->mtime = inode.mtime;
    st->id = id;
    return 0;
}

static int open_inode(ext_vol* v, uint64_t id, ext_file** out) {
    ext_file* f = (ext_file*)calloc(1, sizeof *f);
    if (!f) return ENOMEM;
    int rc = id > UINT32_MAX ? EIO : read_inode(v, (uint32_t)id, &f->inode);
    if (rc) { file_free(f); return rc; }
    *out = f;
    return 0;
}

static int ext_open_node(rofs_vol* vol, uint64_t id, void** handle, rofs_stat* st) {
    ext_file* f;
    int rc = open_inode((ext_vol*)vol, id, &f);
    if (rc) return rc;
    if (kind_of(f->inode.mode) != ROFS_FILE) { file_free(f); return EINVAL; }
    st->kind = ROFS_FILE;
    st->size = f->inode.size;
    st->mtime = f->inode.mtime;
    st->id = id;
    *handle = f;
    return 0;
}

static int ext_pread(rofs_vol* vol, void* handle, uint64_t offset, void* buf, size_t len) {
    return file_read((ext_vol*)vol, (ext_file*)handle, offset, (uint8_t*)buf, len);
}

static void ext_close_node(rofs_vol* vol, void* handle) {
    (void)vol;
    file_free((ext_file*)handle);
}

/* Percorre as entradas de um bloco de diretório (o formato linear vale também
 * para pastas com índice htree: os blocos internos aparecem vazios). */
static int parse_dir_block(ext_vol* v, const uint8_t* data, size_t size, rofs_entry_cb cb, void* user, int* stop) {
    size_t pos = 0;
    char name[256];
    while (pos + 8 <= size) {
        const uint32_t ino = rofs_le32(data + pos);
        const uint16_t rec_len = rofs_le16(data + pos + 4);
        uint16_t name_len = data[pos + 6];
        if (!(v->incompat & EXT_INCOMPAT_FILETYPE)) name_len |= (uint16_t)data[pos + 7] << 8;
        if (rec_len < 8 || pos + rec_len > size) return EIO;
        if (ino && name_len && name_len <= 255 && (size_t)8 + name_len <= rec_len) {
            memcpy(name, data + pos + 8, name_len);
            name[name_len] = 0;
            const bool dot = (name_len == 1 && name[0] == '.') || (name_len == 2 && name[0] == '.' && name[1] == '.');
            if (!dot && memchr(name, 0, name_len) == NULL && cb(user, name, ino)) { *stop = 1; return 0; }
        }
        pos += rec_len;
    }
    return 0;
}

static int ext_list_dir(rofs_vol* vol, uint64_t dir_id, rofs_entry_cb cb, void* user) {
    ext_vol* v = (ext_vol*)vol;
    ext_file* f;
    int rc = open_inode(v, dir_id, &f);
    if (rc) return rc;
    if (kind_of(f->inode.mode) != ROFS_DIR) { file_free(f); return ENOTDIR; }
    int stop = 0;
    if (f->inode.flags & EXT_INODE_INLINE) {
        /* 4 bytes com o inode do pai, depois as entradas (56 bytes no inode e o
         * resto no atributo system.data, como um segundo bloco). */
        size_t size = f->inode.size > 60 ? 60 : (size_t)f->inode.size;
        rc = size > 4 ? parse_dir_block(v, f->inode.block + 4, size - 4, cb, user, &stop) : 0;
        if (!rc && !stop && f->inode.inline_extra_len)
            rc = parse_dir_block(v, f->inode.inline_extra, f->inode.inline_extra_len, cb, user, &stop);
        file_free(f);
        return rc;
    }
    uint8_t* block = (uint8_t*)malloc(v->block_size);
    if (!block) { file_free(f); return ENOMEM; }
    for (uint64_t offset = 0; !rc && !stop && offset < f->inode.size; offset += v->block_size) {
        const size_t n = (size_t)(f->inode.size - offset < v->block_size ? f->inode.size - offset : v->block_size);
        rc = file_read(v, f, offset, block, n);
        if (!rc) rc = parse_dir_block(v, block, n, cb, user, &stop);
    }
    free(block);
    file_free(f);
    return rc;
}

static int ext_statvfs(rofs_vol* vol, uint64_t* block_size, uint64_t* total, uint64_t* free_blocks) {
    ext_vol* v = (ext_vol*)vol;
    *block_size = v->block_size;
    *total = v->blocks_count;
    *free_blocks = v->free_blocks;
    return 0;
}

static const rofs_fs_ops ext_ops = {
    ROFS_TYPE_EXT, ext_umount, ext_list_dir, ext_stat_node, ext_open_node,
    ext_pread, ext_close_node, ext_statvfs, false,
};

int rofs_ext_mount(rofs_read_fn read, void* ctx, uint64_t size, rofs_vol** out) {
    uint8_t sb[1024];
    int rc = read(ctx, 1024, sb, sizeof sb);
    if (rc) return rc;
    if (rofs_le16(sb + 0x38) != 0xEF53) return EINVAL;
    const uint32_t log = rofs_le32(sb + 0x18);
    if (log > 6) return EINVAL;
    ext_vol* v = (ext_vol*)calloc(1, sizeof *v);
    if (!v) return ENOMEM;
    v->base.ops = &ext_ops;
    v->base.read = read;
    v->base.ctx = ctx;
    v->base.size = size;
    v->base.root_id = 2;
    v->block_size = 1024u << log;
    v->inodes_count = rofs_le32(sb + 0x00);
    v->first_data_block = rofs_le32(sb + 0x14);
    v->blocks_per_group = rofs_le32(sb + 0x20);
    v->inodes_per_group = rofs_le32(sb + 0x28);
    const uint32_t rev = rofs_le32(sb + 0x4C);
    v->inode_size = rev >= 1 ? rofs_le16(sb + 0x58) : 128;
    const uint32_t compat = rofs_le32(sb + 0x5C);
    v->incompat = rev >= 1 ? rofs_le32(sb + 0x60) : 0;
    v->ro_compat = rev >= 1 ? rofs_le32(sb + 0x64) : 0;
    v->desc_size = (v->incompat & EXT_INCOMPAT_64BIT) ? rofs_le16(sb + 0xFE) : 32;
    v->first_meta_bg = rofs_le32(sb + 0x104);
    v->blocks_count = rofs_le32(sb + 0x04);
    v->free_blocks = rofs_le32(sb + 0x0C);
    if (v->incompat & EXT_INCOMPAT_64BIT) {
        v->blocks_count |= (uint64_t)rofs_le32(sb + 0x150) << 32;
        v->free_blocks |= (uint64_t)rofs_le32(sb + 0x158) << 32;
    }
    rc = 0;
    if (v->incompat & ~EXT_INCOMPAT_SUPPORTED) rc = ENOTSUP;
    else if (v->blocks_per_group == 0 || v->inodes_per_group == 0 || v->inode_size < 128 ||
             (v->inode_size & (v->inode_size - 1)) || v->desc_size < 32 || v->desc_size > v->block_size ||
             (v->desc_size & (v->desc_size - 1)) || v->blocks_count <= v->first_data_block ||
             v->blocks_count > size / v->block_size + 1)
        rc = EINVAL;
    if (rc) { free(v); return rc; }
    v->group_count = (v->blocks_count - v->first_data_block + v->blocks_per_group - 1) / v->blocks_per_group;
    if ((v->incompat & (EXT_INCOMPAT_EXTENTS | EXT_INCOMPAT_64BIT | EXT_INCOMPAT_FLEX_BG)) ||
        (v->ro_compat & ~(uint32_t)0x3))
        v->base.ext_version = 4;
    else
        v->base.ext_version = (compat & 0x4) ? 3 : 2;
    rofs_stat root;
    rc = ext_stat_node(&v->base, 2, &root);
    if (!rc && root.kind != ROFS_DIR) rc = EINVAL;
    if (rc) { free(v); return rc; }
    *out = &v->base;
    return 0;
}
