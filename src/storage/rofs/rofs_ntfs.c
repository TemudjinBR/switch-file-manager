/* Switch File Manager — leitor NTFS só leitura (MIT).
 * Escrito para o SFM a partir da descrição pública do formato (setor de boot,
 * registros do MFT com correção de setores, atributos, listas de trechos,
 * lista de atributos e índices $I30). Não grava nada no disco.
 * Arquivos comprimidos ou criptografados pelo Windows não são lidos. */
#include "rofs_internal.h"

#include <errno.h>
#include <stdlib.h>
#include <string.h>

#define AT_STANDARD_INFORMATION 0x10u
#define AT_ATTRIBUTE_LIST       0x20u
#define AT_FILE_NAME            0x30u
#define AT_DATA                 0x80u
#define AT_INDEX_ROOT           0x90u
#define AT_INDEX_ALLOCATION     0xA0u
#define AT_BITMAP               0xB0u
#define AT_END                  0xFFFFFFFFu

#define ATTR_COMPRESSED 0x0001u
#define ATTR_ENCRYPTED  0x4000u

#define MFT_REF(x) ((x) & 0x0000FFFFFFFFFFFFULL)
#define SPARSE_LCN UINT64_MAX

typedef struct { uint64_t vcn, lcn, len; } run;
typedef struct { run* runs; size_t count, cap; } runlist;

typedef struct {
    rofs_vol base;
    uint32_t cluster_size, record_size, index_block_size;
    uint64_t total_clusters, mft_lcn;
    runlist mft;
    uint64_t mft_size;
    uint64_t free_clusters; /* não calculado: o app não precisa */
} ntfs_vol;

/* Dados de um atributo inteiro (resident ou não). */
typedef struct {
    bool resident;
    uint8_t* value;   /* resident */
    size_t value_len;
    runlist runs;     /* não resident */
    uint64_t data_size, init_size, alloc_size;
    uint16_t flags;
} attr_data;

/* ---------- listas de trechos ---------- */

static void runs_free(runlist* r) { free(r->runs); r->runs = NULL; r->count = r->cap = 0; }

static int runs_push(runlist* r, uint64_t vcn, uint64_t lcn, uint64_t len) {
    if (r->count && r->runs[r->count - 1].lcn != SPARSE_LCN && lcn != SPARSE_LCN &&
        r->runs[r->count - 1].vcn + r->runs[r->count - 1].len == vcn &&
        r->runs[r->count - 1].lcn + r->runs[r->count - 1].len == lcn) {
        r->runs[r->count - 1].len += len;
        return 0;
    }
    if (r->count == r->cap) {
        size_t cap = r->cap ? r->cap * 2 : 16;
        run* runs = (run*)realloc(r->runs, cap * sizeof *runs);
        if (!runs) return ENOMEM;
        r->runs = runs;
        r->cap = cap;
    }
    r->runs[r->count++] = (run){vcn, lcn, len};
    return 0;
}

static int decode_runs(const uint8_t* attr, uint32_t attr_len, uint64_t total_clusters, runlist* out) {
    const uint64_t lowest = rofs_le64(attr + 0x10);
    const uint16_t off = rofs_le16(attr + 0x20);
    if (off >= attr_len) return EIO;
    const uint8_t* p = attr + off;
    const uint8_t* end = attr + attr_len;
    uint64_t vcn = lowest;
    int64_t lcn = 0;
    while (p < end && *p) {
        const uint8_t header = *p++;
        const unsigned len_bytes = header & 0x0F, off_bytes = header >> 4;
        if (len_bytes == 0 || len_bytes > 8 || off_bytes > 8 || p + len_bytes + off_bytes > end) return EIO;
        uint64_t length = 0;
        for (unsigned i = 0; i < len_bytes; ++i) length |= (uint64_t)p[i] << (8 * i);
        p += len_bytes;
        if (length == 0) return EIO;
        int rc;
        if (off_bytes) {
            int64_t delta = 0;
            for (unsigned i = 0; i < off_bytes; ++i) delta |= (int64_t)((uint64_t)p[i] << (8 * i));
            if (off_bytes < 8 && (p[off_bytes - 1] & 0x80)) delta |= -((int64_t)1 << (8 * off_bytes));
            p += off_bytes;
            lcn += delta;
            if (lcn < 0 || (uint64_t)lcn + length > total_clusters) return EIO;
            rc = runs_push(out, vcn, (uint64_t)lcn, length);
        } else {
            rc = runs_push(out, vcn, SPARSE_LCN, length);
        }
        if (rc) return rc;
        vcn += length;
    }
    return 0;
}

