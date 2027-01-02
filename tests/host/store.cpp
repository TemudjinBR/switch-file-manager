// Switch File Manager — testes de host do ecossistema de loja/conteúdo
// (ver src/store/catalog.cpp + catalog_net.cpp). Fixture no schema real do
// i3sey/catalog-data; testes de rede usam servidor HTTP local (sem internet).
#include "store/catalog.h"
#include "store/catalog_net.h"
#include "store/images.h"
#include "store/library.h"
#include "store/cover_queue.h"
#include "switch.h"
#include "network/socket_runtime.h"

#include <arpa/inet.h>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <set>
#include <netinet/in.h>
#include <string>
#include <sys/socket.h>
#include <thread>
#include <atomic>
#include <unistd.h>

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
    // Ano mínimo (2025 pega 2026 e 2025)
    q = StoreQuery{};
    q.yearMin = 2025;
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

static void testImages() {
    // Fixture: PNG 64×48 com 4 faixas horizontais (vermelho/verde/azul/
    // amarelo, 12 linhas cada) → box 32×32: contain fit → 32×24 centralizado
    // (letterbox de 4 linhas em cima e embaixo com a cor de fundo).
    std::vector<uint8_t> rgba;
    std::string err;
    using Shelf = sfm::store::images::Shelf;
    static_assert(Shelf::fit == sfm::store::images::Fit::Contain);
    static_assert(Shelf::columns * Shelf::rows == 9); // 9 capas por página
    static_assert(Shelf::artWidth < Shelf::artHeight && Shelf::detailWidth < Shelf::detailHeight);
    static_assert(2 * Shelf::left + Shelf::columns * Shelf::width + (Shelf::columns - 1) * Shelf::gap <= 1280);
    static_assert(Shelf::top + Shelf::rows * Shelf::height + (Shelf::rows - 1) * Shelf::gap <= 644); // acima do rodapé
    static_assert(Shelf::artHeight <= Shelf::height && Shelf::artWidth * 600 >= 368 * (Shelf::artHeight - 8)); // capa real 368×600 inteira
    assert(sfm::store::images::decodeFileToRgba("tests/fixtures/store_cover.png",
        Shelf::artWidth, Shelf::artHeight, 0x123456, Shelf::fit, rgba, err));
    assert(rgba[0] == 0x12 && rgba[1] == 0x34 && rgba[2] == 0x56);
    assert(sfm::store::images::decodeFileToRgba("tests/fixtures/store_cover.png", 32, 32,
                                                0x123456, sfm::store::images::Fit::Contain,
                                                rgba, err));
    assert(rgba.size() == 32 * 32 * 4);
    auto pix = [&](int x, int y) -> uint32_t {
        const uint8_t* p = &rgba[size_t(y * 32 + x) * 4];
        return (uint32_t(p[0]) << 16) | (uint32_t(p[1]) << 8) | p[2];
    };
    assert(pix(0, 0) == 0x123456);   // letterbox = fundo
    assert(pix(31, 31) == 0x123456); // canto inferior = fundo
    assert(pix(16, 4) == 0xFF0000);  // primeira linha da imagem = faixa vermelha
    assert(pix(16, 16) == 0x0000FF); // meio = faixa azul
    assert(pix(16, 27) == 0xFFFF00); // última linha da imagem = faixa amarela
    // Arquivo inexistente → false + err
    // Cantos redondos: canto transparente, centro opaco, sobras transparentes em qualquer tema.
    assert(sfm::store::images::decodeFileToRgba("tests/fixtures/store_cover.png", Shelf::previewWidth, Shelf::previewHeight, 0,
        Shelf::fit, rgba, err, 10));
    {
        const auto alpha = [&](int x, int y) { return int(rgba[(size_t(y) * Shelf::previewWidth + size_t(x)) * 4 + 3]); };
        assert(alpha(0, 0) == 0 && alpha(Shelf::previewWidth - 1, Shelf::previewHeight - 1) == 0);
        assert(alpha(Shelf::previewWidth / 2, Shelf::previewHeight / 2) == 255);
    }
    assert(!sfm::store::images::decodeFileToRgba("/tmp/nao-existe-xyz.png", 8, 8, 0,
                                                 sfm::store::images::Fit::Contain, rgba, err));
    assert(!err.empty());
    // Box inválida → false
    assert(!sfm::store::images::decodeFileToRgba("tests/fixtures/store_cover.png", 0, 8, 0,
                                                 sfm::store::images::Fit::Contain, rgba, err));
    // Crop: 64×48 → 32×32 preenche a box sem letterbox (scale = max).
    std::vector<uint8_t> rgba2;
    assert(sfm::store::images::decodeFileToRgba("tests/fixtures/store_cover.png", 32, 32,
                                                0x123456, sfm::store::images::Fit::Crop,
                                                rgba2, err));
    assert(rgba2.size() == 32 * 32 * 4);
    auto pix2 = [&](int x, int y) -> uint32_t {
        const uint8_t* q = &rgba2[size_t(y * 32 + x) * 4];
        return (uint32_t(q[0]) << 16) | (uint32_t(q[1]) << 8) | q[2];
    };
    assert(pix2(0, 0) == 0xFF0000);   // canto = imagem (faixa vermelha), não fundo
    assert(pix2(16, 16) == 0x0000FF); // meio = faixa azul
    assert(pix2(16, 31) == 0xFFFF00); // fundo = faixa amarela
    puts("imagens ok");
}

