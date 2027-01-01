// Switch File Manager — testes de host do ecossistema de loja/conteúdo
// (ver src/store/catalog.cpp). Fixture no schema real do i3sey/catalog-data.
#include "store/catalog.h"

#include <cassert>
#include <cstdio>
#include <string>

using namespace sfm::store;

// Catálogo de fixture: 4 jogos cobrindo os campos do schema real + casos
//limite (entrada mínima, elemento não-objeto no array, escape \uXXXX).
static const char* kFixture = R"JSON([
  {
    "title": "Elements Destiny [NSZ][ENG]",
    "size": "3.29 GB",
    "magnet": "magnet:?xt=urn:btih:375E67F5F7C86C51F44ADD1DCF053F60F09DA742&tr=http%3A%2F%2Fbt4.t-ru.org%2Fann%3Fmagnet",
    "topic_id": "6953089",
    "url": "https://rutracker.org/forum/viewtopic.php?t=6953089",
    "year": "2026, dezembro",
    "genre": "Role-Playing",
    "developer": "ShrooMoon UG",
    "publisher": "Deck13 Interactive",
    "image_format": ".NSZ (compactado ~79%, tamanho instalado 15.48 GB)",
    "interface_lang": "Inglês [ENG]",
    "voice_lang": "Alemão",
    "performance": "Sim (no 23.6.0, Atmosphere 1.12.3)",
    "multiplayer": "Não",
    "cover": "https://gitlab.com/i3sey/catalog-data/-/raw/main/covers/switch/6953089.jpg",
    "screenshots": ["https://img.example/a.jpg", "https://img.example/b.jpg"],
    "description": "Anos se passaram. A ameaça do passado parece tão distante e irreal hoje em dia. Café: \"sereno\" \\ caminho \\ caminho \u00e9til.",
    "rating": 85,
    "title_id": "010066200E1E6000",
    "titles": "010066200E1E6000:524288:1.0.0;010066200E1E6001:655360:1.1.0"
  },
  {
    "title": "Arcade Racer Turbo",
    "size": "650 MB",
    "magnet": "magnet:?xt=urn:btih:AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA",
    "year": "2024",
    "genre": "Racing",
    "interface_lang": "Espanhol [SPA]",
    "multiplayer": "Sim (local + online)",
    "rating": 72
  },
  {
    "title": "Metroidvania Depths",
    "size": "1.5 GB",
    "year": "2025",
    "genre": "Platformers",
    "languages": "Inglês, Francês",
    "rating": 91,
    "title_id": "0100ABCDEF123456",
    "titles": "0100ABCDEF123456:393216:2.0.0"
  },
  "ruído não-objeto tolerado",
  {
    "title": "Cozy Farm Days",
    "size": "12.3 MB",
    "year": "2023",
    "genre": "Simulation",
    "titles": "0100FARM0000A0::2.1.0"
  }
])JSON";

static void testParseCatalog() {
    std::vector<StoreGame> games;
    std::string err;
    assert(parseCatalogJson(kFixture, games, err));
    assert(err.empty());
    assert(games.size() == 4); // "ruído não-objeto" é tolerado (skip)

    const StoreGame& g1 = games[0];
    assert(g1.title == "Elements Destiny [NSZ][ENG]");
    assert(g1.magnet.find("btih:375E67F5") != std::string::npos);
    assert(g1.topicId == "6953089");
    assert(g1.genre == "Role-Playing");
    assert(g1.year == "2026, dezembro" && g1.yearValue == 2026);
    assert(g1.sizeBytes == 3290000000ull); // "3.29 GB" decimais
    assert(g1.rating == 85);
    assert(g1.id == "010066200E1E6000"); // title_id vira ID estável
    assert(g1.screenshots.size() == 2);
    // \u00e9 → UTF-8 "é" (c3 a9) e escapes \" \\ preservados
    assert(g1.description.find("\xc3\xa9") != std::string::npos);
    assert(g1.description.find("\"sereno\"") != std::string::npos);
    assert(g1.description.find("caminho \\ caminho") != std::string::npos);
    assert(g1.titles.size() == 2);
    assert(g1.titles[0].titleId == "010066200E1E6000");
    assert(g1.titles[0].updateVersion == 524288 && g1.titles[0].version == "1.0.0");
    assert(g1.titles[1].updateVersion == 655360 && g1.titles[1].version == "1.1.0");
    assert(bestUpdateVersion(g1) == 655360);
    assert(latestVersion(g1) == "1.1.0");

    const StoreGame& g2 = games[1];
    assert(g2.id == "t-arcade-racer-turbo"); // sem title_id → slug
    assert(g2.sizeBytes == 650000000ull);
    assert(g2.titles.empty());
    assert(bestUpdateVersion(g2) == 0 && latestVersion(g2).empty());

    const StoreGame& g3 = games[2];
    assert(g3.languages == "Inglês, Francês");
    assert(g3.sizeBytes == 1500000000ull);

    const StoreGame& g4 = games[3];
    assert(g4.title == "Cozy Farm Days");
    assert(g4.sizeBytes == 12300000ull); // "12.3 MB"
    assert(g4.titles.size() == 1);
    assert(g4.titles[0].updateVersion == 0 && g4.titles[0].version == "2.1.0");

    // Erros: JSON inválido e raiz não-array
    std::vector<StoreGame> out;
    assert(!parseCatalogJson("[", out, err));
    assert(!err.empty());
    assert(!parseCatalogJson("{}", out, err));
    assert(err == "catálogo: esperada uma lista de jogos");
    puts("parse catálogo ok");
}