/* Lê bytes de dados não residentes; trechos esparsos e além de init_size são zero. */
static int runs_read(ntfs_vol* v, const runlist* r, uint64_t init_size, uint64_t offset, uint8_t* out, size_t len) {
    const uint64_t cs = v->cluster_size;
    size_t hint = 0;
    while (len) {
        if (offset >= init_size) { memset(out, 0, len); return 0; }
        const uint64_t vcn = offset / cs;
        const run* found = NULL;
        for (size_t i = hint; i < r->count; ++i)
            if (vcn >= r->runs[i].vcn && vcn < r->runs[i].vcn + r->runs[i].len) { found = &r->runs[i]; hint = i; break; }
        if (!found)
            for (size_t i = 0; i < hint; ++i)
                if (vcn >= r->runs[i].vcn && vcn < r->runs[i].vcn + r->runs[i].len) { found = &r->runs[i]; hint = i; break; }
        if (!found) return EIO;
        uint64_t avail = (found->vcn + found->len) * cs - offset;
        if (avail > init_size - offset) avail = init_size - offset;
        const size_t n = (size_t)(avail < len ? avail : len);
        if (found->lcn == SPARSE_LCN) memset(out, 0, n);
        else {
            int rc = rofs_vread(&v->base, (found->lcn + (vcn - found->vcn)) * cs + offset % cs, out, n);
            if (rc) return rc;
        }
        out += n;
        offset += n;
        len -= n;
    }
    return 0;
}

/* ---------- registros ---------- */

static int apply_fixup(uint8_t* buf, size_t size, const char* magic) {
    if (memcmp(buf, magic, 4) != 0) return EIO;
    const uint16_t usa_off = rofs_le16(buf + 4), usa_count = rofs_le16(buf + 6);
    if (usa_count == 0 || (size_t)usa_off + (size_t)usa_count * 2 > size || (size_t)(usa_count - 1) * 512 > size) return EIO;
    const uint16_t usn = rofs_le16(buf + usa_off);
    for (uint16_t i = 1; i < usa_count; ++i) {
        uint8_t* tail = buf + (size_t)i * 512 - 2;
        if (rofs_le16(tail) != usn) return EIO;
        tail[0] = buf[usa_off + i * 2];
        tail[1] = buf[usa_off + i * 2 + 1];
    }
    return 0;
}

static int read_record(ntfs_vol* v, uint64_t number, uint8_t* buf) {
    const uint64_t offset = number * v->record_size;
    if (offset >= v->mft_size) return EIO;
    int rc = runs_read(v, &v->mft, v->mft_size, offset, buf, v->record_size);
    if (rc) return rc;
    return apply_fixup(buf, v->record_size, "FILE");
}

/* Próximo atributo do registro: devolve o ponteiro ou NULL no fim. */
static const uint8_t* next_attr(const ntfs_vol* v, const uint8_t* rec, size_t* pos) {
    const uint32_t in_use = rofs_le32(rec + 0x18);
    const size_t limit = in_use < v->record_size ? in_use : v->record_size;
    if (*pos == 0) *pos = rofs_le16(rec + 0x14);
    if (*pos + 16 > limit) return NULL;
    const uint8_t* a = rec + *pos;
    if (rofs_le32(a) == AT_END) return NULL;
    const uint32_t len = rofs_le32(a + 4);
    if (len < 16 || *pos + len > limit || (len & 7)) return NULL;
    *pos += len;
    return a;
}

