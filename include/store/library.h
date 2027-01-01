// Switch File Manager — biblioteca da loja: índice no cartão, atualização pela
// internet e o carregador em segundo plano que a tela consulta.
#pragma once

#include "store/catalog.h"
#include "store/catalog_net.h"

#include <atomic>
#include <functional>
#include <mutex>
#include <pthread.h>
#include <string>
#include <vector>

namespace sfm::store {

enum class Stage { Opening, Checking, Downloading, Indexing, Saving };

struct LibraryOptions {
    std::string language = "pt";      // idioma do SFM → arquivo do catálogo
    std::string cacheDir;             // pasta da loja no cartão
    std::vector<std::string> mirrors; // URLs base ('/' no fim); vazio = GitLab, GitVerse
    FetchFn fetch;                    // vazio = httpFetch (costura de teste)
    int timeoutMs = 20000;
    // Andamento (total 0 = desconhecido); false cancela.
    std::function<bool(Stage, uint64_t done, uint64_t total)> progress;
};

// Abre o que já está no cartão, sem rede. Reconstrói o índice só quando ele não
// serve para o arquivo presente; `reason` diz por quê ("" = reaproveitado).
bool openLibrary(const LibraryOptions& options, StoreIndex& index, std::string& reason, std::string& err);

// Consulta os espelhos. O catálogo só é baixado e reindexado quando a versão
// publicada mudou: os espelhos servem o mesmo conteúdo com hashes diferentes
// (o endereço das capas muda), então hash diferente não significa novidade.
enum class Update { Unchanged, Changed, Failed, Cancelled };
Update updateLibrary(const LibraryOptions& options, StoreIndex& index, std::string& err);

// Roda as duas funções acima numa thread própria. A tela chama snapshot() e
// take() a cada quadro e continua respondendo.
class LibraryLoader {
  public:
    struct Snapshot {
        bool running = false;
        Stage stage = Stage::Opening;
        uint64_t done = 0, total = 0;
    };
    struct Event {
        bool hasIndex = false; // índice novo para a tela adotar
        StoreIndex index;
        bool finished = false; // última entrega desta execução
        bool online = false;   // consultou a internet
        Update update = Update::Unchanged;
        std::string error;
    };
    ~LibraryLoader() { stop(); }
    // online: consulta os espelhos mesmo com a biblioteca pronta. Sem biblioteca
    // no cartão a internet é consultada de qualquer jeito. false = já em execução.
    bool start(LibraryOptions options, bool online);
    void stop(); // cancela e espera terminar
    Snapshot snapshot() const;
    bool take(Event& event);

  private:
    static void* entry(void* self);
    void run();
    void publish(Event event);
    LibraryOptions options_;
    bool online_ = false, joinable_ = false;
    pthread_t thread_{};
    std::atomic<bool> cancel_{false};
    mutable std::mutex lock_;
    Snapshot now_;
    std::vector<Event> events_;
};

} // namespace sfm::store