static void testParseSize() {
    assert(parseSizeBytes("3.29 GB") == 3290000000ull);
    assert(parseSizeBytes("650 MB") == 650000000ull);
    assert(parseSizeBytes("1.5 TB") == 1500000000000ull);
    assert(parseSizeBytes("512 KB") == 512000ull);
    assert(parseSizeBytes("1024") == 1024ull);      // sem unidade = bytes
    assert(parseSizeBytes("2.5 gb") == 2500000000ull); // minúsculas
    assert(parseSizeBytes("  700 mb  ") == 700000000ull); // trim
    assert(parseSizeBytes("") == 0);
    assert(parseSizeBytes("abc") == 0);
    puts("parse tamanho ok");
}

static void testParseManifest() {
    const char* man = R"({"version":"20261221T083836-343151",
      "files":{"PT_BR_catalog.json":"abc123","EN_catalog.json":"def456",
               "switch_games.json":"0123456789abcdef"}})";
    CatalogManifest m;
    std::string err;
    assert(parseCatalogManifest(man, m, err));
    assert(m.version == "20261221T083836-343151");
    assert(m.files.size() == 3);
    assert(m.files["PT_BR_catalog.json"] == "abc123");
    assert(m.files["switch_games.json"] == "0123456789abcdef");
    // Manifest não-objeto → erro
    assert(!parseCatalogManifest("[]", m, err));
    assert(err == "catálogo: manifest esperado objeto");
    puts("parse manifest ok");
}

static std::vector<const StoreGame*> idsToPtrs(const std::vector<StoreGame>& games,
                                               const std::vector<std::string>& ids) {
    std::vector<const StoreGame*> out;
    for (const std::string& id : ids)
        for (const StoreGame& g : games)
            if (g.id == id) { out.push_back(&g); break; }
    return out;
}

static bool samePtrs(const std::vector<const StoreGame*>& a, const std::vector<const StoreGame*>& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i)
        if (a[i] != b[i]) return false;
    return true;
}

static void testApplyQuery() {
    std::vector<StoreGame> games;
    std::string err;
    assert(parseCatalogJson(kFixture, games, err));
    const std::string g1 = "010066200E1E6000", g2 = "t-arcade-racer-turbo",
                      g3 = "0100ABCDEF123456", g4 = "t-cozy-farm-days";

    // Busca por título (case-insensitive)
    StoreQuery q;
    q.search = "destiny";
    assert(samePtrs(applyQuery(games, q), idsToPtrs(games, {g1})));
    // Filtro de gênero (entrada minúscula casa "Racing")
    q = StoreQuery{};
    q.genre = "racing";
    assert(samePtrs(applyQuery(games, q), idsToPtrs(games, {g2})));
    // Filtro de idioma (interface_lang "Espanhol [SPA]")
    q = StoreQuery{};
    q.language = "espanhol";
    assert(samePtrs(applyQuery(games, q), idsToPtrs(games, {g2})));
    // languages também casa ("Inglês, Francês" contém "ing")
    q = StoreQuery{};
    q.language = "ing";
    assert(samePtrs(applyQuery(games, q), idsToPtrs(games, {g1, g3})));
    // Nota mínima
    q = StoreQuery{};
    q.minRating = 80;
    assert(samePtrs(applyQuery(games, q), idsToPtrs(games, {g1, g3})));
    // Ordenação por nome asc (padrão): Arcade, Cozy, Elements, Metroidvania
    q = StoreQuery{};
    assert(samePtrs(applyQuery(games, q), idsToPtrs(games, {g2, g4, g1, g3})));
    // Por tamanho asc: Cozy (12.3 MB), Arcade (650 MB), Metroidvania (1.5 GB), Elements (3.29 GB)
    q = StoreQuery{};
    q.sort = SortKey::Size;
    assert(samePtrs(applyQuery(games, q), idsToPtrs(games, {g4, g2, g3, g1})));
    // Por ano desc: Elements (2026), Metroidvania (2025), Arcade (2024), Cozy (2023)
    q = StoreQuery{};
    q.sort = SortKey::Year;
    q.ascending = false;
    assert(samePtrs(applyQuery(games, q), idsToPtrs(games, {g1, g3, g2, g4})));
    // Por nota asc: Cozy (0), Arcade (72), Elements (85), Metroidvania (91)
    q = StoreQuery{};
    q.sort = SortKey::Rating;
    assert(samePtrs(applyQuery(games, q), idsToPtrs(games, {g4, g2, g1, g3})));
    // Por gênero: Platformers, Racing, Role-Playing, Simulation
    q = StoreQuery{};
    q.sort = SortKey::Genre;
    assert(samePtrs(applyQuery(games, q), idsToPtrs(games, {g3, g2, g1, g4})));
    // Combinação: busca + filtro de gênero
    q = StoreQuery{};
    q.search = "a";
    q.genre = "Simulation";
    assert(samePtrs(applyQuery(games, q), idsToPtrs(games, {g4})));
    puts("consulta ok");
}