static bool attr_name_is(const uint8_t* a, const char* name) {
    const uint8_t name_len = a[9];
    const size_t want = name ? strlen(name) : 0;
    if (name_len != want) return false;
    const uint8_t* n = a + rofs_le16(a + 0x0A);
    for (size_t i = 0; i < want; ++i)
        if (rofs_le16(n + i * 2) != (uint8_t)name[i]) return false;
    return true;
}

static bool attr_sane(const ntfs_vol* v, const uint8_t* rec, const uint8_t* a) {
    const uint32_t len = rofs_le32(a + 4);
    const size_t base = (size_t)(a - rec);
    if (a[9] && (size_t)rofs_le16(a + 0x0A) + (size_t)a[9] * 2 > len) return false;
    if (a[8] == 0) return (size_t)rofs_le16(a + 0x14) + rofs_le32(a + 0x10) <= len && base + len <= v->record_size;
    return len >= 0x40;
}

/* Lê a lista de atributos ($ATTRIBUTE_LIST) do registro base, se houver. */
static int read_attr_list(ntfs_vol* v, const uint8_t* rec, uint8_t** list, size_t* list_len) {
    *list = NULL;
    *list_len = 0;
    size_t pos = 0;
    const uint8_t* a;
    while ((a = next_attr(v, rec, &pos))) {
        if (rofs_le32(a) != AT_ATTRIBUTE_LIST || !attr_sane(v, rec, a)) continue;
        if (a[8] == 0) {
            const uint32_t len = rofs_le32(a + 0x10);
            *list = (uint8_t*)malloc(len ? len : 1);
            if (!*list) return ENOMEM;
            memcpy(*list, a + rofs_le16(a + 0x14), len);
            *list_len = len;
            return 0;
        }
        runlist runs = {0};
        int rc = decode_runs(a, rofs_le32(a + 4), v->total_clusters, &runs);
        const uint64_t size = rofs_le64(a + 0x30);
        if (!rc && size > 16u * 1024 * 1024) rc = EIO;
        if (!rc) { *list = (uint8_t*)malloc(size ? size : 1); if (!*list) rc = ENOMEM; }
        if (!rc) rc = runs_read(v, &runs, rofs_le64(a + 0x38), 0, *list, (size_t)size);
        runs_free(&runs);
        if (rc) { free(*list); *list = NULL; return rc; }
        *list_len = (size_t)size;
        return 0;
    }
    return 0;
}

/* Acha o pedaço do atributo (tipo, nome) que começa em `lowest_vcn`, no
 * registro base ou num registro de extensão indicado pela lista de atributos.
 * `scratch` recebe o registro onde o atributo foi achado. */
static int find_attr(ntfs_vol* v, uint64_t base_no, const uint8_t* base, const uint8_t* list, size_t list_len,
                     uint32_t type, const char* name, uint64_t lowest_vcn, uint8_t* scratch, const uint8_t** out) {
    *out = NULL;
    uint64_t record = base_no;
    if (list) {
        bool found = false;
        for (size_t pos = 0; pos + 0x1A <= list_len;) {
            const uint8_t* e = list + pos;
            const uint16_t len = rofs_le16(e + 4);
            if (len < 0x1A || pos + len > list_len) return EIO;
            if (rofs_le32(e) == type && rofs_le64(e + 8) == lowest_vcn) {
                const uint8_t name_len = e[6];
                const size_t want = name ? strlen(name) : 0;
                bool same = name_len == want && (size_t)e[7] + want * 2 <= len;
                for (size_t i = 0; same && i < want; ++i)
                    if (rofs_le16(e + e[7] + i * 2) != (uint8_t)name[i]) same = false;
                if (same) { record = MFT_REF(rofs_le64(e + 0x10)); found = true; break; }
            }
            pos += len;
        }
        if (!found) return ENOENT;
    }
    const uint8_t* rec = base;
    if (record != base_no) {
        int rc = read_record(v, record, scratch);
        if (rc) return rc;
        if (MFT_REF(rofs_le64(scratch + 0x20)) != base_no) return EIO;
        rec = scratch;
    }
    size_t pos = 0;
    const uint8_t* a;
    while ((a = next_attr(v, rec, &pos))) {
        if (rofs_le32(a) != type || !attr_name_is(a, name) || !attr_sane(v, rec, a)) continue;
        if (a[8] == 0) { if (lowest_vcn != 0) continue; }
        else if (rofs_le64(a + 0x10) != lowest_vcn) continue;
        *out = a;
        return 0;
    }
    return ENOENT;
}

