/* Teste de host dos leitores EXT/NTFS do SFM: monta uma imagem, percorre a
 * árvore e imprime tipo, tamanho e CRC32 de cada item (leitura em pedaços de
 * tamanhos variados para pegar erro de deslocamento). */
#include "storage/rofs/rofs.h"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int g_fd = -1;
static unsigned long g_reads = 0;

static int image_read(void* ctx, uint64_t offset, void* buf, size_t size) {
    (void)ctx;
    ++g_reads;
    size_t done = 0;
    while (done < size) {
        ssize_t n = pread(g_fd, (char*)buf + done, size - done, (off_t)(offset + done));
        if (n <= 0) return EIO;
        done += (size_t)n;
    }
    return 0;
}

static uint32_t crc32_update(uint32_t crc, const unsigned char* p, size_t n) {
    crc = ~crc;
    for (size_t i = 0; i < n; ++i) {
        crc ^= p[i];
        for (int k = 0; k < 8; ++k) crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1)));
    }
    return ~crc;
}

static int walk(rofs_vol* vol, const char* path) {
    rofs_dir* dir;
    int rc = rofs_opendir(vol, path[0] ? path : "/", &dir);
    if (rc) { fprintf(stderr, "opendir %s: %d\n", path, rc); return rc; }
    char name[1024];
    rofs_stat st;
    static const size_t chunks[] = {1, 4093, 65536, 777, 1 << 20, 512, 3};
    while (rofs_readdir(dir, name, sizeof name, &st) == 0) {
        char child[4096];
        snprintf(child, sizeof child, "%s/%s", path, name);
        if (st.kind == ROFS_DIR) {
            printf("D\t0\t00000000\t%s\n", child);
            if ((rc = walk(vol, child))) break;
        } else if (st.kind == ROFS_FILE) {
            rofs_file* f;
            if ((rc = rofs_open(vol, child, &f))) { fprintf(stderr, "open %s: %d\n", child, rc); break; }
            uint32_t crc = 0;
            uint64_t offset = 0;
            unsigned char* buf = malloc(1 << 20);
            for (int i = 0; offset < st.size; ++i) {
                size_t got = 0;
                if ((rc = rofs_pread(f, offset, buf, chunks[i % 7], &got)) || got == 0) { if (!rc) rc = EIO; break; }
                crc = crc32_update(crc, buf, got);
                offset += got;
            }
            free(buf);
            rofs_close(f);
            if (rc) { fprintf(stderr, "read %s: %d\n", child, rc); break; }
            printf("F\t%llu\t%08x\t%s\n", (unsigned long long)st.size, crc, child);
        } else {
            printf("O\t0\t00000000\t%s\n", child);
        }
    }
    rofs_closedir(dir);
    return rc;
}

int main(int argc, char** argv) {
    if (argc < 3) return 2;
    g_fd = open(argv[1], O_RDONLY);
    if (g_fd < 0) return 2;
    struct stat sb;
    fstat(g_fd, &sb);
    const int type = strcmp(argv[2], "ntfs") == 0 ? ROFS_TYPE_NTFS : ROFS_TYPE_EXT;
    unsigned char head[4096];
    if (pread(g_fd, head, sizeof head, 0) != (ssize_t)sizeof head) return 2;
    if (type == ROFS_TYPE_EXT ? !rofs_probe_ext(head) : !rofs_probe_ntfs(head)) { fprintf(stderr, "probe falhou\n"); return 3; }
    rofs_vol* vol;
    int rc = rofs_mount(type, image_read, NULL, (uint64_t)sb.st_size, &vol);
    if (rc) { fprintf(stderr, "mount: %d\n", rc); return 4; }
    if (argc > 3) {
        /* Consultas extras: caminho -> tipo/tamanho ou código de erro. */
        for (int i = 3; i < argc; ++i) {
            rofs_stat st;
            rc = rofs_stat_path(vol, argv[i], &st);
            if (rc) printf("ERR\t%d\t%s\n", rc, argv[i]);
            else printf("STAT\t%d\t%llu\t%s\n", st.kind, (unsigned long long)st.size, argv[i]);
        }
        rc = 0;
    } else {
        rc = walk(vol, "");
        uint64_t bs, total, avail;
        if (!rc && rofs_statvfs(vol, &bs, &total, &avail) == 0)
            fprintf(stderr, "versao=%d bloco=%llu total=%llu leituras=%lu\n", rofs_ext_version(vol),
                    (unsigned long long)bs, (unsigned long long)total, g_reads);
    }
    rofs_umount(vol);
    return rc ? 5 : 0;
}