static void testCategories() {
    // Amostras REAIS do PT_BR_catalog.json (título/gênero/image_format exatos).
    // Regra final: Port ("(port ...)"/"porty") → Homebrew (NRO/Homebrew) →
    // Mod ("Mod" no título) → Jogo.
    assert(classifyGame("Elements Destiny [NSZ][ENG]", "Role-Playing",
                        ".NSZ (compactado ~79%, tamanho instalado 15.48 GB)") == StoreCategory::Game);
    assert(classifyGame("Village in the Shade [NSZ][RUS (Mod.)/ENG]", "Simulator, Farm",
                        ".NSZ (compactado ~36%, tamanho instalado 4.07 GB)") == StoreCategory::Mod);
    assert(classifyGame("Grand Theft Auto V (port GTA 5 s X360) [NSZ][RUS/Multi12]",
                        "Action, Adventure, Homebrew", "NSZ, 15.42 GB") == StoreCategory::Port);
    assert(classifyGame("Harry Potter and the Philosopher's Stone [NRO][RUS]",
                        "Action, Adventure, Homebrew", "NRO") == StoreCategory::Homebrew);
    // Todo "(port ...)" real também é gênero Homebrew: Port tem prioridade.
    assert(classifyGame("Donkey Kong Bananza (port na Switch 1 s Ounce2NX) [NRO][RUS/Multi17]",
                        "3D Platformer, Action, Adventure, Homebrew", "NRO") == StoreCategory::Port);
    // Falsos positivos evitados: "Port Royal"/"Portal" são nomes, não ports;
    // "Modern"/"Nox + mod" só viram Mod quando "mod" é palavra.
    assert(classifyGame("Uncharted Tides: Port Royal [NSZ][RUS/Multi5]",
                        "Adventure, Puzzle, Hidden objects",
                        ".NSZ (compactado ~15%, tamanho instalado 0.65 GB)") == StoreCategory::Game);
    assert(classifyGame("Portal Companion collection (Portal / Portal 2) [NSP][RUS/Multi10]",
                        "Adventure, Action, Puzzle", "NSP") == StoreCategory::Game);
    assert(classifyGame("Call of Duty Modern Warfare 2 (port CoD:MW2) [NRO][RUS]",
                        "Action, Adventure, Homebrew", "NRO") == StoreCategory::Port);
    assert(classifyGame("Nox + mod Nathria [NSZ][RUS]", "Action RPG", ".NSZ") == StoreCategory::Mod);
    assert(classifyGame("Dead of the Brain (homebrew) [ENG]", "RPG", "") == StoreCategory::Homebrew);
    assert(std::string(storeCategoryName(StoreCategory::All)) == "Todos");
    assert(std::string(storeCategoryName(StoreCategory::Game)) == "Jogos");
    assert(std::string(storeCategoryName(StoreCategory::Mod)) == "Mods");
    assert(std::string(storeCategoryName(StoreCategory::Port)) == "Ports");
    assert(std::string(storeCategoryName(StoreCategory::Homebrew)) == "Homebrew");

    // Busca e filtros valem dentro da categoria ativa (applyQuery).
    std::vector<StoreGame> v(4);
    v[0].title = "Elements Destiny [NSZ][ENG]"; v[0].genre = "Role-Playing"; v[0].imageFormat = ".NSZ";
    v[1].title = "Village in the Shade [NSZ][RUS (Mod.)/ENG]"; v[1].genre = "Simulator, Farm"; v[1].imageFormat = ".NSZ";
    v[2].title = "Grand Theft Auto V (port GTA 5 s X360) [NSZ][RUS/Multi12]"; v[2].genre = "Action, Homebrew"; v[2].imageFormat = "NSZ";
    v[3].title = "Harry Potter [NRO][RUS]"; v[3].genre = "Adventure, Homebrew"; v[3].imageFormat = "NRO";
    for (size_t i = 0; i < v.size(); ++i) v[i].id = "g" + std::to_string(i);
    auto titles = [](const std::vector<const StoreGame*>& r) {
        std::vector<std::string> out;
        for (const StoreGame* g : r) out.push_back(g->title);
        return out;
    };
    StoreQuery q;
    q.category = StoreCategory::Game;
    assert(titles(applyQuery(v, q)) == std::vector<std::string>{"Elements Destiny [NSZ][ENG]"});
    q.category = StoreCategory::Mod;
    assert(titles(applyQuery(v, q)) == std::vector<std::string>{"Village in the Shade [NSZ][RUS (Mod.)/ENG]"});
    q.category = StoreCategory::Port;
    assert(titles(applyQuery(v, q)) == std::vector<std::string>{"Grand Theft Auto V (port GTA 5 s X360) [NSZ][RUS/Multi12]"});
    q.category = StoreCategory::Homebrew;
    assert(titles(applyQuery(v, q)) == std::vector<std::string>{"Harry Potter [NRO][RUS]"});
    q.category = StoreCategory::All;
    assert(applyQuery(v, q).size() == 4);
    q.category = StoreCategory::Homebrew;
    q.search = "harry"; // busca dentro da categoria
    assert(applyQuery(v, q).size() == 1);
    q.search = "village"; // fora da categoria ativa → vazio
    assert(applyQuery(v, q).empty());

    // Rodada 2: "porty" com fronteira de palavra — palavra maior não é port.
    assert(classifyGame("Reporty Games [NSP][ENG]", "Adventure", "NSP") == StoreCategory::Game);
    assert(classifyGame("Mystery porty release [NSP][RUS]", "Adventure", "NSP") == StoreCategory::Port);
    // Categoria sem item legítimo não aparece no painel (contagem 0 some).
    const std::vector<int> counts = {4, 2, 0, 1, 0}; // todos, jogos, mods, ports, homebrew
    const std::vector<StoreCategory> shown = panelCategories(
        {StoreCategory::Game, StoreCategory::Mod, StoreCategory::Port, StoreCategory::Homebrew}, counts);
    const std::vector<StoreCategory> wantShown = {StoreCategory::Game, StoreCategory::Port};
    assert(shown == wantShown);
    // Submenu de exibição: tokens dos dados do catálogo (quebra, sem repetição
    // ignorando caixa, ordenado); jogo sem gênero não ganha gênero inventado.
    std::vector<StoreGame> gt(3);
    gt[0].genre = "Action, Adventure";
    gt[1].genre = "action, Puzzle";
    gt[2].genre = "";
    const std::vector<std::string> tokens = genreTokens(gt);
    const std::vector<std::string> wantTokens = {"Action", "Adventure", "Puzzle"};
    assert(tokens == wantTokens);
    // Filtro de gênero: casa o gênero inteiro ou um token; sem gênero só
    // aparece em "Exibir tudo".
    std::vector<StoreGame> three(3);
    three[0].title = "A"; three[0].genre = "Action, Adventure"; three[0].imageFormat = "NSP";
    three[1].title = "B"; three[1].genre = "Puzzle"; three[1].imageFormat = "NSP";
    three[2].title = "C"; three[2].genre = ""; three[2].imageFormat = "NSP";
    StoreQuery gq;
    gq.genre = "Action";
    assert(titles(applyQuery(three, gq)) == std::vector<std::string>{"A"});
    gq.genre = "adventure"; // minúscula também casa
    assert(titles(applyQuery(three, gq)) == std::vector<std::string>{"A"});
    gq.genre = ""; // "Exibir tudo": todos os três
    assert(applyQuery(three, gq).size() == 3);
    puts("categorias ok");
}

