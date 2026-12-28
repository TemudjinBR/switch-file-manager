// Switch File Manager — "Liberar espaço": o que mais ocupa o cartão e os restos
// que podem ser apagados (downloads parciais do app, restos de instalação e
// arquivos de sistema do macOS). Só lê; apagar é outra função, chamada depois
// da confirmação na tela. Testável no host.
#pragma once
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace sfm::cleanup {

enum class Leftover { None, PartialDownload, InstallPlaceholder, MacJunk };

struct Item {
    std::string path;
    std::uint64_t bytes = 0;
    bool dir = false;
    Leftover kind = Leftover::None;
};

struct Report {
    std::vector<Item> largestFiles;
    std::vector<Item> largestFolders;   // pastas até 2 níveis abaixo da raiz
    std::vector<Item> leftovers;
    std::uint64_t files = 0, bytes = 0;
    bool cancelled = false;
};

// `path` completo; `name` é o último componente.
Leftover classify(const std::string& path, const std::string& name, bool dir);
const char* describe(Leftover kind);
// `keepGoing` recebe quantos arquivos já foram lidos; falso cancela.
Report scan(const std::string& root, std::size_t topN, const std::function<bool(std::uint64_t)>& keepGoing);
// Apaga um resto (arquivo ou pasta inteira). Recusa o que não é resto.
bool removeLeftover(const Item& item, std::string& error);

} // namespace sfm::cleanup
