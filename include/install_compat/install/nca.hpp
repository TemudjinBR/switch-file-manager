// Switch File Manager — layout do cabeçalho NCA (formato público, ver switchbrew.org/wiki/NCA).
// Escrito para o SFM; mesmos nomes de campos usados pelo código importado do Tinfoil/TinWoo.
#pragma once
#include <switch.h>

#define NCA_HEADER_SIZE 0x4000
#define MAGIC_NCA3 0x3341434E /* "NCA3" */

namespace tin::install {
struct NcaFsHeader {
    u8 version[2];
    u8 partition_type;
    u8 fs_type;
    u8 crypt_type;
    u8 reserved_5[0x3];
    u8 superblock_data[0x138];
    union {
        u64 section_ctr;
        struct {
            u32 section_ctr_low;
            u32 section_ctr_high;
        };
    };
    u8 reserved_148[0xB8];
} __attribute__((packed));
static_assert(sizeof(NcaFsHeader) == 0x200, "NcaFsHeader deve ter 0x200 bytes");

struct NcaSectionEntry {
    u32 media_start_offset;
    u32 media_end_offset;
    u8 reserved_8[0x8];
} __attribute__((packed));
static_assert(sizeof(NcaSectionEntry) == 0x10, "NcaSectionEntry deve ter 0x10 bytes");

struct NcaHeader {
    u8 fixed_key_sig[0x100];
    u8 npdm_key_sig[0x100];
    u32 magic;
    u8 distribution;
    u8 content_type;
    u8 m_cryptoType;
    u8 m_kaekIndex;
    u64 nca_size;
    u64 m_titleId;
    u8 reserved_218[0x4];
    u32 sdk_version;
    u8 m_cryptoType2;
    u8 reserved_221[0xF];
    u64 m_rightsId[2];
    NcaSectionEntry section_entries[4];
    u8 section_hashes[4 * 0x20];
    u8 m_keys[4 * 0x10];
    u8 reserved_340[0xC0];
    NcaFsHeader fs_headers[4];
} __attribute__((packed));
static_assert(sizeof(NcaHeader) == 0xC00, "NcaHeader deve ter 0xC00 bytes");
} // namespace tin::install
