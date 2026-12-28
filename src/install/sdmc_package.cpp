// Switch File Manager — leitura de NSP/NSZ/XCI/XCZ do microSD para o motor de
// instalação. Escrito para o SFM (substitui sdmc_nsp.cpp/sdmc_xci.cpp do TinWoo):
// erros de leitura agora interrompem a instalação em vez de serem ignorados.
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <memory>

#include "install/sdmc_nsp.hpp"
#include "install/sdmc_xci.hpp"
#include "nx/nca_writer.h"
#include "sfm_install_hooks.hpp"
#include "util/error.hpp"

namespace {
constexpr size_t kChunk = 0x400000; // 4 MiB

FILE* openPackage(const std::string& path) {
    FILE* file = fopen(path.c_str(), "rb");
    if (!file) THROW_FORMAT("Não foi possível abrir %s (errno %d)", path.c_str(), errno);
    setvbuf(file, nullptr, _IONBF, 0);
    return file;
}

void readAt(FILE* file, void* buf, off_t offset, size_t size) {
    if (fseeko(file, offset, SEEK_SET) != 0) THROW_FORMAT("Falha ao posicionar a leitura (errno %d)", errno);
    if (fread(buf, 1, size, file) != size) THROW_FORMAT("Leitura incompleta do pacote (errno %d)", errno);
}

template <class Package, class Entry>
void streamEntry(Package& package, FILE* file, const Entry* entry, const NcmContentId& ncaId,
                 std::shared_ptr<nx::ncm::ContentStorage>& storage) {
    if (!entry) THROW_FORMAT("NCA listado no CNMT não existe no pacote");
    const std::string name = package.GetFileEntryName(entry);
    const u64 size = entry->fileSize;
    const u64 start = package.GetDataOffset() + entry->dataOffset;
    NcaWriter writer(ncaId, storage);
    auto buffer = std::make_unique<u8[]>(kChunk);
    sfm::install::hooks::reportBytes(0, name);
    for (u64 offset = 0; offset < size;) {
        const size_t chunk = size - offset < kChunk ? size_t(size - offset) : kChunk;
        readAt(file, buffer.get(), off_t(start + offset), chunk);
        writer.write(buffer.get(), chunk);
        offset += chunk;
        sfm::install::hooks::reportBytes(chunk, name);
    }
    if (!writer.close()) THROW_FORMAT("Falha ao concluir a gravação de %s", name.c_str());
}
} // namespace

namespace tin::install::nsp {
SDMCNSP::SDMCNSP(std::string path) : m_nspFile(openPackage(path)) {}
SDMCNSP::~SDMCNSP() { if (m_nspFile) fclose(m_nspFile); }
void SDMCNSP::StreamToPlaceholder(std::shared_ptr<nx::ncm::ContentStorage>& storage, NcmContentId ncaId) {
    streamEntry(*this, m_nspFile, this->GetFileEntryByNcaId(ncaId), ncaId, storage);
}
void SDMCNSP::BufferData(void* buf, off_t offset, size_t size) { readAt(m_nspFile, buf, offset, size); }
} // namespace tin::install::nsp

namespace tin::install::xci {
SDMCXCI::SDMCXCI(std::string path) : m_xciFile(openPackage(path)) {}
SDMCXCI::~SDMCXCI() { if (m_xciFile) fclose(m_xciFile); }
void SDMCXCI::StreamToPlaceholder(std::shared_ptr<nx::ncm::ContentStorage>& storage, NcmContentId ncaId) {
    streamEntry(*this, m_xciFile, this->GetFileEntryByNcaId(ncaId), ncaId, storage);
}
void SDMCXCI::BufferData(void* buf, off_t offset, size_t size) { readAt(m_xciFile, buf, offset, size); }
} // namespace tin::install::xci