static void attr_free(attr_data* d) {
    free(d->value);
    runs_free(&d->runs);
    memset(d, 0, sizeof *d);
}

/* Junta todos os pedaços de um atributo. */
static int load_attr(ntfs_vol* v, uint64_t base_no, const uint8_t* base, uint32_t type, const char* name, attr_data* d) {
    memset(d, 0, sizeof *d);
    uint8_t* list = NULL;
    size_t list_len = 0;
    int rc = read_attr_list(v, base, &list, &list_len);
    if (rc) return rc;
    uint8_t* scratch = (uint8_t*)malloc(v->record_size);
    if (!scratch) { free(list); return ENOMEM; }
    uint64_t lowest = 0;
    for (int pieces = 0; pieces < 65536; ++pieces) {
        const uint8_t* a;
        rc = find_attr(v, base_no, base, list, list_len, type, name, lowest, scratch, &a);
        if (rc == ENOENT && list && pieces == 0) /* lista sem a entrada: tenta o registro base */
            rc = find_attr(v, base_no, base, NULL, 0, type, name, lowest, scratch, &a);
        if (rc) break;
        if (a[8] == 0) {
            const uint32_t len = rofs_le32(a + 0x10);
            d->resident = true;
            d->flags = rofs_le16(a + 0x0C);
            d->value = (uint8_t*)malloc(len ? len : 1);
            if (!d->value) { rc = ENOMEM; break; }
            memcpy(d->value, a + rofs_le16(a + 0x14), len);
            d->value_len = len;
            d->data_size = d->init_size = d->alloc_size = len;
            break;
        }
        if (pieces == 0) {
            d->flags = rofs_le16(a + 0x0C);
            d->alloc_size = rofs_le64(a + 0x28);
            d->data_size = rofs_le64(a + 0x30);
            d->init_size = rofs_le64(a + 0x38);
            if (d->init_size > d->data_size) d->init_size = d->data_size;
        }
        rc = decode_runs(a, rofs_le32(a + 4), v->total_clusters, &d->runs);
        if (rc) break;
        const uint64_t highest = rofs_le64(a + 0x18);
        if (highest < lowest) { rc = EIO; break; }
        lowest = highest + 1;
        if (lowest * v->cluster_size >= d->alloc_size || !list) break;
    }
    free(scratch);
    free(list);
    if (!rc && !d->resident) {
        /* Os trechos precisam cobrir os dados até init_size. */
        uint64_t covered = 0;
        for (size_t i = 0; i < d->runs.count; ++i)
            if (d->runs.runs[i].vcn + d->runs.runs[i].len > covered) covered = d->runs.runs[i].vcn + d->runs.runs[i].len;
        if (covered * v->cluster_size < d->init_size) rc = EIO;
    }
    if (rc) attr_free(d);
    return rc;
}

static int attr_read(ntfs_vol* v, const attr_data* d, uint64_t offset, uint8_t* out, size_t len) {
    if (offset > d->data_size || len > d->data_size - offset) return EIO;
    if (d->resident) { memcpy(out, d->value + offset, len); return 0; }
    return runs_read(v, &d->runs, d->init_size, offset, out, len);
}

/* ---------- nomes ---------- */