static void testCoverKeys() {
    // As duas capas reais conferidas no catálogo (bytes/sha256 diferentes):
    // topic_id 6953089 e 5757587 → chaves e arquivos de cache diferentes.
    const std::string k1 = coverCacheKey(
        "6953089", "https://gitlab.com/i3sey/catalog-data/-/raw/main/covers/switch/6953089.jpg");
    const std::string k2 = coverCacheKey(
        "5757587", "https://gitlab.com/i3sey/catalog-data/-/raw/main/covers/switch/5757587.jpg");
    assert(k1 == "6953089");
    assert(k2 == "5757587");
    assert(k1 != k2);
    // Mesmo jogo (mesmo topic_id) → mesma chave, qualquer que seja a URL/mirror.
    assert(coverCacheKey("6953089", "https://gitverse.ru/.../covers/switch/6953089.jpg") == k1);
    // Sem topic_id: basename da URL; sanitização; fallback final.
    assert(coverCacheKey("", "https://x/covers/switch/12345.jpg") == "12345.jpg");
    assert(coverCacheKey("", "https://x/img.jpg?size=2") == "img.jpg");
    assert(coverCacheKey("", "") == "cover");
    assert(coverCacheKey("a/b c", "") == "abc");
    // Chave única por jogo da fixture (topic_id 6953089 no 1º jogo; os outros
    // sem topic_id caem no basename da própria URL).
    std::vector<StoreGame> games;
    std::string err;
    assert(parseCatalogJson(kFixture, games, err));
    assert(coverCacheKey(games[0].topicId, games[0].cover) == "6953089");
    puts("chaves de capa ok");
}

