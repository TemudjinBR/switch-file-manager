// Switch File Manager — pacotes NSP/XCI lidos de uma origem remota (Drive, link).
#pragma once
#include "games/game_install.h"
#include "install/nsp.hpp"
#include "install/xci.hpp"

namespace sfm::install {
class RemoteNSP : public tin::install::nsp::NSP {
  public:
    explicit RemoteNSP(const sfm::games::RemoteSource& source) : m_source(source) {}
    void StreamToPlaceholder(std::shared_ptr<nx::ncm::ContentStorage>& storage, NcmContentId ncaId) override;
    void BufferData(void* buf, off_t offset, size_t size) override;

  private:
    const sfm::games::RemoteSource& m_source;
};

class RemoteXCI : public tin::install::xci::XCI {
  public:
    explicit RemoteXCI(const sfm::games::RemoteSource& source) : m_source(source) {}
    void StreamToPlaceholder(std::shared_ptr<nx::ncm::ContentStorage>& storage, NcmContentId ncaId) override;
    void BufferData(void* buf, off_t offset, size_t size) override;

  private:
    const sfm::games::RemoteSource& m_source;
};

// Lê [offset, offset+size) da origem para buf; lança exceção em falha.
void remoteRead(const sfm::games::RemoteSource& source, void* buf, uint64_t offset, size_t size);
} // namespace sfm::install