static size_t utf16_to_utf8(const uint8_t* src, size_t units, char* out, size_t out_size) {
    size_t o = 0;
    for (size_t i = 0; i < units; ++i) {
        uint32_t c = rofs_le16(src + i * 2);
        if (c >= 0xD800 && c < 0xDC00 && i + 1 < units) {
            const uint32_t lo = rofs_le16(src + (i + 1) * 2);
            if (lo >= 0xDC00 && lo < 0xE000) { c = 0x10000 + ((c - 0xD800) << 10) + (lo - 0xDC00); ++i; }
        }
        if (c == 0 || c == '/') c = '_';
        char tmp[4];
        size_t n;
        if (c < 0x80) { tmp[0] = (char)c; n = 1; }
        else if (c < 0x800) { tmp[0] = (char)(0xC0 | (c >> 6)); tmp[1] = (char)(0x80 | (c & 0x3F)); n = 2; }
        else if (c < 0x10000) { tmp[0] = (char)(0xE0 | (c >> 12)); tmp[1] = (char)(0x80 | ((c >> 6) & 0x3F)); tmp[2] = (char)(0x80 | (c & 0x3F)); n = 3; }
        else { tmp[0] = (char)(0xF0 | (c >> 18)); tmp[1] = (char)(0x80 | ((c >> 12) & 0x3F)); tmp[2] = (char)(0x80 | ((c >> 6) & 0x3F)); tmp[3] = (char)(0x80 | (c & 0x3F)); n = 4; }
        if (o + n + 1 > out_size) break;
        memcpy(out + o, tmp, n);
        o += n;
    }
    out[o] = 0;
    return o;
}

static int64_t ntfs_time(uint64_t t) {
    return (int64_t)(t / 10000000ULL) - 11644473600LL;
}

/* ---------- operações ---------- */

typedef struct { attr_data data; } ntfs_file;

static int load_record(ntfs_vol* v, uint64_t id, uint8_t** rec) {
    *rec = (uint8_t*)malloc(v->record_size);
    if (!*rec) return ENOMEM;
    int rc = read_record(v, id, *rec);
    if (!rc && !(rofs_le16(*rec + 0x16) & 0x1)) rc = ENOENT;          /* registro livre */
    if (!rc && MFT_REF(rofs_le64(*rec + 0x20)) != 0) rc = EIO;        /* não é registro base */
    if (rc) { free(*rec); *rec = NULL; }
    return rc;
}

static int ntfs_stat_node(rofs_vol* vol, uint64_t id, rofs_stat* st) {
    ntfs_vol* v = (ntfs_vol*)vol;
    uint8_t* rec;
    int rc = load_record(v, id, &rec);
    if (rc) return rc;
    memset(st, 0, sizeof *st);
    st->id = id;
    st->kind = (rofs_le16(rec + 0x16) & 0x2) ? ROFS_DIR : ROFS_FILE;
    size_t pos = 0;
    const uint8_t* a;
    while ((a = next_attr(v, rec, &pos))) {
        if (rofs_le32(a) == AT_STANDARD_INFORMATION && a[8] == 0 && attr_sane(v, rec, a) && rofs_le32(a + 0x10) >= 0x10)
            st->mtime = ntfs_time(rofs_le64(a + rofs_le16(a + 0x14) + 0x08));
    }
    if (st->kind == ROFS_FILE) {
        attr_data d;
        rc = load_attr(v, id, rec, AT_DATA, NULL, &d);
        if (rc == ENOENT) { rc = 0; st->kind = ROFS_OTHER; }
        else if (!rc) { st->size = d.data_size; attr_free(&d); }
    }
    free(rec);
    return rc;
}

static int ntfs_open_node(rofs_vol* vol, uint64_t id, void** handle, rofs_stat* st) {
    ntfs_vol* v = (ntfs_vol*)vol;
    int rc = ntfs_stat_node(vol, id, st);
    if (rc) return rc;
    if (st->kind != ROFS_FILE) return EINVAL;
    uint8_t* rec;
    rc = load_record(v, id, &rec);
    if (rc) return rc;
    ntfs_file* f = (ntfs_file*)calloc(1, sizeof *f);
    if (!f) { free(rec); return ENOMEM; }
    rc = load_attr(v, id, rec, AT_DATA, NULL, &f->data);
    free(rec);
    if (!rc && !f->data.resident && (f->data.flags & (ATTR_COMPRESSED | ATTR_ENCRYPTED))) rc = ENOTSUP;
    if (rc) { attr_free(&f->data); free(f); return rc; }
    st->size = f->data.data_size;
    *handle = f;
    return 0;
}