static void testCollections() {
    std::vector<StoreGame> games;
    std::string err;
    assert(parseCatalogJson(kFixture, games, err));
    // Gêneros distintos ordenados (case-insensitive)
    const std::vector<std::string> genres = genreList(games);
    assert(genres.size() == 4);
    assert(genres[0] == "Platformers" && genres[1] == "Racing");
    assert(genres[2] == "Role-Playing" && genres[3] == "Simulation");
    // Novidades: ano desc, limit
    auto newest = collectionNewest(games, 3);
    assert(newest.size() == 3);
    assert(newest[0]->yearValue == 2026 && newest[1]->yearValue == 2025 && newest[2]->yearValue == 2024);
    // Top rated: nota desc, limit
    auto top = collectionTopRated(games, 2);
    assert(top.size() == 2);
    assert(top[0]->rating == 91 && top[1]->rating == 85);
    puts("coleções ok");
}

static void testFavorites() {
    const std::string path = "/tmp/sfm-store-test-favorites.json";
    ::remove(path.c_str());
    std::vector<Favorite> favs;
    std::string err;
    // Toggle: adiciona e remove
    assert(favoriteToggle(favs, "010066200E1E6000", "Elements Destiny"));
    assert(favs.size() == 1);
    assert(favoriteToggle(favs, "010066200E1E6000", "Elements Destiny"));
    assert(favs.empty());
    // ID vazio → false
    assert(!favoriteToggle(favs, "", "x"));
    // Tags: add (dedupe por trim) e remove
    assert(favoriteToggle(favs, "t-cozy-farm-days", "Cozy Farm Days"));
    assert(favoriteAddTag(favs, "t-cozy-farm-days", "  relaxante "));
    assert(favoriteAddTag(favs, "t-cozy-farm-days", "relaxante")); // duplicata ignorada
    assert(favs[0].tags.size() == 1 && favs[0].tags[0] == "relaxante");
    assert(favoriteRemoveTag(favs, "t-cozy-farm-days", "relaxante"));
    assert(favs[0].tags.empty());
    // Favorito inexistente → false
    assert(!favoriteAddTag(favs, "nao-existe", "tag"));
    // Roundtrip save/load com tags e acentos
    assert(favoriteAddTag(favs, "t-cozy-farm-days", "aconchegante"));
    assert(favoriteToggle(favs, "0100ABCDEF123456", "Metroidvania Depths — [NSP]"));
    assert(favoritesSave(path, favs, err));
    std::vector<Favorite> loaded;
    assert(favoritesLoad(path, loaded, err));
    assert(loaded.size() == 2);
    assert(loaded[0].id == "t-cozy-farm-days" && loaded[0].tags[0] == "aconchegante");
    assert(loaded[1].title == "Metroidvania Depths — [NSP]"); // UTF-8 preservado
    // Arquivo inexistente → false + erro
    ::remove(path.c_str());
    assert(!favoritesLoad(path, loaded, err));
    assert(!err.empty());
    puts("favoritos ok");
}

