// Switch File Manager — layout HFS0 (formato público, ver switchbrew.org/wiki/XCI).
#pragma once
#include <switch/types.h>

#define MAGIC_HFS0 0x30534648 /* "HFS0" */

namespace tin::install {
struct HFS0FileEntry {
    u64 dataOffset;
    u64 fileSize;
    u32 stringTableOffset;
    u32 hashedSize;
    u64 padding;
    unsigned char hash[0x20];
} __attribute__((packed));
static_assert(sizeof(HFS0FileEntry) == 0x40, "HFS0FileEntry deve ter 0x40 bytes");

struct HFS0BaseHeader {
    u32 magic;
    u32 numFiles;
    u32 stringTableSize;
    u32 reserved;
} __attribute__((packed));
static_assert(sizeof(HFS0BaseHeader) == 0x10, "HFS0BaseHeader deve ter 0x10 bytes");

// Cabeçalho, depois numFiles entradas, depois a tabela de nomes.
NX_INLINE const HFS0FileEntry* hfs0GetFileEntry(const HFS0BaseHeader* header, u32 i) {
    if (i >= header->numFiles) return NULL;
    const u8* base = reinterpret_cast<const u8*>(header) + sizeof(HFS0BaseHeader);
    return reinterpret_cast<const HFS0FileEntry*>(base + u64(i) * sizeof(HFS0FileEntry));
}
NX_INLINE const char* hfs0GetStringTable(const HFS0BaseHeader* header) {
    const u8* base = reinterpret_cast<const u8*>(header) + sizeof(HFS0BaseHeader);
    return reinterpret_cast<const char*>(base + u64(header->numFiles) * sizeof(HFS0FileEntry));
}
NX_INLINE u64 hfs0GetHeaderSize(const HFS0BaseHeader* header) {
    return sizeof(HFS0BaseHeader) + u64(header->numFiles) * sizeof(HFS0FileEntry) + header->stringTableSize;
}
NX_INLINE const char* hfs0GetFileName(const HFS0BaseHeader* header, const HFS0FileEntry* entry) {
    return hfs0GetStringTable(header) + entry->stringTableOffset;
}
NX_INLINE const char* hfs0GetFileName(const HFS0BaseHeader* header, u32 i) {
    return hfs0GetFileName(header, hfs0GetFileEntry(header, i));
}
} // namespace tin::install