static void testIndex() {
    std::vector<StoreGame> games;
    std::string err;
    assert(parseCatalogJson(kFixture, games, err));
    assert(games.size() == 4);

    // Passada única: mesma ordem e mesmos campos do parse completo.
    const std::string text = kFixture;
    StoreIndex idx;
    size_t reports = 0;
    assert(buildIndex(text, "PT_BR_catalog.json", idx, err, [&](size_t done, size_t total) {
        ++reports;
        return done <= total;
    }));
    idx.catalogHash = "sha256demo";
    idx.version = "20261221T083836-343151";
    std::vector<uint64_t> offsets;
    for (size_t i = 0; i < idx.entries.size(); ++i) {
        offsets.push_back(idx.entries[i].offset);
        assert(offsets[i] < text.size() && text[offsets[i]] == '{');
        if (i) assert(offsets[i] > offsets[i - 1]);
        assert(idx.entries[i].title == games[i].title && idx.entries[i].id == games[i].id);
        assert(idx.entries[i].cover == games[i].cover && idx.entries[i].genre == games[i].genre);
    }
    assert(idx.catalogBytes == text.size());

    // Índice: formato extraído de image_format/título + campos leves
    assert(idx.entries.size() == 4);
    assert(idx.entries[0].format == "NSZ"); // ".NSZ (compactado ~79%…)"
    assert(idx.entries[0].sizeBytes == 3290000000ull);
    assert(idx.entries[0].yearValue == 2026);
    assert(idx.entries[1].format == ""); // sem image_format nem tag no título
    assert(idx.catalogFile == "PT_BR_catalog.json");
    assert(idx.catalogHash == "sha256demo");

    // Roundtrip save/load do índice
    const std::string path = "/tmp/sfm-store-test-index.json";
    ::remove(path.c_str());
    assert(indexSave(path, idx, err));
    StoreIndex loaded;
    assert(indexLoad(path, loaded, err));
    assert(loaded.catalogFile == idx.catalogFile);
    assert(loaded.catalogHash == idx.catalogHash);
    assert(loaded.version == idx.version && loaded.catalogBytes == idx.catalogBytes);
    // A versão das regras de classifyGame viaja com o índice (classV).
    assert(idx.classV == kClassifyVersion && loaded.classV == idx.classV);
    assert(loaded.entries.size() == 4);
    for (size_t i = 0; i < 4; ++i) {
        assert(loaded.entries[i].title == idx.entries[i].title);
        assert(loaded.entries[i].format == idx.entries[i].format);
        assert(loaded.entries[i].offset == idx.entries[i].offset);
        assert(loaded.entries[i].sizeBytes == idx.entries[i].sizeBytes);
        assert(loaded.entries[i].yearValue == idx.entries[i].yearValue);
        assert(loaded.entries[i].id == idx.entries[i].id);
        assert(loaded.entries[i].category == idx.entries[i].category);
    }
    // O id (que faltava no índice e colidia a chave das capas) é o mesmo do
    // registro completo; a categoria do índice bate com classifyGame.
    assert(idx.entries[0].id == "010066200E1E6000");
    assert(idx.entries[0].category == int(StoreCategory::Game));
    assert(int(classifyGame(games[0].title, games[0].genre, games[0].imageFormat)) == idx.entries[0].category);

    // readGameRecord: registro completo no offset == parse completo
    const std::string catPath = "/tmp/sfm-store-test-catalog.json";
    {
        std::ofstream f(catPath, std::ios::binary);
        f << kFixture;
    }
    StoreGame g;
    assert(readGameRecord(catPath, offsets[0], g, err));
    assert(g.title == "Elements Destiny [NSZ][ENG]");
    assert(g.magnet.find("btih:375E67F5") != std::string::npos);
    assert(g.screenshots.size() == 2);
    assert(g.titles.size() == 2);
    assert(g.titles[1].updateVersion == 655360 && g.titles[1].version == "1.1.0");
    assert(g.id == "010066200E1E6000");
    assert(readGameRecord(catPath, offsets[2], g, err));
    assert(g.title == "Metroidvania Depths" && g.titles.size() == 1);
    assert(!readGameRecord(catPath, 999999999ull, g, err));
    for (const char* bad : {"", "[", "[]", "{}", "[{\"title\":\"a\"}", "[{\"title\":\"a\"}]x", "[{\"title\":\"a\"} {}]", "[,]", "[{\"title\":\"a]"})
        assert(!buildIndex(bad, "x", loaded, err) && !err.empty());
    // Entrada sem título não invalida o índice (antes a contagem divergia e ele
    // nunca era salvo: reconstrução a cada abertura).
    assert(buildIndex("[{\"title\":\"\",\"title_id\":\"0100\"},{\"title\":\"B\"}]", "x", loaded, err) && loaded.entries.size() == 1);
    // Cancelar no meio de um catálogo grande.
    std::string large = "[";
    for (int i = 0; i < 20000; ++i) large += std::string(i ? "," : "") + "{\"title\":\"Jogo de teste " + std::to_string(i) + "\"}";
    large += "]";
    assert(!buildIndex(large, "x", loaded, err, [](size_t, size_t) { return false; }) && err == "cancelado");
    // Formato genérico (campos em outra ordem): classV também é lido.
    {
        std::ofstream f(path, std::ios::binary);
        f << "{\"entries\":[],\"classV\":7,\"catalogBytes\":10,\"version\":\"v\","
             "\"catalogHash\":\"h\",\"catalogFile\":\"c\"}";
    }
    StoreIndex generic;
    assert(indexLoad(path, generic, err));
    assert(generic.classV == 7);
    ::remove(path.c_str());
    ::remove(catPath.c_str());
    puts("índice ok");
}

static void testFormatAndFolds() {
    assert(extractFormat(".NSZ (compactado ~79%, tamanho instalado 15.48 GB)", "") == "NSZ");
    assert(extractFormat("NRO", "") == "NRO");
    assert(extractFormat("NSP,", "") == "NSP");
    assert(extractFormat("xci", "") == "XCI"); // minúsculas normalizam
    assert(extractFormat("", "Jogo [XCI] Edition") == "XCI");
    assert(extractFormat("", "Sem formato algum") == "");
    assert(foldAccents("Ação") == "Acao");
    assert(foldAccents("Çedilha Ñandú Ýpsilon ß") == "Cedilha Nandu Ypsilon s");
    assert(foldAccents("Índice ção") == "Indice cao");
    assert(foldAccents("already plain") == "already plain");
    assert(foldAccents("") == "");
    puts("formato/acentos ok");
}

static void testQueryExtended() {
    std::vector<StoreGame> games;
    std::string err;
    assert(parseCatalogJson(kFixture, games, err));
    const std::string g1 = "010066200E1E6000", g2 = "t-arcade-racer-turbo",
                      g3 = "0100ABCDEF123456", g4 = "t-cozy-farm-days";
    // Formato
    StoreQuery q;
    q.format = "NSZ";
    assert(samePtrs(applyQuery(games, q), idsToPtrs(games, {g1})));
    // Ano mínimo
    q = StoreQuery{};
    q.yearMin = 2025;
    assert(samePtrs(applyQuery(games, q), idsToPtrs(games, {g1, g3})));
    // Tamanho máximo
    q = StoreQuery{};
    q.sizeMax = 700000000ull;
    assert(samePtrs(applyQuery(games, q), idsToPtrs(games, {g2, g4})));
    // Nome Z-A
    q = StoreQuery{};
    q.sort = SortKey::Name;
    q.ascending = false;
    assert(samePtrs(applyQuery(games, q), idsToPtrs(games, {g3, g1, g4, g2})));
    // Mais recentes (ano desc)
    q = StoreQuery{};
    q.sort = SortKey::Year;
    q.ascending = false;
    assert(samePtrs(applyQuery(games, q), idsToPtrs(games, {g1, g3, g2, g4})));
    // Menor tamanho (size asc)
    q = StoreQuery{};
    q.sort = SortKey::Size;
    q.ascending = true;
    assert(samePtrs(applyQuery(games, q), idsToPtrs(games, {g4, g2, g3, g1})));
    // Combinação formato + ano (formato minúsculo casa)
    q = StoreQuery{};
    q.format = "nsz";
    q.yearMin = 2020;
    assert(samePtrs(applyQuery(games, q), idsToPtrs(games, {g1})));
    puts("consulta estendida ok");
}