static void testRegistry() {
    const std::string path = "/tmp/sfm-store-test-registry.json";
    ::remove(path.c_str());
    std::vector<StoreGame> games;
    std::string err;
    assert(parseCatalogJson(kFixture, games, err));
    const StoreGame& g1 = games[0]; // update melhor do release: 655360
    const StoreGame& g2 = games[1]; // sem titles → comparação impossível
    const StoreGame& g4 = games[3]; // titles sem update numérico, versão "2.1.0"

    InstalledRegistry reg;
    // Não instalado → Unknown
    assert(updateStatus(reg, g1.id, g1) == UpdateStatus::Unknown);
    // Instalado igual ao melhor update → UpToDate
    assert(registryRecord(reg, {g1.id, g1.title, 655360, "1.1.0"}));
    assert(updateStatus(reg, g1.id, g1) == UpdateStatus::UpToDate);
    // Instalado desatualizado → UpdateAvailable
    assert(registryRecord(reg, {g1.id, g1.title, 524288, "1.0.0"}));
    assert(updateStatus(reg, g1.id, g1) == UpdateStatus::UpdateAvailable);
    // "Ignorar update" congela como UpToDate
    assert(registryIgnoreToggle(reg, g1.id));
    assert(updateStatus(reg, g1.id, g1) == UpdateStatus::UpToDate);
    assert(registryIgnoreToggle(reg, g1.id)); // toggle de volta
    assert(updateStatus(reg, g1.id, g1) == UpdateStatus::UpdateAvailable);
    // Sem update numérico no catálogo → cai p/ comparação de versão
    assert(registryRecord(reg, {g4.id, g4.title, 0, "2.0.0"}));
    assert(updateStatus(reg, g4.id, g4) == UpdateStatus::UpdateAvailable);
    assert(registryRecord(reg, {g4.id, g4.title, 0, "2.1.0"}));
    assert(updateStatus(reg, g4.id, g4) == UpdateStatus::UpToDate);
    // Nada comparável (catálogo sem titles e instalados sem versão) → NoVersion
    assert(registryRecord(reg, {g2.id, g2.title, 0, ""}));
    assert(updateStatus(reg, g2.id, g2) == UpdateStatus::NoVersion);
    // ID vazio → false
    assert(!registryRecord(reg, {"", "x", 0, ""}));
    assert(!registryIgnoreToggle(reg, ""));
    // Roundtrip save/load
    assert(registrySave(path, reg, err));
    InstalledRegistry loaded;
    assert(registryLoad(path, loaded, err));
    assert(loaded.games.size() == 3);
    assert(loaded.games[0].id == g1.id && loaded.games[0].updateVersion == 524288);
    assert(loaded.games[2].id == g2.id && loaded.games[2].version.empty());
    assert(loaded.ignored.empty());
    // Com ignorados persistidos
    assert(registryIgnoreToggle(reg, g4.id));
    assert(registrySave(path, reg, err));
    assert(registryLoad(path, loaded, err));
    assert(loaded.ignored.size() == 1 && loaded.ignored[0] == g4.id);
    // Arquivo inexistente → false (registro vazio)
    ::remove(path.c_str());
    assert(!registryLoad(path, loaded, err));
    assert(loaded.games.empty());
    puts("registro ok");
}

static void testMirrors() {
    assert(catalogFileForLanguage("pt") == "PT_BR_catalog.json");
    assert(catalogFileForLanguage("pt-BR") == "PT_BR_catalog.json");
    assert(catalogFileForLanguage("en") == "EN_catalog.json");
    assert(catalogFileForLanguage("es") == "ES_catalog.json");
    assert(catalogFileForLanguage("fr") == "FR_catalog.json");
    assert(catalogFileForLanguage("de") == "DE_catalog.json");
    assert(catalogFileForLanguage("it") == "IT_catalog.json");
    assert(catalogFileForLanguage("xx") == "EN_catalog.json"); // fallback
    const std::vector<std::string> urls = mirrorUrls("PT_BR_catalog.json");
    assert(urls.size() == 2);
    assert(urls[0] == "https://gitlab.com/i3sey/catalog-data/-/raw/main/PT_BR_catalog.json");
    assert(urls[1] == "https://gitverse.ru/api/repos/i3sey/catalog-data/raw/branch/main/PT_BR_catalog.json");
    assert(mirrorBaseUrl(0) == "https://gitlab.com/i3sey/catalog-data/-/raw/main/");
    assert(mirrorBaseUrl(1) == "https://gitverse.ru/api/repos/i3sey/catalog-data/raw/branch/main/");
    // stableId direto
    assert(stableId("0100ABC", "qualquer") == "0100ABC");
    assert(stableId("", "Hello, World! 42") == "t-hello-world-42");
    assert(stableId("", "???") == "t-jogo"); // slug vazio → fallback
    puts("espelhos ok");
}

int main() {
    testParseCatalog();
    testParseSize();
    testParseManifest();
    testApplyQuery();
    testCollections();
    testFavorites();
    testRegistry();
    testMirrors();
    puts("store host tests OK");
    return 0;
}