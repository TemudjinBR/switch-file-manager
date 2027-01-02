// Switch File Manager — ecossistema de loja/conteúdo: catálogo de jogos.
// Lógica pura (sem sockets, testável no host): parser do JSON do catálogo
// (schema compatível com i3sey/catalog-data — PT_BR_catalog.json,
// EN_catalog.json etc., o mesmo conteúdo do TorrentShopNX), filtros de
// busca + ordenação, coleções client-side, favoritos com tags, registro de
// instalados com estado de atualização e URLs de espelhos dos trackers de
// conteúdo. A camada de rede (store/catalog_net.cpp) injeta o fetcher —
// testes de host rodam sem rede.
#pragma once

#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <vector>

namespace sfm::store {

// Uma entrada do release (campo "titles"): jogo base, update ou DLC.
// Formato do catálogo: "ID:update:versão;ID:update:versão" — o update é o
// número Nintendo (N << 16) em decimal; vazio quando o arquivo não traz [vN].
struct StoreTitle {
    std::string titleId;        // TitleID Nintendo em hex (ex.: 010066200E1E6000)
    uint32_t updateVersion = 0; // número Nintendo; 0 = desconhecido
    std::string version;        // "1.0.3"; "" = desconhecido
};

struct StoreGame {
    std::string title, titleId, size, magnet, url, topicId;
    std::string year, genre, developer, publisher;
    std::string imageFormat, interfaceLang, voiceLang;
    std::string languages, performance, multiplayer, cover, description;
    std::vector<std::string> screenshots;
    std::vector<StoreTitle> titles; // base + updates + DLCs do release
    int rating = 0;                 // nota do catálogo (0 = sem nota)
    std::string id;                 // ID estável: titleId ou slug do título
    uint64_t sizeBytes = 0;         // parseado de "3.29 GB"/"650 MB" (0 = ?)
    int yearValue = 0;              // primeiro inteiro de "2026, dezembro"
};

// manifest.json do catálogo: {"version": "...", "files": {nome: sha256}}.
// Mecanismo delta: só baixa de novo o arquivo cujo hash mudou.
struct CatalogManifest {
    std::string version;
    std::map<std::string, std::string> files; // nome → sha256
};

// Parse do catálogo (array de jogos) e do manifest. Erros em pt para a UI.
bool parseCatalogJson(const std::string& text, std::vector<StoreGame>& games, std::string& err);
bool parseCatalogManifest(const std::string& text, CatalogManifest& man, std::string& err);

// "3.29 GB" → bytes decimais (1 GB = 1e9); 0 = não parseável.
uint64_t parseSizeBytes(const std::string& size);
// Maior updateVersion do release (0 = desconhecido) e versão mais recente.
uint32_t bestUpdateVersion(const StoreGame& game);
std::string latestVersion(const StoreGame& game);
// ID estável: titleId quando existe; senão "t-" + slug do título.
std::string stableId(const std::string& titleId, const std::string& title);

// ---- categoria do registro (o catálogo mistura jogo, mod, port e homebrew;
// o jogo é só Nintendo Switch). Regra final, conferida nos dados reais
// (7.385 jogos do PT_BR_catalog.json): Port tem prioridade porque TODO título
// com a tag "(port ...)"/"porty" também traz o gênero Homebrew — com
// Homebrew primeiro a categoria Ports ficaria vazia. Ordem:
//   1) Port     — tag "(port ...)" ou "porty" no título
//   2) Homebrew — image_format/tag [NRO], gênero "Homebrew" ou tag "(homebrew)"
//   3) Mod      — palavra "Mod" no título (inclui "(Mod.)" das traduções)
//   4) Jogo     — o restante
enum class StoreCategory { All = 0, Game = 1, Mod = 2, Port = 3, Homebrew = 4 };
// Versão das regras de classifyGame. O índice guardado no cartão traz esta
// versão; índice de outra versão é refeito uma vez (regras novas valem para
// o catálogo que já está no cartão, sem depender de o catálogo ter mudado).
// 1 = regras iniciais (50731c6); 2 = "porty" com fronteira de palavra.
inline constexpr int kClassifyVersion = 2;
StoreCategory classifyGame(const std::string& title, const std::string& genre,
                           const std::string& imageFormat);
// Nome em pt da categoria ("Todos", "Jogos", "Mods", "Ports", "Homebrew").
const char* storeCategoryName(StoreCategory category);
// Categorias que aparecem no painel: as pedidas na ordem dada, sem as que
// ficaram sem nenhum item (counts indexado por int(StoreCategory):
// counts[0]=todos, [1]=jogos, [2]=mods, [3]=ports, [4]=homebrew; 0 não aparece).
std::vector<StoreCategory> panelCategories(const std::vector<StoreCategory>& wanted,
                                           const std::vector<int>& counts);

// Chave (nome de arquivo) da capa em cache: topic_id do catálogo quando
// existe — cada jogo tem capa única em covers/switch/<topic_id>.jpg — senão o
// basename da URL, senão "cover". Sanitizada p/ sistema de arquivos.
std::string coverCacheKey(const std::string& topicId, const std::string& coverUrl);

// ---- busca: filtros + ordenação (pura, testada no host)
enum class SortKey { Name, Size, Year, Genre, Rating };

struct StoreQuery {
    StoreCategory category = StoreCategory::All; // Todos/Jogos/Mods/Ports/Homebrew
    std::string search;   // subcadena no título (caixa e acentos ignorados)
    std::string genre;    // "" = todos os gêneros
    std::string language; // "" = todos; casa interfaceLang/languages
    std::string format;   // "" = todos; "NSP"/"NSZ"/"XCI"/"XCZ"/"NRO"
    int yearMin = 0;      // 0 = qualquer ano
    uint64_t sizeMax = 0; // 0 = qualquer tamanho
    SortKey sort = SortKey::Name;
    bool ascending = true;
};

// Devolve ponteiros para `games` (filtrados+ordenados); `games` precisa
// sobreviver à lista devolvida (ordenação estável: empates = ordem do catálogo).
// Filtro de gênero: casa o gênero inteiro OU um token dele ("Action, Adventure"
// casa com "Action"). Jogo sem gênero só aparece com q.genre vazio ("Exibir tudo").
std::vector<const StoreGame*> applyQuery(const std::vector<StoreGame>& games, const StoreQuery& q);
// Gêneros distintos (não vazios), ordenados por nome (case-insensitive).
std::vector<std::string> genreList(const std::vector<StoreGame>& games);
// Gêneros quebrados por vírgula ("Action, Arcade" → "Action", "Arcade"):
// tokens distintos, sem vazios, sem repetição (caixa ignorada), ordenados por
// nome. Vem dos dados do catálogo — não inventa gênero. Duas formas de entrada
// (registros e ponteiros devolvidos por applyQuery).
std::vector<std::string> genreTokens(const std::vector<StoreGame>& games);
std::vector<std::string> genreTokens(const std::vector<const StoreGame*>& games);

// Coleções client-side (mesma ideia das listas curadas do TorrentShopNX).
std::vector<const StoreGame*> collectionNewest(const std::vector<StoreGame>& games, size_t limit);
std::vector<const StoreGame*> collectionTopRated(const std::vector<StoreGame>& games, size_t limit);

// ---- índice leve (performance): 7.000+ jogos parseados uma vez só.
// Lista/filtro/ordenação operam sobre o índice; o detalhe lê o registro
// completo sob demanda (offset no arquivo do catálogo). Índice é invalidado
// pelo sha256 do arquivo que o gerou (hash do manifest).
struct StoreIndexEntry {
    std::string title, genre, year, size, topicId, cover, format, interfaceLang;
    std::string id; // ID estável (mesmo stableId dos jogos completos)
    int category = 0; // StoreCategory (classificação na construção do índice)
    uint64_t sizeBytes = 0;
    int yearValue = 0;
    uint64_t offset = 0; // posição do objeto do jogo no arquivo do catálogo
};

struct StoreIndex {
    std::string catalogFile; // arquivo que gerou o índice (PT_BR_catalog.json…)
    std::string catalogHash;  // sha256 desse arquivo
    std::string version;      // versão do manifest que trouxe o arquivo
    uint64_t catalogBytes = 0; // tamanho do arquivo no cartão: os offsets só valem para ele
    int classV = 0;            // versão das regras de classifyGame (kClassifyVersion)
    std::vector<StoreIndexEntry> entries;
};

// Lê o catálogo inteiro numa passada e monta o índice, um jogo por vez (sem
// guardar os registros completos na memória). progress(lidos, total) devolve
// false para cancelar. catalogHash/version ficam por conta de quem chama.
bool buildIndex(const std::string& text, const std::string& catalogFile, StoreIndex& out, std::string& err,
                const std::function<bool(size_t done, size_t total)>& progress = {});

// Leitura em bloco e gravação segura (arquivo temporário conferido + troca).
bool readFile(const std::string& path, std::string& text, std::string& err);
bool writeFileAtomic(const std::string& path, const std::string& text, std::string& err);

bool indexSave(const std::string& path, const StoreIndex& idx, std::string& err);
bool indexLoad(const std::string& path, StoreIndex& idx, std::string& err);

// Lê UM registro completo no offset (seek + contagem de chaves + parse).
bool readGameRecord(const std::string& path, uint64_t offset, StoreGame& game, std::string& err);

// Normaliza o formato do release: "NSP"/"NSZ"/"XCI"/"XCZ"/"NRO" (ou "" quando
// não dá para saber). Olha image_format primeiro, depois tags do título.
std::string extractFormat(const std::string& imageFormat, const std::string& title);

// Dobra maiúsculas/minúsculas e acentos UTF-8 para busca: "Ação" ≡ "acao".
std::string foldAccents(std::string s);

// ---- favoritos (arquivo local JSON): id + título + tags do usuário
struct Favorite {
    std::string id, title;
    std::vector<std::string> tags;
};
bool favoriteToggle(std::vector<Favorite>& favs, const std::string& id, const std::string& title);
bool favoriteAddTag(std::vector<Favorite>& favs, const std::string& id, const std::string& tag);
bool favoriteRemoveTag(std::vector<Favorite>& favs, const std::string& id, const std::string& tag);
bool favoritesLoad(const std::string& path, std::vector<Favorite>& favs, std::string& err);
bool favoritesSave(const std::string& path, const std::vector<Favorite>& favs, std::string& err);

// ---- registro de instalados + estado de atualização (como o game manager
// do TorrentShopNX: ATUALIZADO / ATUALIZAR / SEM VERSÃO + "ignorar updates")
enum class UpdateStatus { Unknown, UpToDate, UpdateAvailable, NoVersion };
struct InstalledGame {
    std::string id, title;
    uint32_t updateVersion = 0; // 0 = desconhecido
    std::string version;        // "" = desconhecido
};
struct InstalledRegistry {
    std::vector<InstalledGame> games;
    std::vector<std::string> ignored; // titleIds com update "congelado"
};
bool registryRecord(InstalledRegistry& reg, const InstalledGame& game);
bool registryIgnoreToggle(InstalledRegistry& reg, const std::string& id);
UpdateStatus updateStatus(const InstalledRegistry& reg, const std::string& id, const StoreGame& game);
bool registryLoad(const std::string& path, InstalledRegistry& reg, std::string& err);
bool registrySave(const std::string& path, const InstalledRegistry& reg, std::string& err);

// ---- fontes do catálogo (espelhos): mesmas do TorrentShopNX (i3sey/
// catalog-data no GitLab e GitVerse). Idioma do SFM (pt/en/es) → arquivo do
// catálogo (PT_BR/EN/ES); fallback EN.
std::string catalogFileForLanguage(const std::string& lang);
std::vector<std::string> mirrorUrls(const std::string& file);
std::string mirrorBaseUrl(int index); // 0 = GitLab, 1 = GitVerse

} // namespace sfm::store