static int ntfs_pread(rofs_vol* vol, void* handle, uint64_t offset, void* buf, size_t len) {
    return attr_read((ntfs_vol*)vol, &((ntfs_file*)handle)->data, offset, (uint8_t*)buf, len);
}

static void ntfs_close_node(rofs_vol* vol, void* handle) {
    (void)vol;
    ntfs_file* f = (ntfs_file*)handle;
    if (!f) return;
    attr_free(&f->data);
    free(f);
}

/* Percorre as entradas de um nó de índice $I30. */
static int parse_index(const uint8_t* entries, size_t size, rofs_entry_cb cb, void* user, int* stop) {
    char name[768];
    size_t pos = 0;
    while (pos + 0x10 <= size) {
        const uint8_t* e = entries + pos;
        const uint16_t len = rofs_le16(e + 8);
        const uint16_t key_len = rofs_le16(e + 0x0A);
        const uint16_t flags = rofs_le16(e + 0x0C);
        if (flags & 0x2) break;                       /* última entrada */
        if (len < 0x10 || pos + len > size) return EIO;
        if (key_len >= 0x42 && (size_t)0x10 + key_len <= len) {
            const uint8_t* fn = e + 0x10;
            const uint8_t name_len = fn[0x40], space = fn[0x41];
            const uint64_t ref = MFT_REF(rofs_le64(e));
            if (space != 2 && ref >= 16 && (size_t)0x42 + name_len * 2 <= key_len) {
                utf16_to_utf8(fn + 0x42, name_len, name, sizeof name);
                if (name[0] && cb(user, name, ref)) { *stop = 1; return 0; }
            }
        }
        pos += len;
    }
    return 0;
}

static int ntfs_list_dir(rofs_vol* vol, uint64_t dir_id, rofs_entry_cb cb, void* user) {
    ntfs_vol* v = (ntfs_vol*)vol;
    uint8_t* rec;
    int rc = load_record(v, dir_id, &rec);
    if (rc) return rc;
    if (!(rofs_le16(rec + 0x16) & 0x2)) { free(rec); return ENOTDIR; }
    attr_data root, alloc = {0}, bitmap = {0};
    rc = load_attr(v, dir_id, rec, AT_INDEX_ROOT, "$I30", &root);
    if (rc) { free(rec); return rc == ENOENT ? EIO : rc; }
    int stop = 0;
    uint8_t* block = NULL;
    if (!root.resident || root.value_len < 0x20) rc = EIO;
    if (!rc) {
        const uint8_t* hdr = root.value + 0x10;
        const uint32_t first = rofs_le32(hdr), used = rofs_le32(hdr + 4);
        if ((size_t)0x10 + used > root.value_len || first > used) rc = EIO;
        else rc = parse_index(hdr + first, used - first, cb, user, &stop);
        if (!rc && !stop && (hdr[0x0C] & 0x1)) {
            const uint32_t block_size = rofs_le32(root.value + 8);
            rc = load_attr(v, dir_id, rec, AT_INDEX_ALLOCATION, "$I30", &alloc);
            if (!rc) rc = load_attr(v, dir_id, rec, AT_BITMAP, "$I30", &bitmap);
            if (!rc && (block_size < 512 || block_size > 65536 || (block_size & (block_size - 1)))) rc = EIO;
            if (!rc) { block = (uint8_t*)malloc(block_size); if (!block) rc = ENOMEM; }
            uint8_t* bits = NULL;
            if (!rc) { bits = (uint8_t*)malloc(bitmap.data_size ? bitmap.data_size : 1); if (!bits) rc = ENOMEM; }
            if (!rc) rc = attr_read(v, &bitmap, 0, bits, (size_t)bitmap.data_size);
            const uint64_t blocks = alloc.data_size / block_size;
            for (uint64_t i = 0; !rc && !stop && i < blocks; ++i) {
                if (i / 8 >= bitmap.data_size || !(bits[i / 8] & (1u << (i % 8)))) continue;
                rc = attr_read(v, &alloc, i * block_size, block, block_size);
                if (!rc) rc = apply_fixup(block, block_size, "INDX");
                if (rc) break;
                const uint8_t* ih = block + 0x18;
                const uint32_t first_e = rofs_le32(ih), used_e = rofs_le32(ih + 4);
                if ((size_t)0x18 + used_e > block_size || first_e > used_e) { rc = EIO; break; }
                rc = parse_index(ih + first_e, used_e - first_e, cb, user, &stop);
            }
            free(bits);
        }
    }
    free(block);
    attr_free(&root);
    attr_free(&alloc);
    attr_free(&bitmap);
    free(rec);
    return rc;
}