static std::string slurpFile(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    return std::string((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
}

// ---- servidor HTTP local (porta efêmera, 127.0.0.1): manifest + catálogo
struct TinyServer {
    int fd = -1;
    unsigned port = 0;
    std::thread th;
    std::atomic<int> requests{0};
    std::string manifestBody = "{\"version\":\"v1\",\"files\":{}}";
    std::string catalogBody = "[]";
    bool redirectCatalog = false;
    std::atomic<bool> running{true};

    int start() {
        fd = socket(AF_INET, SOCK_STREAM, 0);
        assert(fd >= 0);
        int one = 1;
        setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof one);
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = inet_addr("127.0.0.1");
        addr.sin_port = 0; // porta efêmera
        assert(bind(fd, (sockaddr*)&addr, sizeof addr) == 0);
        socklen_t len = sizeof addr;
        assert(getsockname(fd, (sockaddr*)&addr, &len) == 0);
        port = ntohs(addr.sin_port);
        assert(listen(fd, 4) == 0);
        th = std::thread([this] { loop(); });
        return int(port);
    }
    void stop() {
        running = false;
        shutdown(fd, SHUT_RDWR);
        if (th.joinable()) th.join();
        close(fd);
    }
    static std::string respond(const std::string& status, const std::string& body,
                               const std::string& location) {
        std::string r = "HTTP/1.1 " + status + "\r\n";
        if (!location.empty()) r += "Location: " + location + "\r\n";
        r += "Content-Type: application/json\r\nContent-Length: " + std::to_string(body.size()) +
             "\r\nConnection: close\r\n\r\n" + body;
        return r;
    }
    static std::string respondChunked(const std::string& body) {
        std::string r = "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\n"
                        "Transfer-Encoding: chunked\r\nConnection: close\r\n\r\n";
        const size_t mid = body.size() / 2;
        const std::string parts[2] = {body.substr(0, mid), body.substr(mid)};
        for (const std::string& part : parts) {
            char hex[16];
            snprintf(hex, sizeof hex, "%zx\r\n", part.size());
            r += hex;
            r += part;
            r += "\r\n";
        }
        r += "0\r\n\r\n";
        return r;
    }
    void loop() {
        while (running) {
            const int c = accept(fd, nullptr, nullptr);
            if (c < 0) break;
            handle(c);
            close(c);
        }
    }
    void handle(int c) {
        std::string req;
        char buf[4096];
        for (;;) {
            const ssize_t n = read(c, buf, sizeof buf);
            if (n <= 0) break;
            req.append(buf, size_t(n));
            if (req.find("\r\n\r\n") != std::string::npos) break;
        }
        if (req.empty()) return;
        ++requests;
        const size_t sp = req.find(' ');
        const size_t sp2 = sp == std::string::npos ? std::string::npos : req.find(" HTTP", sp);
        if (sp == std::string::npos || sp2 == std::string::npos) return;
        const std::string path = req.substr(sp + 1, sp2 - sp - 1);
        std::string out;
        // manifest em chunked (exercita responseComplete+dechunk); catálogo em Content-Length.
        if (path == "/manifest.json") out = respondChunked(manifestBody);
        else if (path == "/PT_BR_catalog.json") {
            if (redirectCatalog) out = respond("302 Found", "", "/redirected-catalog.json");
            else out = respond("200 OK", catalogBody, "");
        } else if (path == "/redirected-catalog.json") out = respond("200 OK", catalogBody, "");
        else if (path == "/limite") out = "HTTP/1.1 429 Too Many Requests\r\nRetry-After: 37\r\nContent-Length: 0\r\n\r\n";
        else if (path == "/cortado") out = "HTTP/1.1 200 OK\r\nContent-Length: 999\r\n\r\npela metade";
        else out = respond("404 Not Found", "{\"error\":\"nao encontrado\"}", "");
        const char* p = out.data();
        size_t left = out.size();
        while (left) {
            const ssize_t w = ::write(c, p, left);
            if (w <= 0) break;
            p += w;
            left -= size_t(w);
        }
    }
};

// Dois espelhos com o mesmo conteúdo e endereços de capa próprios, como o
// GitLab e o GitVerse: mesma versão, hashes diferentes.
struct Mirrors {
    std::string version = "20261221T083836-343151";
    std::string title = "Jogo Um";
    bool down[2] = {false, false};    // 429 em tudo
    bool catalogDown[2] = {false, false};
    bool corrupt = false;
    int manifests[2] = {0, 0}, catalogs[2] = {0, 0};
    std::string base(int i) const { return i ? "https://b.example/raw/" : "https://a.example/-/raw/main/"; }
    std::string catalog(int i) const {
        return "[{\"title\":\"" + title + "\",\"topic_id\":\"11\",\"cover\":\"" + base(i) + "covers/11.jpg\",\"magnet\":\"magnet:?x\"},"
               "{\"title\":\"Jogo Dois\",\"topic_id\":\"22\",\"cover\":\"" + base(i) + "covers/22.jpg\"}]";
    }
    std::string manifest(int i) const {
        return "{\"version\":\"" + version + "\",\"files\":{\"PT_BR_catalog.json\":\"" + sha256Hex(catalog(i)) + "\"}}";
    }
    bool fetch(const std::string& url, std::string& body, std::string& err) {
        for (int i : {0, 1}) {
            if (url.compare(0, base(i).size(), base(i)) != 0) continue;
            const bool man = url.find("manifest") != std::string::npos;
            ++(man ? manifests : catalogs)[i];
            if (down[i] || (!man && catalogDown[i])) { err = "loja: HTTP 429"; return false; }
            body = man ? manifest(i) : catalog(i);
            if (!man && corrupt) body[body.size() / 2] ^= 1;
            return true;
        }
        err = "url inesperada " + url;
        return false;
    }
};

static std::string g_dir;
static void cleanDir() { assert(system(("rm -rf '" + g_dir + "' && mkdir -p '" + g_dir + "'").c_str()) == 0); }
static LibraryOptions libraryOptions(Mirrors& m) {
    LibraryOptions o;
    o.cacheDir = g_dir;
    o.mirrors = {m.base(0), m.base(1)};
    o.fetch = [&m](const std::string& u, std::string& b, std::string& e) { return m.fetch(u, b, e); };
    return o;
}

static void testLibrary() {
    cleanDir();
    Mirrors m;
    int indexed = 0;
    LibraryOptions o = libraryOptions(m);
    o.progress = [&](Stage s, uint64_t, uint64_t) { indexed += s == Stage::Saving; return true; };
    StoreIndex idx;
    std::string reason, err;
    const std::string indexPath = g_dir + "/index-PT_BR_catalog.json.json", catalogPath = g_dir + "/PT_BR_catalog.json";

    // Cartão vazio: nada para abrir; a atualização traz e salva tudo.
    assert(!openLibrary(o, idx, reason, err) && reason == "sem-indice" && !err.empty());
    assert(updateLibrary(o, idx, err) == Update::Changed && err.empty());
    assert(idx.entries.size() == 2 && idx.version == m.version && indexed == 1);
    assert(m.catalogs[0] == 1 && m.catalogs[1] == 0);

    // DEFEITO DO CONSOLE: nova sessão com o índice salvo nunca reconstrói…
    for (int session = 0; session < 3; ++session) {
        StoreIndex again;
        assert(openLibrary(o, again, reason, err) && reason.empty());
        assert(again.entries.size() == 2 && again.catalogHash == idx.catalogHash);
    }
    assert(indexed == 1);
    // …nem quando o GitLab responde 429 e o outro espelho, com outro hash para
    // a mesma versão, assume (antes: 22 MB de novo + reconstrução a cada troca).
    for (int turn = 0; turn < 4; ++turn) {
        m.down[0] = turn % 2 == 0;
        assert(updateLibrary(o, idx, err) == Update::Unchanged);
    }
    assert(indexed == 1 && m.catalogs[0] + m.catalogs[1] == 1);
    m.down[0] = false;

    // Espelho atrasado não "atualiza" para trás.
    m.version = "20261101T000000-1";
    m.title = "Versão antiga";
    assert(updateLibrary(o, idx, err) == Update::Unchanged && idx.entries[0].title == "Jogo Um" && indexed == 1);

    // Versão nova: baixa do primeiro espelho que entrega manifest E catálogo.
    m.version = "20270101T000000-1";
    m.title = "Jogo Novo";
    m.catalogDown[0] = true;
    assert(updateLibrary(o, idx, err) == Update::Changed && idx.entries[0].title == "Jogo Novo" && indexed == 2);
    assert(slurpFile(catalogPath) == m.catalog(1)); // o par veio inteiro do segundo
    StoreGame game;
    assert(readGameRecord(catalogPath, idx.entries[1].offset, game, err) && game.title == "Jogo Dois");
    m.catalogDown[0] = false;

    // Download corrompido ou rede fora: a biblioteca boa continua no cartão.
    m.corrupt = true;
    m.version = "20270202T000000-1";
    m.title = "Jogo Seguinte";
    const std::string before = slurpFile(indexPath);
    assert(updateLibrary(o, idx, err) == Update::Failed && err.find("sha256") != std::string::npos);
    m.corrupt = false;
    m.down[0] = m.down[1] = true;
    assert(updateLibrary(o, idx, err) == Update::Failed && !err.empty());
    assert(slurpFile(indexPath) == before && idx.entries[0].title == "Jogo Novo");
    m.down[0] = m.down[1] = false;
    LibraryOptions stop = o;
    stop.progress = [](Stage s, uint64_t, uint64_t) { return s != Stage::Downloading; };
    assert(updateLibrary(stop, idx, err) == Update::Cancelled && slurpFile(indexPath) == before);

    // Índice da versão anterior do aplicativo (sem versão/tamanho/regras):
    // é refeito uma vez com as regras atuais (classV novo), mesmo com o
    // catálogo igual no cartão — categorias antigas não valem mais.
    std::string legacy = before;
    const size_t at = legacy.find(",\"version\":"), end = legacy.find(",\"entries\":");
    legacy.erase(at, end - at);
    { std::ofstream(indexPath, std::ios::binary) << legacy; }
    StoreIndex adopted;
    assert(openLibrary(o, adopted, reason, err) && reason == "regras-classificacao" && indexed == 3);
    assert(adopted.version == "20270101T000000-1" && adopted.classV == kClassifyVersion);
    assert(slurpFile(indexPath) == before); // refeito igual ao índice atual
    // Índice com classV atual é reaproveitado sem reconstruir.
    assert(openLibrary(o, adopted, reason, err) && reason.empty() && indexed == 3);
    assert(adopted.classV == kClassifyVersion);

    // Reconstrução só com motivo: índice apagado, ilegível ou de outro arquivo.
    remove(indexPath.c_str());
    assert(openLibrary(o, adopted, reason, err) && reason == "sem-indice" && indexed == 4);
    assert(adopted.version == "20270101T000000-1" && adopted.catalogHash == idx.catalogHash);
    { std::ofstream(indexPath, std::ios::binary) << "{\"catalogFile\":"; }
    assert(openLibrary(o, adopted, reason, err) && reason == "indice-ilegivel" && indexed == 5);
    { std::ofstream(catalogPath, std::ios::binary | std::ios::app) << "\n"; }
    assert(openLibrary(o, adopted, reason, err) && reason == "catalogo-trocado" && indexed == 6);
    assert(openLibrary(o, adopted, reason, err) && reason.empty() && indexed == 6);
    // Troca interrompida entre apagar e renomear: o arquivo novo é recuperado.
    assert(rename(catalogPath.c_str(), (catalogPath + ".novo").c_str()) == 0);
    std::string text;
    assert(readFile(catalogPath, text, err) && !text.empty());
    puts("biblioteca ok");
}

static void testLoader() {
    cleanDir();
    Mirrors m;
    std::atomic<bool> hold{true};
    LibraryOptions o = libraryOptions(m);
    o.fetch = [&](const std::string& u, std::string& b, std::string& e) {
        while (hold) usleep(1000);
        return m.fetch(u, b, e);
    };
    auto finish = [](LibraryLoader& l, int& indexes) {
        LibraryLoader::Event e, last;
        for (int i = 0; i < 5000; ++i) {
            while (l.take(e)) { indexes += e.hasIndex; if (e.finished) return e; }
            usleep(1000);
        }
        assert(false);
        return last;
    };
    LibraryLoader loader;
    int indexes = 0;
    // Primeira vez: a chamada volta na hora, com a rede ainda parada.
    assert(loader.start(o, false) && !loader.start(o, false) && loader.snapshot().running);
    usleep(20000);
    assert(loader.snapshot().running && loader.snapshot().stage == Stage::Checking);
    hold = false;
    LibraryLoader::Event e = finish(loader, indexes);
    assert(e.update == Update::Changed && e.online && indexes == 1 && !loader.snapshot().running);
    // Biblioteca pronta: abre sem tocar na rede.
    const int asked = m.manifests[0];
    assert(loader.start(o, false));
    e = finish(loader, indexes);
    assert(indexes == 2 && !e.online && m.manifests[0] == asked);
    // Atualizar: a biblioteca chega antes da resposta da internet.
    hold = true;
    assert(loader.start(o, true));
    LibraryLoader::Event first;
    for (int i = 0; i < 2000 && !loader.take(first); ++i) usleep(1000);
    assert(first.hasIndex && !first.finished && loader.snapshot().running);
    hold = false;
    e = finish(loader, indexes);
    assert(e.update == Update::Unchanged && e.online);
    // Sem biblioteca e sem rede: erro com texto, sem índice.
    cleanDir();
    m.down[0] = m.down[1] = true;
    indexes = 0;
    assert(loader.start(o, false));
    e = finish(loader, indexes);
    assert(e.update == Update::Failed && !e.error.empty() && indexes == 0);
    assert(loader.start(o, true));
    loader.stop(); // sair do app no meio não deixa thread para trás
    puts("carregador ok");
}

static void testCoverQueue() {
    const std::string a = mirrorBaseUrl(0), b = mirrorBaseUrl(1);
    assert(imageSources(a + "covers/1.jpg") == (std::vector<std::string>{a + "covers/1.jpg", b + "covers/1.jpg"}));
    assert(imageSources(b + "x").size() == 2 && imageSources("https://img.example/x.jpg").size() == 1);
    auto page = [&](int from, int n) {
        std::vector<ImageWant> v;
        for (int i = 0; i < n; ++i) v.push_back({std::to_string(from + i), a + "covers/" + std::to_string(from + i) + ".jpg"});
        return v;
    };
    // Ordem da tela, no máximo 2 ao mesmo tempo, com intervalo por espelho.
    CoverQueue q(2, 250);
    ImageFetch j1, j2, j3;
    assert(!q.next(0, j1));
    q.want(page(1, 9));
    assert(q.next(1000, j1) && j1.key == "1" && j1.host == "gitlab.com");
    assert(q.next(1000, j2) && j2.key == "2" && j2.host == "gitverse.ru"); // GitLab no intervalo: usa o outro
    assert(!q.next(5000, j3)); // dois em voo
    q.finish(j1, FetchOutcome::Ok, 0, 5000);
    assert(q.next(5000, j3) && j3.key == "3");
    q.finish(j2, FetchOutcome::Ok, 0, 5000);
    q.finish(j3, FetchOutcome::Ok, 0, 5000);

    // SITUAÇÃO DO CONSOLE: GitLab em 429 para tudo. Uma página de 9 capas chega
    // inteira pelo outro espelho com UM pedido recusado, não dezenas.
    CoverQueue g(2, 250);
    g.want(page(1, 9));
    std::set<std::string> have;
    int refused = 0;
    uint64_t now = 0;
    for (; now < 20000 && have.size() < 9; now += 50) {
        ImageFetch j;
        while (g.next(now, j)) {
            if (j.host == "gitlab.com") { ++refused; g.finish(j, FetchOutcome::Limited, 0, now); }
            else { have.insert(j.key); g.finish(j, FetchOutcome::Ok, 0, now); }
            std::vector<ImageWant> rest;
            for (auto& w : page(1, 9)) if (!have.count(w.key)) rest.push_back(w);
            g.want(rest);
        }
    }
    assert(have.size() == 9 && refused == 1 && now < 4000);

    // Os dois espelhos em 429 por 10 minutos: poucos pedidos, cada vez mais
    // espaçados, e nenhuma capa marcada como perdida.
    CoverQueue both(2, 250);
    both.want(page(1, 9));
    std::vector<uint64_t> tries;
    for (now = 0; now < 600000; now += 50) {
        ImageFetch j;
        while (both.next(now, j)) { tries.push_back(now); both.finish(j, FetchOutcome::Limited, 0, now); }
    }
    assert(tries.size() == 12); // por espelho: 0, 15, 45, 105, 225 e 465 s
    for (int i = 1; i <= 9; ++i) assert(!both.unavailable(std::to_string(i)));
    // Retry-After manda, dentro de limites; depois disso volta a pedir.
    CoverQueue r(1, 250);
    r.want({{"x", "https://img.example/x.jpg"}});
    assert(r.next(0, j1));
    r.finish(j1, FetchOutcome::Limited, 90, 0);
    assert(r.waitFor("img.example", 0) == 90000 && !r.next(89999, j1) && r.next(90000, j1));
    r.finish(j1, FetchOutcome::Limited, 999999, 90000);
    assert(r.waitFor("img.example", 90000) == 900000);

    // 404 nos dois: sem capa. 404 em um: tenta o outro. Sair da tela: não pede.
    CoverQueue n(1, 0);
    n.want(page(1, 2));
    assert(n.next(0, j1) && j1.host == "gitlab.com");
    n.finish(j1, FetchOutcome::Missing, 0, 0);
    assert(!n.unavailable("1") && n.next(1, j1) && j1.key == "1" && j1.host == "gitverse.ru");
    n.finish(j1, FetchOutcome::Missing, 0, 1);
    assert(n.unavailable("1") && n.next(2, j1) && j1.key == "2");
    n.finish(j1, FetchOutcome::Failed, 0, 2); // queda de rede também espera
    assert(n.waitFor("gitlab.com", 2) == 2000);
    n.want({});
    assert(!n.next(100000, j1));
    n.retryUnavailable();
    assert(!n.unavailable("1"));
    puts("fila de capas ok");
}

static void testStoreNet() {
    // sha256 do vetor conhecido ("abc")
    assert(sha256Hex("abc") == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    cleanDir();
    TinyServer srv;
    const int port = srv.start();
    const std::string base = "http://127.0.0.1:" + std::to_string(port) + "/";
    srv.catalogBody = kFixture;
    srv.manifestBody = std::string("{\"version\":\"v1\",\"files\":{\"PT_BR_catalog.json\":\"") +
                       sha256Hex(srv.catalogBody) + "\"}}";
    // Fluxo completo pelo HTTP real: chunked, Content-Length e 302.
    LibraryOptions o;
    o.cacheDir = g_dir;
    o.mirrors = {base};
    uint64_t seen = 0, total = 0;
    o.progress = [&](Stage s, uint64_t d, uint64_t t) { if (s == Stage::Downloading && d) { seen = d; total = t; } return true; };
    StoreIndex idx;
    std::string err, body;
    srv.redirectCatalog = true;
    if (updateLibrary(o, idx, err) != Update::Changed) { fprintf(stderr, "FALHOU: %s\n", err.c_str()); assert(false); }
    assert(idx.entries.size() == 4 && idx.version == "v1" && srv.requests == 3);
    assert(seen >= srv.catalogBody.size() && total == srv.catalogBody.size());
    assert(slurpFile(g_dir + "/PT_BR_catalog.json") == kFixture);
    assert(updateLibrary(o, idx, err) == Update::Unchanged && srv.requests == 4); // só o manifest

    // Status e Retry-After chegam a quem chama; cancelar interrompe.
    int status = 0, retry = 0;
    FetchHooks hooks;
    hooks.status = &status;
    hooks.retryAfter = &retry;
    assert(!httpFetch(base + "limite", body, err, 3000, hooks) && status == 429 && retry == 37);
    assert(!httpFetch(base + "nada", body, err, 3000, hooks) && status == 404 && retry == 0);
    assert(!httpFetch(base + "cortado", body, err, 3000, hooks) && err.find("incompleta") != std::string::npos);
    hooks.progress = [](uint64_t, uint64_t) { return false; };
    assert(!httpFetch(base + "manifest.json", body, err, 3000, hooks));
    assert(!httpFetch("http://127.0.0.1:1/x", body, err, 1000) && !err.empty());

    // Duas threads pedindo ao mesmo tempo: a rede só desliga no fim das duas.
    socketInitCalls = 0;
    socketExitCalls = 0;
    {
        const sfm::net::Lease screen(sfm::net::Client::Store);
        std::thread other([&] { std::string b, e; for (int i = 0; i < 20; ++i) assert(httpFetch(base + "manifest.json", b, e, 3000)); });
        for (int i = 0; i < 20; ++i) assert(httpFetch(base + "manifest.json", body, err, 3000));
        other.join();
        assert(socketInitCalls == 1 && socketExitCalls == 0);
    }
    assert(socketExitCalls == 1);
    srv.stop();
    puts("loja rede ok");
}

int main() {
    setvbuf(stdout, nullptr, _IOLBF, 0);
    char pattern[] = "/tmp/sfm-store-XXXXXX";
    assert(mkdtemp(pattern));
    g_dir = pattern;
    testParseCatalog();
    testParseSize();
    testParseManifest();
    testApplyQuery();
    testQueryExtended();
    testIndex();
    testCategories();
    testCoverKeys();
    testFormatAndFolds();
    testImages();
    testCollections();
    testFavorites();
    testRegistry();
    testMirrors();
    testLibrary();
    testLoader();
    testCoverQueue();
    testStoreNet();
    assert(system(("rm -rf '" + g_dir + "'").c_str()) == 0);
    puts("store host tests OK");
    return 0;
}