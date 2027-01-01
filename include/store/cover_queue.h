// Switch File Manager — ordem e ritmo dos downloads de capas. Lógica pura: o
// relógio entra por parâmetro e quem faz a rede é a tela da loja.
#pragma once

#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace sfm::store {

struct ImageWant {
    std::string key; // identifica a imagem (coverCacheKey, ou o caminho da captura)
    std::string url;
};
struct ImageFetch {
    std::string key, url, host;
};
enum class FetchOutcome { Ok, Limited, Missing, Failed, Cancelled }; // Limited = HTTP 429

// Endereços equivalentes de uma capa: o do catálogo e o mesmo arquivo no outro espelho.
std::vector<std::string> imageSources(const std::string& url);

class CoverQueue {
  public:
    // parallel = pedidos simultâneos; gapMs = intervalo mínimo por espelho.
    explicit CoverQueue(size_t parallel = 2, uint64_t gapMs = 250) : parallel_(parallel), gap_(gapMs) {}
    // O que está na tela agora, em ordem. Quem saiu da tela deixa de ser pedido.
    void want(std::vector<ImageWant> visible);
    // Próximo pedido permitido neste instante; false = nada a pedir agora.
    bool next(uint64_t now, ImageFetch& job);
    void finish(const ImageFetch& job, FetchOutcome outcome, int retryAfterSeconds, uint64_t now);
    // Nenhum espelho tem a imagem (404), ou o arquivo recebido não é uma imagem.
    bool unavailable(const std::string& key) const { return unavailable_.count(key) != 0; }
    void markUnavailable(const std::string& key) { unavailable_.insert(key); }
    void retryUnavailable() { unavailable_.clear(); missing_.clear(); }
    // Quanto falta para o espelho voltar a receber pedidos (ms).
    uint64_t waitFor(const std::string& host, uint64_t now) const;

  private:
    struct Host {
        uint64_t notBefore = 0;
        unsigned limited = 0, failures = 0, streak = 0;
    };
    const size_t parallel_;
    const uint64_t gap_;
    std::vector<ImageWant> wanted_;
    std::set<std::string> flying_, unavailable_;
    std::map<std::string, std::set<std::string>> missing_; // chave → espelhos sem ela
    std::map<std::string, Host> hosts_;
};

} // namespace sfm::store