static int ntfs_statvfs(rofs_vol* vol, uint64_t* block_size, uint64_t* total, uint64_t* free_blocks) {
    ntfs_vol* v = (ntfs_vol*)vol;
    *block_size = v->cluster_size;
    *total = v->total_clusters;
    *free_blocks = 0;
    return 0;
}

static void ntfs_umount(rofs_vol* vol) {
    ntfs_vol* v = (ntfs_vol*)vol;
    runs_free(&v->mft);
    free(v);
}

static const rofs_fs_ops ntfs_ops = {
    ROFS_TYPE_NTFS, ntfs_umount, ntfs_list_dir, ntfs_stat_node, ntfs_open_node,
    ntfs_pread, ntfs_close_node, ntfs_statvfs, true,
};

int rofs_ntfs_mount(rofs_read_fn read, void* ctx, uint64_t size, rofs_vol** out) {
    uint8_t boot[512];
    int rc = read(ctx, 0, boot, sizeof boot);
    if (rc) return rc;
    if (!rofs_probe_ntfs(boot)) return EINVAL;
    const uint32_t sector = rofs_le16(boot + 0x0B);
    uint32_t spc = boot[0x0D];
    if (spc > 0x80) spc = 1u << (256 - spc);
    const int8_t rec_raw = (int8_t)boot[0x40];
    if (sector < 256 || sector > 4096 || (sector & (sector - 1)) || spc == 0 || spc > 65536) return EINVAL;
    ntfs_vol* v = (ntfs_vol*)calloc(1, sizeof *v);
    if (!v) return ENOMEM;
    v->base.ops = &ntfs_ops;
    v->base.read = read;
    v->base.ctx = ctx;
    v->base.size = size;
    v->base.root_id = 5;
    v->cluster_size = sector * spc;
    v->record_size = rec_raw < 0 ? (1u << (uint8_t)(-rec_raw)) : (uint32_t)rec_raw * v->cluster_size;
    v->total_clusters = rofs_le64(boot + 0x28) * sector / v->cluster_size;
    v->mft_lcn = rofs_le64(boot + 0x30);
    if (v->record_size < 1024 || v->record_size > 65536 || (v->record_size & (v->record_size - 1)) ||
        v->cluster_size > (2u << 20) || v->mft_lcn >= v->total_clusters ||
        v->total_clusters > size / v->cluster_size + 1) {
        free(v);
        return EINVAL;
    }
    /* Os 16 primeiros registros do MFT são contíguos: bastam para ler o $MFT. */
    const uint64_t first_len = (16ull * v->record_size + v->cluster_size - 1) / v->cluster_size;
    rc = runs_push(&v->mft, 0, v->mft_lcn, first_len);
    v->mft_size = 16ull * v->record_size;
    uint8_t* rec = NULL;
    if (!rc) { rec = (uint8_t*)malloc(v->record_size); if (!rec) rc = ENOMEM; }
    if (!rc) rc = read_record(v, 0, rec);
    attr_data mft;
    if (!rc) rc = load_attr(v, 0, rec, AT_DATA, NULL, &mft);
    if (!rc && mft.resident) { attr_free(&mft); rc = EIO; }
    if (!rc) {
        runs_free(&v->mft);
        v->mft = mft.runs;
        v->mft_size = mft.data_size;
        mft.runs.runs = NULL;
        attr_free(&mft);
    }
    free(rec);
    rofs_stat root;
    if (!rc) rc = ntfs_stat_node(&v->base, 5, &root);
    if (!rc && root.kind != ROFS_DIR) rc = EINVAL;
    if (rc) { ntfs_umount(&v->base); return rc; }
    *out = &v->base;
    return 0;
}
