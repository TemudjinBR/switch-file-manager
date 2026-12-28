// Switch File Manager — instalação a partir de origem remota. Compilado com
// exceções; a origem (Drive/curl) não usa exceções, então toda exceção
// lançada dentro do sink é guardada e relançada depois que a leitura volta.
#include "install/remote_package.hpp"

#include <cstring>
#include <exception>

#include "nx/nca_writer.h"
#include "sfm_install_hooks.hpp"
#include "util/error.hpp"

namespace sfm::install {
namespace {
constexpr size_t kReport = 0x400000; // relatar progresso a cada 4 MiB

template <class Package, class Entry>
void streamEntry(Package& package, const sfm::games::RemoteSource& source, const Entry* entry,
                 const NcmContentId& ncaId, std::shared_ptr<nx::ncm::ContentStorage>& storage) {
    if (!entry) THROW_FORMAT("NCA listado no CNMT não existe no pacote");
    const std::string name = package.GetFileEntryName(entry);
    const u64 size = entry->fileSize;
    if (size == 0) THROW_FORMAT("NCA vazio: %s", name.c_str());
    const u64 start = package.GetDataOffset() + entry->dataOffset;
    NcaWriter writer(ncaId, storage);
    std::exception_ptr failure;
    u64 received = 0, pending = 0;
    sfm::install::hooks::reportBytes(0, name);
    auto sink = [&](const std::uint8_t* data, std::size_t length) {
        try {
            if (length > size - received) THROW_FORMAT("Servidor enviou mais dados que o esperado");
            writer.write(data, length);
            received += length;
            pending += length;
            if (pending >= kReport) {
                sfm::install::hooks::reportBytes(pending, name);
                pending = 0;
            }
            return true;
        } catch (...) {
            failure = std::current_exception();
            return false;
        }
    };
    // Queda de rede: continua do byte em que parou (o gravador mantém o estado).
    for (unsigned attempt = 0;;) {
        std::string error;
        const u64 before = received;
        const bool ok = source.read(start + received, start + size - 1, sink, error);
        if (failure) std::rethrow_exception(failure);
        if (ok) break;
        if (received > before) attempt = 0; // houve progresso: recomeça a contagem
        const bool retry = !source.retryable || source.retryable();
        if (!retry || !sfm::install::hooks::waitToRetry(++attempt, error))
            THROW_FORMAT("%s", error.empty() ? "Falha ao baixar o jogo" : error.c_str());
    }
    if (received != size) THROW_FORMAT("Download incompleto de %s", name.c_str());
    sfm::install::hooks::reportBytes(pending, name);
    if (!writer.close()) THROW_FORMAT("Falha ao concluir a gravação de %s", name.c_str());
}
} // namespace

void remoteRead(const sfm::games::RemoteSource& source, void* buf, uint64_t offset, size_t size) {
    if (size == 0) return;
    u8* out = static_cast<u8*>(buf);
    size_t received = 0;
    for (unsigned attempt = 0;;) {
        std::string error;
        const bool ok = source.read(offset + received, offset + size - 1, [&](const std::uint8_t* data, std::size_t length) {
            if (length > size - received) return false;
            memcpy(out + received, data, length);
            received += length;
            return true;
        }, error);
        if (ok && received == size) return;
        const bool retry = !source.retryable || source.retryable();
        if (!retry || !sfm::install::hooks::waitToRetry(++attempt, error))
            THROW_FORMAT("%s", error.empty() ? "Falha ao ler o cabeçalho do jogo" : error.c_str());
    }
}

void RemoteNSP::StreamToPlaceholder(std::shared_ptr<nx::ncm::ContentStorage>& storage, NcmContentId ncaId) {
    streamEntry(*this, m_source, this->GetFileEntryByNcaId(ncaId), ncaId, storage);
}
void RemoteNSP::BufferData(void* buf, off_t offset, size_t size) { remoteRead(m_source, buf, u64(offset), size); }
void RemoteXCI::StreamToPlaceholder(std::shared_ptr<nx::ncm::ContentStorage>& storage, NcmContentId ncaId) {
    streamEntry(*this, m_source, this->GetFileEntryByNcaId(ncaId), ncaId, storage);
}
void RemoteXCI::BufferData(void* buf, off_t offset, size_t size) { remoteRead(m_source, buf, u64(offset), size); }
} // namespace sfm::install
