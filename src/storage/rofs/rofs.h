/* Switch File Manager — leitura de HD em EXT2/3/4 e NTFS, só leitura.
 * Código próprio do SFM (licença MIT), sem partes GPL: não usa lwext4 nem
 * ntfs-3g. A camada de bloco vem da libusbhsfs (ISC) pelo callback de leitura.
 * Todos os retornos int são 0 (ok) ou um código errno. */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Lê `size` bytes a partir do byte `offset` do volume. 0 = ok, senão errno. */
typedef int (*rofs_read_fn)(void* ctx, uint64_t offset, void* buf, size_t size);

enum { ROFS_TYPE_EXT = 1, ROFS_TYPE_NTFS = 2 };
enum { ROFS_FILE = 0, ROFS_DIR = 1, ROFS_OTHER = 2 };

typedef struct rofs_vol rofs_vol;
typedef struct rofs_file rofs_file;
typedef struct rofs_dir rofs_dir;

typedef struct {
    int kind;        /* ROFS_FILE, ROFS_DIR ou ROFS_OTHER (link, dispositivo) */
    uint64_t size;
    int64_t mtime;   /* segundos desde 1970 */
    uint64_t id;     /* inode (EXT) ou registro do MFT (NTFS) */
} rofs_stat;

/* Reconhece o primeiro bloco de 4 KiB do volume. */
bool rofs_probe_ext(const uint8_t* first4k);
bool rofs_probe_ntfs(const uint8_t* first512);

int rofs_mount(int type, rofs_read_fn read, void* ctx, uint64_t volume_size, rofs_vol** out);
void rofs_umount(rofs_vol* vol);
int rofs_type(const rofs_vol* vol);
int rofs_ext_version(const rofs_vol* vol); /* 2, 3 ou 4; 0 no NTFS */

/* Caminhos absolutos dentro do volume, separados por '/'. */
int rofs_stat_path(rofs_vol* vol, const char* path, rofs_stat* st);
int rofs_open(rofs_vol* vol, const char* path, rofs_file** out);
int rofs_pread(rofs_file* file, uint64_t offset, void* buf, size_t len, size_t* got);
void rofs_file_stat(const rofs_file* file, rofs_stat* st);
void rofs_close(rofs_file* file);

int rofs_opendir(rofs_vol* vol, const char* path, rofs_dir** out);
/* 0 com a próxima entrada; ENOENT no fim. */
int rofs_readdir(rofs_dir* dir, char* name, size_t name_size, rofs_stat* st);
void rofs_rewinddir(rofs_dir* dir);
void rofs_closedir(rofs_dir* dir);

int rofs_statvfs(rofs_vol* vol, uint64_t* block_size, uint64_t* total_blocks, uint64_t* free_blocks);

#ifdef __cplusplus
}
#endif
