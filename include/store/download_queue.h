// Switch File Manager — fila de downloads da loja: estados dos itens,
// pausar/retomar e persistência no cartão (a fila sobrevive a reiniciar o app).
// Lógica pura: quem executa os downloads é a tela (worker da torrente); a fila
// só guarda ordem, estado e progresso. Sem exceções: erros voltam por `err`.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace sfm::store {

enum class DlState { Pending, Running, Paused, Done, Failed };
// Rótulo curto do estado para a tela e para o sfm_diag.
const char* dlStateName(DlState state);

struct DlItem {
    std::string id;          // estável e único na fila ("dl1", "dl2"…); nunca é reusado
    std::string name;        // nome de exibição
    std::string source;      // URI magnet: ou caminho do .torrent no cartão (vazio = sem origem guardada)
    std::string destination; // caminho COMPLETO de saída (single-file) ou pasta base (multi-file)
    DlState state = DlState::Pending;
    uint64_t doneBytes = 0, totalBytes = 0; // progresso do último mark (0 = sem medição)
    std::string note;        // código/motivo da falha, mostrado na tela
};

class DownloadQueue {
  public:
    // Acrescenta ao fim da fila (FIFO). Devolve o id criado; "" se o nome ou a
    // origem forem vazios (item sem identidade não entra na fila).
    std::string add(const std::string& name, const std::string& source, const std::string& destination);
    bool remove(const std::string& id);
    const DlItem* find(const std::string& id) const;

    // Pausar guarda o progresso parcial; retomar devolve o item para a fila.
    bool pause(const std::string& id);  // Pendente ou Baixando → Pausado
    bool resume(const std::string& id); // Pausado ou Falhou → Pendente
    bool pauseAll();
    bool resumeAll();

    // Primeiro item executável na ordem da fila (Pendente); nullptr se todos
    // estão pausados, concluídos ou em execução.
    const DlItem* next() const;

    void markRunning(const std::string& id);
    void setProgress(const std::string& id, uint64_t done, uint64_t total);
    void markDone(const std::string& id, uint64_t done, uint64_t total);
    void markFailed(const std::string& id, uint64_t done, uint64_t total, const std::string& note);

    size_t size() const { return items_.size(); }
    bool empty() const { return items_.empty(); }
    const std::vector<DlItem>& items() const { return items_; }

    // Persistência: cabeçalho com assinatura + uma linha por item (campos
    // separados por '|', com escape). Arquivo ausente ou inválido resulta em
    // fila vazia sem derrubar a loja — `err` explica o que houve. Itens em
    // execução voltam como pendentes ao carregar (a sessão não sobrevive).
    bool save(const std::string& path, std::string& err) const;
    bool load(const std::string& path, std::string& err);

  private:
    std::vector<DlItem> items_;
    unsigned nextId_ = 1; // ids nunca são reusados, mesmo depois de remove
};

} // namespace sfm::store