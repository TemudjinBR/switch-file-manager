#include "app_input.h"
#define main sfm_application_main
#include "../../src/app/main.cpp"

// Registro de desinstalações dos stubs de host (game_install_host.cpp).
namespace sfm::games { extern std::vector<std::string> uninstallCalls; }
#undef main
#include "updates/update_http.h"
#include <cassert>
#include <fstream>
#include <iostream>
#include <thread>
// Simula outro produtor criando o destino entre uniqueName e mkdir da extração.
static bool zipRootRace = false;
extern "C" int __real_mkdir(const char*, mode_t);
extern "C" int __wrap_mkdir(const char* path, mode_t mode) {
    if (zipRootRace && std::string(path) == "sdmc:/fixtures/entrada") {
        zipRootRace = false;
        const int result = __real_mkdir(path, mode);
        assert(result == 0);
        std::ofstream(std::string(path) + "/pessoal.txt") << "preservar";
        errno = EEXIST;
        return -1;
    }
    return __real_mkdir(path, mode);
}
namespace sfm::ui {
bool initialize() { return initializePreview("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"); }
} // namespace sfm::ui
static void seed() {
    g_session = {};
    g_hint.clear();
    active = 0;
    panes[0] = {};
    panes[1] = {};
    panes[0].path = "sdmc:/fixtures";
    panes[0].reload();
    host_input::reset();
    gd::testDir = "legacy";
    tp = {};
}
static void snapshot(const std::string &path) {
    std::ofstream out(path, std::ios::binary);
    out << "P6\n" << W << " " << H << "\n255\n";
    const auto *pixels = previewPixels();
    for (int i = 0; i < W * H; ++i) {
        char rgb[] = {char(pixels[i]), char(pixels[i] >> 8), char(pixels[i] >> 16)};
        out.write(rgb, 3);
    }
    assert(out.good());
}

// Macro57: callbacks/renderer reais; fixtures locais ou metadados de API fictícios.
static void sort57Menu(int criterion, bool descending) {
    host_input::reset();
    for (int n = 0; n < criterion; ++n) host_input::tap(HidNpadButton_Down);
    host_input::tap(HidNpadButton_A);host_input::frames.insert(host_input::frames.end(),120,0);
    if ((criterion == 1 || criterion == 2) != descending) {
        for (int n = criterion; n < 4; ++n) host_input::tap(HidNpadButton_Down);
        host_input::tap(HidNpadButton_A);host_input::frames.insert(host_input::frames.end(),120,0);
    }
    host_input::frames.insert(host_input::frames.end(), 120, 0);
    host_input::tap(HidNpadButton_B);
    sortMenu();
}
static std::vector<std::string> sort57Names(const Pane &pane) {
    std::vector<std::string> names;
    for (const auto &entry : pane.items) names.push_back(entry.name);
    return names;
}
static void sort57Matrix(const char *spec) {
    char topology[16]{}; int criterion = -1, direction = -1;
    assert(sscanf(spec, "%15[^-]-%d-%d", topology, &criterion, &direction) == 3);
    assert(criterion >= 0 && criterion < 4 && direction >= 0 && direction < 2);
    auto &pane = panes[0];
    pane.path = "sdmc:/fixtures/sort57"; assert(pane.reload());
    const bool directories = std::string(topology) != "files", files = std::string(topology) != "folders";
    const std::string focus = directories ? "mu.aa" : "Beta.bin";
    for (size_t n = 0; n < pane.items.size(); ++n) if (pane.items[n].key == focus) pane.cur = int(n);
    pane.marks = {focus}; pane.contextFocused = true;
    panes[1] = pane;
    const auto inactive = sort57Names(panes[1]);
    sort57Menu(criterion, direction != 0);
    std::vector<std::string> expected, folderOrder = {"Alpha.zz", "mu.aa", "Zulu"};
    if (criterion == 2 && !getenv("SFM_TEST_DIR_STAT_ZERO")) folderOrder = {"mu.aa", "Zulu", "Alpha.zz"};
    const std::vector<std::vector<std::string>> fileOrders = {
        {"alpha.zip", "Beta.bin", "zebra.txt"}, {"alpha.zip", "zebra.txt", "Beta.bin"},
        {"alpha.zip", "zebra.txt", "Beta.bin"}, {"Beta.bin", "zebra.txt", "alpha.zip"}};
    auto fileOrder = fileOrders[criterion];
    if (direction) { if(criterion!=1) std::reverse(folderOrder.begin(), folderOrder.end()); std::reverse(fileOrder.begin(), fileOrder.end()); }
    if (directories) expected.insert(expected.end(), folderOrder.begin(), folderOrder.end());
    if (files) expected.insert(expected.end(), fileOrder.begin(), fileOrder.end());
    const auto actual = sort57Names(pane);
    if (actual != expected) {
        std::cerr << "sort57 " << spec << "\nEsperado: "; for (const auto &v : expected) std::cerr << v << ' ';
        std::cerr << "\nObtido: "; for (const auto &v : actual) std::cerr << v << ' '; std::cerr << '\n';
    }
    assert(actual == expected);
    assert(pane.sortMode == criterion && pane.sortDesc == bool(direction));
    assert(pane.items[pane.cur].key == focus && pane.marks == std::set<std::string>{focus});
    assert(sort57Names(panes[1]) == inactive && panes[1].sortMode == 0 && !panes[1].sortDesc);
    clearPreviewText(); drawPane(pane, 28, true);
    std::vector<std::string> rendered;
    for (const auto &row : previewText()) if (std::find(expected.begin(), expected.end(), row.original) != expected.end()) rendered.push_back(row.original);
    assert(rendered == expected);
    pane.filter = "a"; assert(pane.reload());
    std::vector<std::string> filtered;
    for (const auto &name : expected) if (lower(name).find('a') != std::string::npos) filtered.push_back(name);
    assert(sort57Names(pane) == filtered && pane.sortMode == criterion && pane.sortDesc == bool(direction));
    pane.filter.clear(); assert(pane.reload(directories ? "Alpha.zz" : "Beta.bin"));
    assert(sort57Names(pane) == expected);
    if (directories) {
        const auto path = pane.path;
        openCur(); assert(pane.path == path + "/Alpha.zz");
        assert(pane.sortMode == criterion && pane.sortDesc == bool(direction));
        goUp(); assert(pane.path == path && sort57Names(pane) == expected);
        assert(pane.items[pane.cur].key == "Alpha.zz");
    }
    assert(sort57Names(panes[1]) == inactive && !g_quit);
}
static void sort57Scroll() {
    auto &pane = panes[0]; pane.path = "sdmc:/fixtures/sort57"; assert(pane.reload());
    for (size_t n=0;n<pane.items.size();++n) if(pane.items[n].key=="D10") pane.cur=int(n);
    pane.contextFocused=true; pane.marks={"D02"};
    for (int criterion=0;criterion<4;++criterion) {
        sort57Menu(criterion,true);
        std::vector<std::string> expected;
        for(int n=25;n>=0;--n) { char name[16]; snprintf(name,sizeof name,"D%02d",n); expected.push_back(name); }
        if(criterion==1)std::reverse(expected.begin(),expected.end());
        assert(sort57Names(pane)==expected && pane.items[pane.cur].key=="D10");
        assert(pane.cur>=pane.scroll && pane.cur<pane.scroll+ROWS && pane.marks==std::set<std::string>{"D02"});
        clearPreviewText(); drawPane(pane,28,true);
        std::vector<std::string> visible;
        for(const auto &row:previewText()) if(std::find(expected.begin(),expected.end(),row.original)!=expected.end()) visible.push_back(row.original);
        std::vector<std::string> slice(expected.begin()+pane.scroll, expected.begin()+std::min(int(expected.size()),pane.scroll+ROWS+1));
        assert(visible==slice);
    }
}
static void sort57DriveTies() {
    Pane pane; pane.drive=true; pane.sortMode=2;
    auto add=[&](const char *name,const char *key,bool dir,time_t time) { Entry e; e.name=name;e.key=key;e.id=key;e.dir=dir;e.mtime=time;pane.items.push_back(e); };
    add("Same","folder-b",true,0); add("Same","folder-a",true,0);
    add("Known","folder-date",true,100); add("Unknown","file-unknown",false,0); add("Known","file-date",false,200);
    pane.cur=0; pane.marks={"folder-b"};
    for(bool descending:{false,true}) {
        pane.sortDesc=descending; pane.resort();
        std::vector<std::string> keys; for(const auto &entry:pane.items)keys.push_back(entry.key);
        assert(keys==std::vector<std::string>({"folder-date","folder-a","folder-b","file-date","file-unknown"}));
        assert(pane.items[pane.cur].key=="folder-b" && pane.marks==std::set<std::string>{"folder-b"});
    }
}

// ---- loja e downloads
static const std::string kStore = "sdmc:/switch/SwitchFileManager/cache/store";
// Catálogo de exemplo com capas em PPM (o decodificador aceita pelo conteúdo).
static void seedStore(int games, int covers) {
    assert(system(("mkdir -p '" + kStore + "/covers'").c_str()) == 0);
    // Nomes cobrindo as quatro classificações: jogo comum, port real (tag
    // "(port ...)"), homebrew real (tag "(homebrew)") e mod real ("Mod" no
    // título) — o painel de categorias dinâmico precisa das quatro cheias.
    const char *names[] = {"Aventura nas Ilhas", "Corrida Estelar Deluxe", "Fazenda do Vale Tranquilo: edição completa com todos os pacotes",
                           "Clássico Espacial (port nativo)", "Quebra-cabeça Noturno (homebrew)", "Tênis de Mesa", "Mod de texturas em alta resolução"};
    std::ofstream out(kStore + "/PT_BR_catalog.json", std::ios::binary);
    std::string description;
    for (int i = 0; i < 9; ++i) description += "Texto de exemplo para a tela de detalhes, com o resumo do jogo em algumas linhas. ";
    description += "FIM-DO-TEXTO";
    out << "[";
    for (int i = 0; i < games; ++i) {
        out << (i ? "," : "") << "{\"title\":\"" << names[i % 7] << (i < 7 ? "" : " " + std::to_string(i + 1))
            << "\",\"genre\":\"" << (i % 2 ? "Corrida, Esporte" : "Aventura, Ação") << "\",\"year\":\"" << 2018 + i % 8
            << "\",\"size\":\"" << 1 + i % 9 << ".5 GB\",\"image_format\":\"" << (i % 3 ? "NSZ" : "NSP")
            << "\",\"topic_id\":\"" << 1000 + i << "\",\"cover\":\"http://127.0.0.1:9/covers/" << 1000 + i
            << ".jpg\",\"developer\":\"Estúdio Exemplo\",\"languages\":\"Português, Inglês\","
               "\"magnet\":\"magnet:?xt=urn:btih:0123456789abcdef0123456789abcdef01234567&dn=exemplo\","
               "\"screenshots\":[\"http://127.0.0.1:9/s/a.jpg\",\"http://127.0.0.1:9/s/b.jpg\",\"http://127.0.0.1:9/s/c.jpg\"],"
               "\"description\":\"" << description << "\"}";
    }
    out << "]";
    assert(system(("mkdir -p '" + kStore + "/screenshots'").c_str()) == 0);
    for (int i = 0; i < covers + 3; ++i) {
        if (i < covers && i % 7 == 5) continue; // algumas ficam para a rede
        const bool shot = i >= covers;
        const int width = shot ? 480 : 184, height = shot ? 270 : 300;
        std::ofstream image(kStore + (shot ? std::string("/screenshots/") + char('a' + i - covers) : "/covers/" + std::to_string(1000 + i)) + ".jpg", std::ios::binary);
        image << "P6\n" << width << " " << height << "\n255\n";
        for (int y = 0; y < height; ++y)
            for (int x = 0; x < width; ++x) {
                const bool sun = (x - 92) * (x - 92) + (y - 110) * (y - 110) < 2500;
                const int band = (y + x / 3) / 40;
                image << char(sun ? 250 : (i * 53 + band * 18) % 200 + 30) << char(sun ? 210 : (i * 97 + y / 3) % 180 + 20)
                      << char(sun ? 90 : (i * 31 + 90 + band * 9) % 200 + 40);
            }
    }
}
// Roda a interface em tempo real até a condição: as threads da loja precisam de tempo.
static void realTime(unsigned us = 3000) { host_input::mutation = [us](size_t) { usleep(us); }; }

// Peer mínimo e correto (BEP 3) para baixar de verdade pela tela.
struct ScreenSeeder : sfm::net::torrent::PeerConn {
    std::string content, hash, out, in;
    bool greeted = false;
    bool send(const std::string &bytes) override {
        using namespace sfm::net::torrent;
        in += bytes;
        auto push = [&](const std::vector<uint8_t> &v) { out.append(reinterpret_cast<const char *>(v.data()), v.size()); };
        if (!greeted) {
            if (in.size() < 68) return true;
            in.erase(0, 68);
            greeted = true;
            push(encodeHandshake(hash, std::string(20, 's')));
            push(encodeMessage(5, std::string(1, char(0x80)))); // tem a única peça
            push(encodeMessage(1, ""));
        }
        size_t used = 0;
        Message m;
        std::string err;
        while (decodeMessage(in, used, m, err)) {
            in.erase(0, used);
            if (m.id != 6) continue;
            auto word = [&](size_t at) { uint32_t v = 0; for (size_t i = 0; i < 4; ++i) v = v << 8 | uint8_t(m.payload[at + i]); return v; };
            push(encodeMessage(7, m.payload.substr(0, 8) + content.substr(word(4), word(8))));
        }
        return true;
    }
    bool recv(std::string &to, int) override {
        if (out.empty()) return false;
        to += out;
        out.clear();
        return true;
    }
    void close() override {}
};
static sfm::net::torrent::MetaInfo screenTorrent(const std::string &name, const std::string &content) {
    const std::string info = "d6:lengthi" + std::to_string(content.size()) + "e4:name" + std::to_string(name.size()) + ":" + name +
                             "12:piece lengthi65536e6:pieces20:" + sfm::net::torrent::sha1Raw(content) + "e";
    sfm::net::torrent::MetaInfo meta;
    std::string err;
    assert(sfm::net::torrent::parseTorrentBytes("d8:announce21:http://127.0.0.1:9/an4:info" + info + "e", meta, err));
    return meta;
}
static std::vector<std::string> shownTexts() {
    std::vector<std::string> texts;
    for (const auto &row : previewText()) texts.push_back(row.original);
    return texts;
}
static bool shows(const std::string &part) {
    for (const auto &text : shownTexts()) if (text.find(part) != std::string::npos) return true;
    return false;
}
// Aperta uma tecla quando um texto aparece na tela; limpa o registro depois.
struct Script {
    std::vector<std::pair<std::string, u64>> steps;
    size_t at = 0, ready = 0;
    std::vector<std::string> seen;
    std::function<void(size_t)> onStep;
    void run() {
        host_input::reset();
        clearPreviewText();
        ready = 0;
        host_input::frames.assign(20000, 0);
        host_input::mutation = [this](size_t position) {
            usleep(1000);
            if (position < ready) { clearPreviewText(); return; } // só vale a tela desenhada depois da tecla
            if (at >= steps.size() || position + 3 >= host_input::frames.size() || !shows(steps[at].first)) return;
            if (onStep) onStep(at);
            seen.push_back(steps[at].first);
            host_input::frames[position + 2] = steps[at].second; // um quadro solto antes: a mesma seta pode repetir
            ready = position + 3;
            ++at;
            clearPreviewText();
        };
    }
    ~Script() {
        host_input::mutation = {};
    }
    bool finished() const {
        if (at == steps.size()) return true;
        fprintf(stderr, "roteiro parou no passo %zu, esperando: %s\nna tela:", at, steps[at].first.c_str());
        for (const auto &text : shownTexts()) fprintf(stderr, " [%s]", text.c_str());
        fprintf(stderr, "\n");
        return false;
    }
};

static void storeLibraryTest() {
    seedStore(40, 30);
    realTime();
    // Sem rede e sem índice: organiza o arquivo do cartão em segundo plano.
    host_input::frames.assign(600, 0);
    assert(storeWaitLibrary() && g_storeIndex.entries.size() == 40 && g_storeCatCounts[0] == 40);
    const auto index = kStore + "/index-PT_BR_catalog.json.json";
    struct stat first{}, second{};
    assert(stat(index.c_str(), &first) == 0 && first.st_size > 0);
    // Outra sessão do app: abre pelo índice salvo, sem regravar nada.
    g_storeIndex = {};
    storeRebuildListSource();
    host_input::frames.assign(600, 0); host_input::position = 0;
    assert(storeWaitLibrary() && g_storeIndex.entries.size() == 40);
    assert(stat(index.c_str(), &second) == 0 && first.st_mtim.tv_nsec == second.st_mtim.tv_nsec && first.st_ino == second.st_ino);

    // Navegação na grade 3×3: direita, baixo (uma linha), R (uma página), B volta.
    // Escolher uma categoria abre o submenu de exibição ("Exibir tudo" ou gênero).
    Script script;
    script.steps = {{"Atualizar catálogo", HidNpadButton_A}, {"Exibição", HidNpadButton_A},
                    {"Página 1/5", HidNpadButton_Right}, {"Página 1/5", HidNpadButton_Down},
                    {"Página 1/5", HidNpadButton_R}, {"Página 2/5", HidNpadButton_A}, {"Loja  /  Detalhes", HidNpadButton_B},
                    {"Página 2/5", HidNpadButton_L}, {"Página 1/5", HidNpadButton_Up}, {"Página 1/5", HidNpadButton_B},
                    {"Atualizar catálogo", HidNpadButton_B}};
    int titles = 0;
    script.onStep = [&](size_t step) {
        if (step == 2) for (const auto &text : shownTexts()) titles += text.find(".5 GB") != std::string::npos;
    };
    script.run();
    storeScreen();
    assert(script.finished() && !g_quit);
    assert(titles >= 9); // nove jogos na primeira página
    assert(!g_storeCovers.empty());
    for (const auto &cell : g_storeCovers) assert(cell.rgba.size() == size_t(cell.w) * size_t(cell.h) * 4);

    // Duas colunas: a prévia abre o jogo direto, X guarda nos favoritos e a seção passa a listar.
    {
        g_storeFavs.clear();
        g_storeSearch = "nada combina com isto"; // filtro antigo não pode esconder a escolha
        Script pick;
        std::string chosen;
        pick.steps = {{"Atualizar catálogo", HidNpadButton_Right}, {"Mais recentes", HidNpadButton_Right}, {"Mais recentes", HidNpadButton_A},
                      {"Exibição", HidNpadButton_A},
                      {"Loja  /  Detalhes", HidNpadButton_X}, {"Loja  /  Detalhes", HidNpadButton_B}, {"Loja  /  Catálogo", HidNpadButton_B},
                      {"Atualizar catálogo", HidNpadButton_B}};
        pick.onStep = [&](size_t step) { if (step == 5) { assert(g_storeFavs.size() == 1); chosen = g_storeFavs[0].title; } };
        pick.run();
        storeScreen();
        assert(pick.finished() && !g_quit && !chosen.empty() && g_storeSearch.empty());
        // Favoritos: um título; desmarcar no detalhe não troca o jogo aberto; depois a lista fica vazia.
        Script fav;
        for (const char* section : {"Explore a biblioteca", "Jogos para Nintendo", "Modificações para", "Adaptações para", "Aplicativos e projetos"})
            fav.steps.push_back({section, HidNpadButton_Down});
        fav.steps.insert(fav.steps.end(), {{"Os títulos que você guardou", HidNpadButton_A}, {"Exibição", HidNpadButton_A},
            {"Favoritos: 1", HidNpadButton_A}, {"Loja  /  Detalhes", HidNpadButton_X}, {"Loja  /  Detalhes", HidNpadButton_B},
            {"Loja  /  Catálogo", HidNpadButton_B}, {"Os títulos que você guardou", HidNpadButton_B}});
        fav.onStep = [&](size_t step) { if (step == 8 || step == 9) assert(shows(chosen)); };
        fav.run();
        storeScreen();
        assert(fav.finished() && !g_quit && g_storeFavs.empty());
        // O detalhe rola até o fim da descrição longa.
        Script scroll;
        scroll.steps = {{"Atualizar catálogo", HidNpadButton_A}, {"Exibição", HidNpadButton_A}, {"Página 1/5", HidNpadButton_A}};
        for (int i = 0; i < 5; ++i) scroll.steps.push_back({"Loja  /  Detalhes", HidNpadButton_Down});
        scroll.steps.insert(scroll.steps.end(), {{"FIM-DO-TEXTO", HidNpadButton_B}, {"Página 1/5", HidNpadButton_B}, {"Atualizar catálogo", HidNpadButton_B}});
        scroll.run();
        storeScreen();
        assert(scroll.finished() && !g_quit);
        // Downloads em duas colunas: fila vazia explica o que fazer.
        Script downloads;
        for (const char* section : {"Explore a biblioteca", "Personalize", "Verifique se há"})
            downloads.steps.push_back({section, HidNpadButton_Up});
        downloads.steps.insert(downloads.steps.end(), {{"Receba links", HidNpadButton_A}, {"O Switch mostra um", HidNpadButton_Down},
            {"Um arquivo .torrent", HidNpadButton_Down}, {"A fila está vazia", HidNpadButton_A}, {"Marque jogos e use", HidNpadButton_B},
            {"Receba links", HidNpadButton_B}});
        downloads.run();
        storeScreen();
        assert(downloads.finished() && !g_quit);
        // Item 4: com busca ativa, "Limpar busca" aparece na tela inicial da
        // loja e zera o termo (catálogo completo de volta).
        g_storeSearch = "aventura";
        Script search;
        search.steps = {{"Explore a biblioteca", HidNpadButton_Down}, {"Jogos para Nintendo", HidNpadButton_Down},
                        {"Modificações para", HidNpadButton_Down}, {"Adaptações para", HidNpadButton_Down},
                        {"Aplicativos e projetos", HidNpadButton_Down}, {"Os títulos que você guardou", HidNpadButton_Down},
                        {"Limpar busca", HidNpadButton_A}, {"Receba links", HidNpadButton_B}};
        search.run();
        storeScreen();
        assert(search.finished() && !g_quit && g_storeSearch.empty());
    }

    // Atualizar sem internet: a tela responde, a biblioteca fica, o motivo aparece.
    Script offline;
    offline.steps = {{"Atualizar catálogo", HidNpadButton_Up}, {"Personalize", HidNpadButton_Up}, {"Verifique se há", HidNpadButton_A}};
    offline.run();
    sfm::store::LibraryOptions options;
    options.cacheDir = kStore;
    options.mirrors = {"http://127.0.0.1:9/"};
    assert(g_library.start(options, true));
    for (int i = 0; i < 3000 && g_library.snapshot().running; ++i) usleep(1000);
    storePoll();
    assert(g_storeNews == "Sem resposta da internet" && !g_storeError.empty() && g_storeIndex.entries.size() == 40);
}

// Regra do usuário: nenhum erro de download fecha o app.
static void torrentScreenTest() {
    assert(system("mkdir -p sdmc:/fixtures/baixados") == 0);
    panes[0].path = "sdmc:/fixtures/baixados"; panes[0].reload();
    g_free = 1ull << 40; g_total = 1ull << 41;
    const std::string content(50000, 'z');
    const auto meta = screenTorrent("Jogo de Teste.nsp", content);
    const std::string saved = "sdmc:/fixtures/baixados/Jogo de Teste.nsp";
    int mode = 0, attempts = 0; // 0 = ninguém, 1 = peer bom, 2 = peer que nunca responde
    g_torrentTestHook = [&](sfm::net::torrent::Options &o) {
        ++attempts;
        o.announceRounds = 1;
        o.announceRetryMs = 10;
        o.announceFn = [&](const sfm::net::torrent::MetaInfo &) {
            return mode ? std::vector<sfm::net::torrent::Peer>{{"10.0.0.1", 6881}} : std::vector<sfm::net::torrent::Peer>{};
        };
        o.peerFactory = [&](const std::string &, unsigned, int, std::string &) -> std::unique_ptr<sfm::net::torrent::PeerConn> {
            auto peer = std::make_unique<ScreenSeeder>();
            peer->content = content;
            for (size_t i = 0; i < 40; i += 2) peer->hash += char(std::stoi(meta.infoHashHex.substr(i, 2), nullptr, 16));
            if (mode == 2) peer->greeted = true;
            return peer;
        };
    };
    // Sem ninguém: mostra o motivo com código e volta quando a pessoa quiser.
    {
        Script script;
        script.steps = {{"Código TOR-", HidNpadButton_A}, {"Código TOR-", HidNpadButton_B}};
        script.run();
        assert(!downloadTorrentMeta(meta, "Jogo de Teste") && attempts == 2 && !g_quit && script.at == 2);
        assert(!sfm::storage::pathExists("sdmc:/fixtures/baixados/Jogo de Teste"));
    }
    // Falha, a pessoa tenta de novo e funciona; a loja oferece instalar e o nome ganha a extensão.
    {
        Script script;
        script.steps = {{"Código TOR-", HidNpadButton_A}, {"Download concluído", HidNpadButton_B}};
        script.onStep = [&](size_t step) { if (step == 0) mode = 1; else assert(shows("Instalar agora") && shows("Deixar no cartão")); };
        script.run();
        assert(downloadTorrentMeta(meta, "Jogo de Teste") && script.at == 2 && !g_quit);
        std::ifstream file(saved, std::ios::binary);
        assert(std::string(std::istreambuf_iterator<char>(file), {}) == content);
    }
    // Erro na instalação em seguida: mensagem na tela e retorno normal.
    {
        remove(saved.c_str());
        Script script;
        script.steps = {{"Download concluído", HidNpadButton_A}, {"Instalar jogo", HidNpadButton_A}, {"Instalação com avisos", HidNpadButton_A}};
        script.run();
        assert(downloadTorrentMeta(meta, "Jogo de Teste") && script.at == 3 && !g_quit);
        remove(saved.c_str());
    }
    // Cancelar no meio: pergunta, encerra e não deixa resto no cartão.
    {
        mode = 2;
        Script script;
        script.steps = {{"Conectar", HidNpadButton_B}, {"Parar agora?", HidNpadButton_Down}, {"Parar agora?", HidNpadButton_A}};
        script.run();
        assert(!downloadTorrentMeta(meta, "Jogo de Teste") && !g_quit && g_cancel);
        g_cancel = false;
        assert(!sfm::storage::pathExists("sdmc:/fixtures/baixados/Jogo de Teste"));
    }
    // Fechar o app durante o download termina a thread e sai.
    {
        host_input::reset();
        host_input::frames.assign(50, 0);
        realTime(500);
        assert(!downloadTorrentMeta(meta, "Jogo de Teste") && g_quit);
        g_quit = false; g_cancel = false;
    }
    // Pausar com X durante o download: o item fica na fila como pausado, a
    // fila é gravada no cartão e retomar continua com o MESMO item.
    {
        storeEnsureLoaded(); // cria a pasta da loja no cartão
        mode = 2;            // peer que nunca responde: dá tempo de apertar X
        Script pause;
        pause.steps = {{"Conectar", HidNpadButton_X}, {"está pausado", HidNpadButton_A}};
        pause.run();
        assert(!downloadTorrentMeta(meta, "Jogo Pausável", true,
                                    "magnet:?xt=urn:btih:0123456789abcdef0123456789abcdef01234567") && !g_quit);
        const sfm::store::DlItem* paused = nullptr;
        for (const auto& item : g_storeDl.items())
            if (item.name == "Jogo Pausável") paused = &item;
        assert(paused && paused->state == sfm::store::DlState::Paused);
        const std::string pausedId = paused->id;
        assert(sfm::storage::pathExists(storeDlQueuePath()));
        // Retomar reaproveita o mesmo item; peer bom conclui o download.
        mode = 1;
        Script resume;
        resume.steps = {{"Download concluído", HidNpadButton_B}};
        resume.run();
        assert(downloadTorrentMeta(meta, "Jogo Pausável", false,
                                   "magnet:?xt=urn:btih:0123456789abcdef0123456789abcdef01234567", pausedId) && !g_quit);
        bool done = false;
        for (const auto& item : g_storeDl.items())
            if (item.id == pausedId) { done = item.state == sfm::store::DlState::Done; }
        assert(done);
        // A fila sobrevive a reiniciar o app: salvar + recarregar preserva o item.
        std::string err;
        assert(g_storeDl.save("/tmp/sfm-frontend-dlq.txt", err));
        sfm::store::DownloadQueue reloaded;
        assert(reloaded.load("/tmp/sfm-frontend-dlq.txt", err));
        bool kept = false;
        for (const auto& item : reloaded.items()) if (item.id == pausedId) kept = true;
        assert(kept);
        std::remove("/tmp/sfm-frontend-dlq.txt");
    }
    host_input::mutation = {};
    g_torrentTestHook = {};
    assert(system("rm -rf sdmc:/fixtures/baixados") == 0);
}

// Botão B em "Meus arquivos": sobe uma pasta; no nível mais alto (raiz do
// cartão e topo do Drive) volta para a tela Início, igual aos outros menus.
static void fileBackRootTest() {
    assert(system("mkdir -p sdmc:/fixtures/b-root") == 0);
    panes[0].path = "sdmc:/fixtures/b-root";
    panes[0].reload();
    // B em pasta não raiz: sobe um nível (comportamento existente).
    goUp();
    assert(panes[0].path == "sdmc:/fixtures");
    // B na raiz do cartão: vai ao Início; − volta de lá sem fechar o app.
    panes[0].path = "sdmc:/";
    panes[0].reload();
    host_input::reset();
    host_input::frames.assign(300, 0);
    host_input::frames[10] = HidNpadButton_Minus;
    goUp();
    assert(panes[0].path == "sdmc:/" && !g_quit);
    // Painel do Drive no topo (sem histórico): B também vai ao Início.
    panes[0].drive = true;
    panes[0].dstack.clear();
    host_input::reset();
    host_input::frames.assign(300, 0);
    host_input::frames[10] = HidNpadButton_Minus;
    goUp();
    assert(!g_quit);
    panes[0].drive = false;
    assert(system("rm -rf sdmc:/fixtures/b-root") == 0);
}

// "Jogos instalados" no estilo da Loja: desinstalação completa e granular
// (tudo, uma DLC, a atualização), cada uma com confirmação mostrando o que
// será removido. Stubs de host registram as chamadas em uninstallCalls.
static void installedGamesTest() {
    sfm::games::uninstallCalls.clear();
    Script all;
    all.steps = {
        // Desinstalar tudo (jogo + atualização + DLCs), com confirmação.
        {"Jogo Exemplo", HidNpadButton_A},
        {"Jogo instalado", HidNpadButton_Down},
        {"Desinstalar tudo", HidNpadButton_A},
        {"Desinstalar tudo", HidNpadButton_Down},
        {"Desinstalar", HidNpadButton_A},
        {"Jogo desinstalado", HidNpadButton_A},
        // Desinstalar UMA DLC específica.
        {"Jogo Exemplo", HidNpadButton_A},
        {"Jogo instalado", HidNpadButton_Down},
        {"Desinstalar tudo", HidNpadButton_Down},
        {"Desinstalar uma DLC", HidNpadButton_A},
        {"DLC ", HidNpadButton_Down},
        {"DLC ", HidNpadButton_A},
        {"Desinstalar DLC", HidNpadButton_Down},
        {"Desinstalar", HidNpadButton_A},
        {"DLC desinstalada", HidNpadButton_A},
        // Desinstalar UMA atualização específica.
        {"Jogo Exemplo", HidNpadButton_A},
        {"Jogo instalado", HidNpadButton_Down},
        {"Desinstalar tudo", HidNpadButton_Down},
        {"Desinstalar uma DLC", HidNpadButton_Down},
        {"Desinstalar atualização", HidNpadButton_A},
        {"Desinstalar atualização", HidNpadButton_Down},
        {"Desinstalar", HidNpadButton_A},
        {"Atualização desinstalada", HidNpadButton_A},
        // Sai do painel (B no título).
        {"Jogos instalados", HidNpadButton_B}};
    all.run();
    installedGamesMenu();
    assert(all.finished() && !g_quit);
    assert(sfm::games::uninstallCalls.size() == 3);
    assert(sfm::games::uninstallCalls[0].rfind("game:", 0) == 0);
    assert(sfm::games::uninstallCalls[1].rfind("dlc:", 0) == 0);
    assert(sfm::games::uninstallCalls[2].rfind("update:", 0) == 0);
}

// O Sair é um botão pequeno no rodapé do Início (não é cartão): um toque
// fecha na hora, sem pergunta; no controle, baixo depois da última linha e A.
static void homeSairTest() {
    auto run = [](std::vector<std::pair<int, u64>> keys, std::vector<host_input::Touch> touches) {
        g_quit = false;
        host_input::reset();
        host_input::frames.assign(300, 0);
        for (const auto& k : keys) host_input::frames[size_t(k.first)] = k.second;
        host_input::touches = std::move(touches);
        clearPreviewText();
        homeScreen();
        const bool quit = g_quit;
        g_quit = false;
        host_input::reset();
        // Nenhum diálogo no caminho: a saída não pede confirmação.
        for (const auto& row : previewText()) assert(row.original != "Sair do aplicativo?");
        // Fora da grade: o rótulo só existe no rodapé, menor que os cartões.
        for (const auto& row : previewText())
            if (row.original == "Sair") assert(row.y >= 640);
        return quit;
    };
    const int ex = kHomeExit.x + kHomeExit.w / 2, ey = kHomeExit.y + kHomeExit.h / 2;
    assert(run({}, {{true, ex, ey}, {false, ex, ey}}));
    // Mesma fileira do cafezinho e da Ajuda, sem encostar neles.
    assert(kHomeExit.y == kCoffee.y && kHomeExit.h == kCoffee.h && kHomeExit.y == kScreenHelp.y);
    assert(kHomeExit.x + kHomeExit.w < kCoffee.x && kHomeExit.w < 130);
    // 1ª → 3ª linha (dois passos), rodapé (terceiro), A.
    const u64 down = HidNpadButton_Down, up = HidNpadButton_Up, a = HidNpadButton_A;
    assert(run({{10, down}, {30, down}, {50, down}, {70, down}, {90, a}}, {}));
    // Subir do rodapé devolve o foco aos cartões: − sai da tela sem fechar o app.
    assert(!run({{10, down}, {30, down}, {50, down}, {70, up}, {90, HidNpadButton_Minus}}, {}));
}

// Luz do botão HOME: opção desligada por padrão, liga só em tela de espera,
// apaga no quadro seguinte, e pulsa na saída pelo botão Sair.
static void homeLightTest() {
    using home_led::host;
    g_quit = false;
    sfm::paths::storageReady = true;
    remove(cfgFile("luz-home.txt").c_str());
    loadHomeLight();
    assert(!g_homeLight);
    drawSplash("Preparando o aplicativo"); present();
    showBusy({"Saves", "Lendo os saves do console...", ""});
    assert(host.started == 0); // desligada: nenhuma tela de espera acende

    assert(saveLines("luz-home.txt", {"sim"}));
    loadHomeLight();
    assert(g_homeLight);
    drawSplash("Preparando o aplicativo"); present(); present();
    assert(host.started == 1 && host.stopped == 1); // espera acende, tela comum apaga
    showBusy({"Saves", "Lendo os saves do console...", ""});
    showBusy({"Saves", "Lendo os saves do console...", "2"});
    assert(host.started == 2 && host.stopped == 1); // esperas seguidas: um pulso só
    drawMain(); present();
    assert(host.stopped == 2);
    StateView view; view.title = "Abrindo"; drawStateScreen(view); present();
    view.kind = StateKind::Empty; drawStateScreen(view); present();
    assert(host.started == 3 && host.stopped == 3);

    // Saída pelo botão, com a opção desligada: pulsa e fica até main() apagar.
    g_homeLight = false;
    const int ex = kHomeExit.x + kHomeExit.w / 2, ey = kHomeExit.y + kHomeExit.h / 2;
    host_input::reset();
    host_input::frames.assign(50, 0);
    host_input::touches = {{true, unsigned(ex), unsigned(ey)}, {false, unsigned(ex), unsigned(ey)}};
    homeScreen();
    assert(g_quit && host.started == 4 && host.stopped == 3);
    present();
    assert(host.stopped == 3);
    home_led::off();
    home_led::off(); // repetir não faz nada
    assert(host.stopped == 4);

    // Sem LED no aparelho: falha uma vez, sem insistir e sem afetar o resto.
    g_quit = false; g_homeLight = true; host.available = false;
    drawSplash("Preparando o aplicativo"); present();
    host.available = true;
    drawSplash("Preparando o aplicativo"); present();
    assert(host.started == 4 && !home_led::pulse());
    g_homeLight = false;
}

static void storeShots(const std::string &out) {
    auto shot = [&](const std::string &name) { snapshot(out + "/" + name + ".ppm"); };
    g_free = 10ULL * 1024 * 1024 * 1024; g_total = 63864569856ULL;
    g_singlePane = true;
    StateView view;
    view.header = "Loja de jogos"; view.place = "Biblioteca";
    view.title = "Preparando a loja";
    view.text = "Na primeira vez o catálogo é baixado e organizado. Depois ele abre direto do cartão.";
    view.detail = "Baixando o catálogo de jogos"; view.done = 9; view.total = 22;
    view.keys = {{"B", "Voltar"}};
    drawStateScreen(view); shot("30-loja-preparando");
    view.title = "Abrindo a loja"; view.text = "Só um instante."; view.detail = "Lendo a biblioteca salva no cartão"; view.total = 0;
    drawStateScreen(view); shot("31-loja-abrindo");
    view.kind = StateKind::Error; view.title = "Não foi possível abrir a loja";
    view.text = "Confira o Wi-Fi do Switch e tente de novo."; view.detail = "loja: HTTP 429 em https://gitlab.com/…/manifest.json";
    view.keys = {{"A", "Tentar de novo"}, {"B", "Voltar"}};
    drawStateScreen(view); shot("32-loja-erro");
    seedStore(40, 40);
    host_input::frames.assign(600, 0); realTime();
    assert(storeWaitLibrary());
    Script script;
    storeToggleFav(g_storeListGames[7].id, g_storeListGames[7].title);
    const std::vector<std::pair<const char*, std::pair<const char*, u64>>> tour = {
        {"33-loja-secoes", {"Atualizar catálogo", HidNpadButton_Right}}, {"33b-loja-previa", {"Mais recentes", HidNpadButton_Left}},
        {"", {"Mais recentes", HidNpadButton_A}}, {"34-loja-grade", {"Página 1/5", HidNpadButton_Right}}, {"", {"Página 1/5", HidNpadButton_A}},
        {"35-loja-detalhe", {"Loja  /  Detalhes", HidNpadButton_Down}}, {"", {"Loja  /  Detalhes", HidNpadButton_Down}},
        {"", {"Loja  /  Detalhes", HidNpadButton_Down}}, {"35b-loja-detalhe-rolado", {"Loja  /  Detalhes", HidNpadButton_B}},
        {"", {"Página 1/5", HidNpadButton_Plus}}, {"37-loja-filtros", {"Limpar filtros", HidNpadButton_B}},
        {"", {"Página 1/5", HidNpadButton_X}}, {"36-loja-vazio", {"Nenhum jogo encontrado", HidNpadButton_B}},
        {"", {"Atualizar catálogo", HidNpadButton_Up}}, {"", {"Personalize", HidNpadButton_Up}},
        {"38-loja-atualizar", {"Verifique se há", HidNpadButton_Up}}, {"39-loja-downloads", {"Receba links", HidNpadButton_A}},
        {"39b-downloads-servidor", {"O Switch mostra um", HidNpadButton_Down}}, {"", {"Um arquivo .torrent", HidNpadButton_Down}},
        {"39c-downloads-fila", {"A fila está vazia", HidNpadButton_A}}, {"39d-fila-vazia", {"Marque jogos e use", HidNpadButton_B}},
        {"", {"Receba links", HidNpadButton_B}}};
    script.steps.clear();
    for (const auto& step : tour) script.steps.push_back(step.second);
    script.onStep = [&](size_t step) { if (*tour[step].first) shot(tour[step].first); };
    script.run();
    host_input::text = "jogo que não existe"; // run() zera a entrada
    // Espera as capas antes de cada captura.
    auto base = host_input::mutation;
    host_input::mutation = [&, base](size_t position) {
        static size_t waited = 0, last = 99;
        if (script.at != last) { last = script.at; waited = 0; }
        if (++waited < 120) { usleep(1000); return; }
        base(position);
    };
    storeScreen();
    assert(script.finished() && !g_quit);
    host_input::mutation = {};
    // Tema claro e outros idiomas: as mesmas telas, sem texto cortado nem cor presa ao escuro.
    const auto lang = sfm::i18n::chosen();
    applyTheme(1);
    for (const bool english : {true, false}) {
        sfm::i18n::set(english ? sfm::i18n::Lang::En : sfm::i18n::Lang::Es);
        const std::string prefix = english ? "47-claro-en-" : "48-claro-es-";
        g_storeSearch.clear();
        assert(system(("cp '" + kStore + "/PT_BR_catalog.json' '" + kStore + (english ? "/EN_catalog.json'" : "/ES_catalog.json'")).c_str()) == 0);
        Script light;
        light.steps = {{"Mais recentes", HidNpadButton_Right}, {"Mais recentes", HidNpadButton_A}, {"Descrição", HidNpadButton_B},
                       {english ? "Page" : "Página", HidNpadButton_B}, {"Mais recentes", HidNpadButton_B}};
        light.onStep = [&](size_t step) { const char* names[] = {"secoes", "", "detalhe", "grade", ""}; if (*names[step]) shot(prefix + names[step]); };
        light.run();
        auto next = host_input::mutation;
        size_t waited = 0, last = 99;
        host_input::mutation = [&, next](size_t position) {
            if (light.at != last) { last = light.at; waited = 0; }
            if (++waited < 80) { usleep(1000); return; }
            next(position);
        };
        storeScreen();
        assert(light.finished() && !g_quit);
    }
    sfm::i18n::set(lang);
    applyTheme(0);
    // Downloads: conectando, baixando, verificando e instalando.
    sfm::net::torrent::Status status;
    g_pName = "Corrida Estelar Deluxe"; g_pTitle = "Torrente"; g_pCountFiles = false;
    g_pDone = 0; g_pTotal = 0; g_pStartMs = progressNowMs();
    TransferScope scope(Icon::Torrent);
    using sfm::net::torrent::Phase;
    showTorrentStatus(status); drawProgressOverlay(); shot("40-download-conectando");
    if (const auto *art = storeCell("1014", Shelf::detailWidth, Shelf::detailHeight)) g_transferArt = *art;
    status.phase = Phase::Downloading; status.totalBytes = 6ull << 30; status.peersConnected = 9; status.peersSeen = 47;
    status.seedsConnected = 6; status.seedsTracker = 31; status.speedBps = 7.4e6; status.etaSeconds = 512;
    for (int i = 0; i < 40; ++i) {
        status.doneBytes = (1ull << 31) + uint64_t(i) * (3000000 + (i * 7919) % 1500000);
        g_pStartMs = 1; g_pDone = status.doneBytes;
        showTorrentStatus(status); drawProgressOverlay(); usleep(i < 24 ? 510000 / 4 : 1000);
    }
    shot("41-download-baixando");
    status.phase = Phase::Verifying; status.peersConnected = 0;
    showTorrentStatus(status); drawProgressOverlay(); shot("42-download-verificando");
    g_transferArt = {};
    g_transfer = {}; g_transfer.active = true; g_transfer.icon = Icon::Install; g_transfer.step = TransferStep::Install;
    g_transfer.stage = "Instalando"; g_transfer.note = "Destino: cartão microSD"; g_phoneItem = 2; g_phoneTotal = 5;
    g_pName = "Corrida Estelar Deluxe [0100ABCD][v0].nsz"; g_pDone = 3ull << 30; g_pTotal = 6ull << 30;
    drawProgressOverlay(); shot("43-instalando");
    g_phoneItem = g_phoneTotal = 0;
    auto result = [&](StateKind kind, const char *title, const char *text, std::vector<std::pair<std::string, std::string>> keys,
                      const char *detail, const char *name) {
        host_input::reset(); host_input::frames = {0, 0};
        resultScreen(kind, title, text, std::move(keys), detail); g_quit = false; shot(name);
    };
    result(StateKind::Error, "O download não terminou", "Nenhum computador com este arquivo respondeu. Tente mais tarde.\n"
           "Já baixado: 1.20 GB. Tentar de novo continua daí; voltar apaga essa parte.",
           {{"A", "Tentar de novo"}, {"B", "Voltar"}}, "Código TOR-05", "44-download-erro");
    result(StateKind::Done, "Download concluído", "\"Corrida Estelar Deluxe\"\nSalvo em: microSD › Jogos",
           {{"A", "Instalar agora"}, {"B", "Deixar no cartão"}}, "", "45-download-concluido");
    g_transfer = {};
    showBusy({"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."}, true);
    shot("46-espera-drive");
}

int main(int argc, char **argv) {
    assert((argc == 2 || argc == 3) && initialize());
    std::string mode = argv[1];
    // Os testes antigos usam as duas listas (L/R, toque à direita); a tela
    // única tem testes próprios (modos "single-...").
    g_singlePane = mode.rfind("single-", 0) == 0;
    seed();
    // Coleta de frases sem tradução: SFM_TEST_LANG=en|es roda as telas no idioma.
    if (const char *lang = getenv("SFM_TEST_LANG")) sfm::i18n::set(sfm::i18n::fromCode(lang));
    if (mode == "shots") {
        // Prints das telas para revisão visual (tools/preview/shots.py).
        const std::string out = argc == 3 ? argv[2] : ".";
        auto shot = [&](const std::string &name) { snapshot(out + "/" + name + ".ppm"); };
        panes[1].path = "sdmc:/fixtures/folder space";
        panes[1].reload();
        // Cartão de exemplo para o indicador de espaço (livre e total).
        g_free = 10ULL * 1024 * 1024 * 1024; g_total = 63864569856ULL;
        g_singlePane = true;  // padrão desde a 0.17.3
        drawMain(); shot("01-principal");
        {
            Dialog d("Cópia concluída", "3 arquivos copiados para a pasta Jogos.", {"OK"}, 0,
                     [](const std::string &v) { return textWidth(fM, v); }, {}, false,
                     inferTone("Cópia concluída", "", 1, false));
            drawMain(); d.draw(); shot("02-mensagem-curta");
        }
        {
            Dialog d("Apagar 2 itens?", "Os arquivos vão para sempre do cartão. Esta ação não pode ser desfeita.",
                     {"Cancelar", "Apagar"}, 0, [](const std::string &v) { return textWidth(fM, v); }, {}, false,
                     inferTone("Apagar 2 itens?", "", 2, true), "Ações › Apagar");
            drawMain(); d.draw(); shot("03-confirmacao");
        }
        {
            Dialog d("Sem rede", "Não foi possível conectar ao Wi-Fi. Confira se o modo avião está desligado e tente de novo.",
                     {"OK"}, 0, [](const std::string &v) { return textWidth(fM, v); }, {}, false,
                     inferTone("Sem rede", "Não foi possível", 1, false));
            drawMain(); d.draw(); shot("04-erro");
        }
        // O Início consome o B e só termina no fim dos quadros (g_quit): cada print recomeça limpo.
        auto frames = [](std::vector<u64> f) { g_quit = false; host_input::reset(); host_input::frames = std::move(f); };
        frames({0, 0, HidNpadButton_B}); homeScreen(); shot("05-inicio");
        frames({0, HidNpadButton_Right, 0, HidNpadButton_Down, 0, 0, HidNpadButton_B}); homeScreen(); shot("06-inicio-selecao");
        frames({0, 0, HidNpadButton_B}); addFilesWizard(); shot("07-adicionar");
        {
            sfm::web::ReceiveStatus st;
            st.address = "http://192.168.0.23:8080";
            st.current = "Zelda Tears of the Kingdom.nsp";
            st.done = 3ull << 30; st.total = 16ull << 30;
            st.received = {"Captura 2026.jpg"};
            frames({0}); phoneWait(st, panes[0].path); shot("08-celular-qr");
        }
        frames({0, HidNpadButton_Down, 0, HidNpadButton_Down, 0, HidNpadButton_Down, 0, HidNpadButton_Down, 0, HidNpadButton_Down, 0, 0, HidNpadButton_B});
        themePicker(); shot("09-tema-previa");
        // Escolher Rubi (7º tema) e salvar com A: aparece a confirmação.
        frames({0, HidNpadButton_Down, 0, HidNpadButton_Down, 0, HidNpadButton_Down, 0, HidNpadButton_Down, 0,
                HidNpadButton_Down, 0, HidNpadButton_Down, 0, HidNpadButton_A, 0, 0, HidNpadButton_A});
        themePicker(); shot("17-tema-aplicado");
        applyTheme(0); saveLines("tema.txt", {sfm::ui::kThemes[0].name}); g_hint.clear();
        drawMain(); drawDonation(); shot("18-cafezinho");
        frames({0, 0, HidNpadButton_B}); welcomeTour(); shot("10-boas-vindas");
        frames({0, 0, HidNpadButton_B}); settingsMenu(); shot("11-configuracoes");
        applyTheme(1); drawMain(); shot("12-tema-claro"); applyTheme(0);
        sfm::i18n::set(sfm::i18n::Lang::En);
        drawMain(); shot("13-ingles-principal");
        frames({0, 0, HidNpadButton_B}); homeScreen(); shot("14-ingles-inicio");
        sfm::i18n::set(sfm::i18n::Lang::Es);
        frames({0, 0, HidNpadButton_B}); addFilesWizard(); shot("15-espanhol-adicionar");
        sfm::i18n::set(sfm::i18n::Lang::Pt);
        {
            panes[0].drive = true; panes[0].path = "Google Drive:/Jogos";
            panes[0].items.clear();
            for (int i = 0; i < 20; ++i) { Entry e; e.name = "Jogo " + std::to_string(i + 1) + ".nsp"; e.key = e.name; e.size = 1ull << 30; e.sizeKnown = true; panes[0].items.push_back(e); }
            panes[0].cur = 0; panes[0].scroll = 0;
            for (int i = 0; i < 14; ++i) { panes[0].cur++; panes[0].ensureVisible(); }
            drawMain(); shot("16-drive-rolagem");
        }
        {
            panes[0] = {}; panes[0].path = "sdmc:/fixtures"; panes[0].reload();
            panes[1] = {}; panes[1].path = "sdmc:/fixtures/folder space"; panes[1].reload();
            active = 0;
            g_singlePane = false; g_hint.clear();
            drawMain(); shot("19-duas-listas");
            g_singlePane = true;
            for (size_t i = 0; i < panes[0].items.size(); ++i) if (panes[0].items[i].name == "Leia-me.txt") panes[0].cur = int(i);
            panes[0].contextFocused = true;
            clipCopy(false);
            panes[0].path = "sdmc:/fixtures/folder space"; panes[0].cur = 0; panes[0].scroll = 0; panes[0].reload();
            drawMain(); shot("20-pronto-para-colar");
            Dialog d("Ações", panes[0].path,
                     {sfm::i18n::literal(sfm::i18n::trExact("Colar aqui:") + " Leia-me.txt"), "Desistir de copiar ou mover",
                      "Nova pasta", "Ordenar e buscar", "Propriedades da pasta atual", "Ver o que ocupa espaço",
                      "Atualizar lista e tamanhos"}, 0,
                     [](const std::string &v) { return textWidth(fM, v); });
            drawMain(); d.draw(); shot("21-colar-aqui");
        }
        return 0;
    }
    if (mode == "store-library") { storeLibraryTest(); return 0; }
    if (mode == "torrent-screen") { torrentScreenTest(); return 0; }
    if (mode == "file-b-root") { fileBackRootTest(); return 0; }
    if (mode == "installed-games") { installedGamesTest(); return 0; }
    if (mode == "home-sair") { homeSairTest(); return 0; }
    if (mode == "home-light") { homeLightTest(); return 0; }
    if (mode == "store-shots") { storeShots(argc == 3 ? argv[2] : "."); return 0; }
    if (mode == "scroll-visible") {
        // O destaque precisa estar dentro da área visível em qualquer posição,
        // no microSD e no Drive (faixa de aviso ocupa uma linha).
        for (bool drive : {false, true}) {
            Pane &p = panes[0];
            p = {};
            p.drive = drive;
            for (int i = 0; i < 30; ++i) { Entry e; e.name = "f" + std::to_string(i); e.key = e.name; p.items.push_back(e); }
            const int clipBottom = LIST_TOP + ROWS * ROW_H + 6;
            for (int step = 0; step < 29; ++step) {
                ++p.cur; p.ensureVisible();
                const int rowTop = p.listTop() + (p.cur - p.scroll) * ROW_H;
                assert(rowTop >= p.listTop() && rowTop + ROW_H - 2 <= clipBottom);
            }
            for (int step = 0; step < 29; ++step) {
                --p.cur; p.ensureVisible();
                const int rowTop = p.listTop() + (p.cur - p.scroll) * ROW_H;
                assert(rowTop >= p.listTop() && rowTop + ROW_H - 2 <= clipBottom);
            }
        }
        return 0;
    }
    if(mode=="index59-ui") {
        clearPreviewText();drawSplash("Localizando itens",7,0,20,9);
        bool elapsed=false,tip=false;for(auto&r:previewText()){assert(r.original.find('%')==std::string::npos);elapsed|=r.original.find("Tempo decorrido: 0:09")!=std::string::npos;tip|=r.original.find("Selecionar tudo")!=std::string::npos;}assert(elapsed&&tip);
        clearPreviewText();drawSplash("Atualizando tamanhos e datas",3,4,20,17);bool percent=false;for(auto&r:previewText())percent|=r.original.find("75%")!=std::string::npos;assert(percent);
        const std::string cache=panes[0].path+"/.index59";assert(!mkdir(cache.c_str(),0700));g_index.configure(panes[0].path,cache);while(g_index.pending())g_index.step(8);
        TreeInfo info;assert(calcTree(panes[0].path,info,0)&&info.indexed&&info.bytes==1020&&info.contentModified>0);Entry folder;folder.name=panes[0].path;folder.dir=true;auto text=propsText({folder},info,panes[0].path);assert(text.find("Última alteração de conteúdo (calculada)")!=std::string::npos&&text.find("Última conferência")!=std::string::npos);
        g_index.invalidate(panes[0].path);auto observed=g_index.discovered();{OperationScope operation;pump();assert(g_index.discovered()==observed);}pump();assert(g_index.discovered()>observed);
        while(g_index.pending())g_index.step(8);
        panes[0].marks={"Beta.bin"};host_input::reset();host_input::frames.assign(200,0);bool protectedCopy=false;
        host_input::mutation=[&](size_t){if(g_operationDepth){assert(g_index.discovered()==1);protectedCopy=true;}};
        doCopyMove(false);host_input::mutation={};assert(protectedCopy&&pathExists("sdmc:/Beta.bin")&&pathExists("sdmc:/fixtures/Beta.bin"));
        while(g_index.pending())g_index.step(8);sfm::storage::PersistentIndex::Record after;assert(g_index.lookup(panes[0].path,after)&&after.size.bytes==1020);

    } else if(mode=="cache58-operations") {
        const std::string root="sdmc:/fixtures/cache58",source=root+"/source",destination=root+"/destination";
        assert(mkdir(root.c_str(),0777)==0&&mkdir(source.c_str(),0777)==0&&mkdir(destination.c_str(),0777)==0);
        std::ofstream(source+"/data.bin",std::ios::binary)<<"1234567";
        panes[0].path=source;panes[1].path=destination;assert(panes[0].reload()&&panes[1].reload());
        auto check=[&](uint64_t expected){auto cold=g_treeIndex.get(root);assert(cold.state==sfm::storage::TreeState::Valid&&!cold.cached&&cold.bytes==expected);assert(g_treeIndex.get(root).cached);};
        auto input=[](){host_input::reset();host_input::frames.assign(200,0);};
        check(7);
        panes[0].marks={"data.bin"};input();doCopyMove(false);check(14);
        assert(pathExists(source+"/data.bin")&&pathExists(destination+"/data.bin"));
        active=1;panes[1].marks={"data.bin"};input();host_input::text="renamed.bin";doRename();check(14);
        assert(pathExists(destination+"/renamed.bin")&&!pathExists(destination+"/data.bin"));
        active=0;panes[0].marks={"data.bin"};input();doCopyMove(true);check(14);
        assert(!pathExists(source+"/data.bin")&&pathExists(destination+"/data.bin"));
        active=1;panes[1].marks={"renamed.bin"};host_input::reset();host_input::tap(HidNpadButton_Down);host_input::tap(HidNpadButton_A);host_input::frames.insert(host_input::frames.end(),200,0);doDelete();check(7);
        assert(!pathExists(destination+"/renamed.bin")&&pathExists(destination+"/data.bin"));
        panes[1].marks={"data.bin"};input();doCompressZip(0);
        struct stat compressed{};assert(stat((destination+"/data.zip").c_str(),&compressed)==0);const uint64_t packed=uint64_t(compressed.st_size);check(7+packed);
        input();assert(doExtractZip(destination+"/data.zip",source));check(14+packed);
        assert(pathExists(source+"/data/data.bin"));
        // Simulação de DBI: alteração externa real, seguida da ação manual X.
        std::ofstream(destination+"/data.bin",std::ios::binary|std::ios::app)<<"external";
        assert(g_treeIndex.get(root).cached);host_input::reset();for(int n=0;n<4;++n)host_input::tap(HidNpadButton_Down);host_input::tap(HidNpadButton_A);host_input::frames.insert(host_input::frames.end(),200,0);actionsMenu();check(22+packed);
        input();host_input::frames[0]=HidNpadButton_B;wifiMenu();check(22+packed);assert(!wifi::running());
        dispatch(nav::Action::Pane);assert(g_treeIndex.get(root).cached);
    } else if(mode=="x58-changed") {
        panes[0].contextFocused=true;panes[0].marks={"Beta.bin"};
        host_input::reset();for(int n=0;n<6;++n)host_input::tap(HidNpadButton_Down); // Excluir, último das ações do item
        host_input::tap(HidNpadButton_A);host_input::frames.insert(host_input::frames.end(),60,0);host_input::tap(HidNpadButton_A);
        host_input::mutation=[](size_t frame){if(frame==3)panes[0].marks={"zebra.txt"};};
        clearPreviewText();actionsMenu();host_input::mutation={};
        assert(pathExists("sdmc:/fixtures/Beta.bin")&&pathExists("sdmc:/fixtures/zebra.txt"));
        bool noticed=false;for(const auto&r:previewText())if(r.original=="Seleção alterada")noticed=true;assert(noticed);
    } else if(mode=="size58-real") {
        auto &p=panes[0];p.path="sdmc:/fixtures/tree58";p.reload();
        sort57Menu(1,true);
        assert(sort57Names(p)==std::vector<std::string>({"beta","Zulu","alpha","empty"}));
        host_input::reset();host_input::frames.assign(10000,0);
        for(const auto&e:p.items){TreeInfo t;assert(calcTree(join(p.path,e.name),t,0));assert(t.bytes==e.size&&e.sizeKnown&&t.cached);}
        sort57Menu(1,false);
        assert(sort57Names(p)==std::vector<std::string>({"empty","alpha","Zulu","beta"}));
        host_input::reset();host_input::frames.assign(10000,0);
        g_treeIndex.get(p.path);host_input::text="nova58";doMkdir();
        assert(!g_treeIndex.get(p.path).cached);
    } else if (mode.rfind("x58-",0)==0) {
        panes[0].marks.clear();panes[0].contextFocused=false;
        if(mode=="x58-focused"||mode=="x58-marked"||mode=="x58-multi")panes[0].contextFocused=true;
        if(mode=="x58-marked")panes[0].marks={"Beta.bin"};
        if(mode=="x58-multi")panes[0].marks={"Beta.bin","zebra.txt"};
        if(mode=="x58-drive")panes[0].drive=true;
        const auto savedMarks=panes[0].marks;
        if(mode=="x58-refresh")g_treeIndex.get(panes[0].path);

        if(mode=="x58-empty"||mode=="x58-props")panes[0].items.clear();
        host_input::reset();
        if(mode=="x58-create"){host_input::text="nova58";host_input::tap(HidNpadButton_A);}
        else if(mode=="x58-props"||mode=="x58-cancel") {host_input::tap(HidNpadButton_Down);host_input::tap(HidNpadButton_Down);host_input::tap(HidNpadButton_A);if(mode=="x58-cancel")host_input::frames.back()=HidNpadButton_B;host_input::frames.insert(host_input::frames.end(),120,0);host_input::tap(HidNpadButton_A);}
        else if(mode=="x58-refresh"){for(int i=0;i<4;++i)host_input::tap(HidNpadButton_Down);host_input::tap(HidNpadButton_A);host_input::frames.insert(host_input::frames.end(),120,0);}
        else if(mode=="x58-select"){for(int i=0;i<5;++i)host_input::tap(HidNpadButton_Down);host_input::tap(HidNpadButton_A);}
        else if(mode=="x58-sort"){host_input::tap(HidNpadButton_Down);host_input::tap(HidNpadButton_A);host_input::tap(HidNpadButton_Down);host_input::tap(HidNpadButton_A);host_input::frames.insert(host_input::frames.end(),120,0);host_input::tap(HidNpadButton_B);}
        else if(mode=="x58-analyze"){for(int i=0;i<3;++i)host_input::tap(HidNpadButton_Down);host_input::tap(HidNpadButton_A);host_input::frames.insert(host_input::frames.end(),120,0);host_input::tap(HidNpadButton_B);}
        else host_input::tap(HidNpadButton_B);
        clearPreviewText();actionsMenu();
        assert(!g_quit);
        if(mode=="x58-select")assert(panes[0].marks.size()==panes[0].items.size());else assert(panes[0].marks==savedMarks);
        if(mode=="x58-refresh")assert(!g_treeIndex.get(panes[0].path).cached);
        if(mode=="x58-sort")assert(panes[0].sortMode==1);
        if(mode=="x58-cancel")assert(g_cancel && g_treeIndex.size()==0);
        if(mode=="x58-props"){auto total=g_treeIndex.get(panes[0].path);assert(total.cached&&total.bytes==0&&total.files==0);}
        bool hasFolderAction=false,hasSelectionAction=false;
        for(const auto&r:previewText()){
            if(r.original.find("Nova pasta")!=std::string::npos)hasFolderAction=true;
            if(r.original.find("Propriedades do item / itens marcados")!=std::string::npos)hasSelectionAction=true;
        }
        // Menu X único: com seleção, a 1ª página é do item (a pasta vem
        // depois, paginada); sem seleção, só ações da pasta.
        if(mode=="x58-focused"||mode=="x58-marked"||mode=="x58-multi")assert(hasSelectionAction);
        else assert(hasFolderAction&&!hasSelectionAction);
        if(mode=="x58-create")assert(isDir("sdmc:/fixtures/nova58")&&!isDir("sdmc:/fixtures/folder space/nova58"));
    } else if (mode == "sort57-matrix") {
        assert(argc==3); sort57Matrix(argv[2]);
    } else if (mode == "sort57-scroll") {
        sort57Scroll();
    } else if (mode == "sort57-drive-ties") {
        sort57DriveTies();
    } else if (mode == "zip-root-race") {
        zipRootRace = true;
        host_input::frames.assign(30, 0);
        assert(!doExtractZip("sdmc:/fixtures/entrada.zip", "sdmc:/fixtures"));
        assert(!zipRootRace && pathExists("sdmc:/fixtures/entrada/pessoal.txt"));
        std::ifstream f("sdmc:/fixtures/entrada/pessoal.txt");
        std::string value; f >> value; assert(value == "preservar");
    } else if (mode == "zip-partial-preserve") {
        host_input::frames.assign(30, 0);
        assert(!doExtractZip("sdmc:/fixtures/entrada.zip", "sdmc:/fixtures"));
        assert(pathExists("sdmc:/fixtures/entrada/concluido.txt"));
        assert(!pathExists("sdmc:/fixtures/entrada/corrompido.txt"));
    } else if (mode.rfind("ux21-navigation",0)==0) {
        gd::testDir="legacy";gd::testPort=atoi(argv[2]);
        assert(gd::netInit() && gd::loadSavedLogin());
        host_input::frames.assign(10000,0);
        // Rodada 2: B no topo do Drive volta ao Início. Cada goUp no nível
        // mais alto abre o Início; um − o fecha sem fechar o app.
        auto up = [&] { host_input::tap(HidNpadButton_Minus); goUp(); };
        auto mount = [&] { openFreshDrivePanel(mode=="ux21-navigation-shared"?"shared-root":"root");assert(panes[active].drive); };
        mount();
        auto &pane=panes[active];
        assert(pane.driveRootResolved && pane.dstack.empty());
        const auto root=pane.driveRootId;
        if(mode=="ux21-navigation-empty") {
            assert(pane.items.empty());for(int i=0;i<8;++i)up();assert(pane.drive && pane.dstack.empty());
        } else {
            assert(pane.items[0].id=="folder-A");openCur();assert(pane.dstack.size()==1);
            if(mode=="ux21-navigation-failure" || mode=="ux21-navigation-invalid") {
                const auto before=pane.path;auto items=pane.items;
                host_input::reset();host_input::tap(HidNpadButton_A);
                up();assert(pane.path==before && pane.dstack.size()==1 && pane.items.size()==items.size());
                up();assert(pane.dstack.empty());
            } else {
                openCur();assert(pane.dstack.size()==2);
                up();assert(pane.dstack.size()==1);
                g_cancel=true;gd::setNetworkPump([] {return !g_cancel;});
                up();gd::setNetworkPump({});assert(pane.dstack.empty() && !g_cancel);
            }
            auto count=pane.items.size();for(int i=0;i<8;++i)up();
            assert(pane.driveRootId==root && pane.dstack.empty() && pane.items.size()==count);
            // Outra abertura e outro painel não herdam histórico/âncoras antigas.
            toggleDrive();assert(!pane.drive);mount();up();assert(pane.driveRootId==root);
            active=1;mount();openCur();up();up();assert(panes[1].dstack.empty());
            active=0;assert(panes[0].dstack.empty());
            assert(gd::logout());assert(gd::reconnectSavedLogin());resetDrivePanels();mount();up();
        }
        assert(!g_quit);gd::netExit();
    } else if (mode.rfind("ux21-startup",0)==0 && mode!="ux21-startup-blocked") {
        gd::testDir=CFG_DIR;gd::testPort=atoi(argv[2]);sfm::updates::httpTestPort=gd::testPort;
        host_input::frames.assign(10000,0);clearPreviewText();
        auto bootStarted=std::chrono::steady_clock::now();initializeLocalUi();
        assert(!g_startupBusy && !g_quit && std::chrono::steady_clock::now()-bootStarted<std::chrono::seconds(2));
        assert(!panes[0].drive && !panes[1].drive && pathExists("sdmc:/fixtures/Beta.bin"));
        for(const auto &row:previewText()) {
            assert(row.original!="Verificação da migração");
            assert(row.original.find("Migração concluída com sucesso")==std::string::npos);
            assert(row.original!="Google Drive");
        }
        if(mode=="ux21-startup-slow" || mode=="ux21-startup-cancel") {
            assert(gd::preparation::running());
            host_input::reset();host_input::frames={HidNpadButton_Y};padUpdate(&pad);handleInput();
            assert(!panes[0].marks.empty()); // uso local enquanto a rede está bloqueada no servidor fictício
            if(mode=="ux21-startup-cancel") {
                host_input::reset();host_input::frames={HidNpadButton_B,0};
                assert(!awaitDrivePreparation());assert(!g_quit);
            }
        }
        if(mode!="ux21-startup-slow" && mode!="ux21-startup-cancel") {
            for(int i=0;i<5000 && gd::preparation::running();++i)std::this_thread::sleep_for(std::chrono::milliseconds(1));
            assert(!gd::preparation::running());gd::preparation::finish();
        }
        gd::preparation::stop();pump();
        if(mode=="ux21-startup-first")assert(gd::preparation::state()==gd::preparation::State::NoSavedSession);
        if(mode=="ux21-startup") {
            startDrivePreparation();
            for(int i=0;i<5000 && gd::preparation::running();++i)std::this_thread::sleep_for(std::chrono::milliseconds(1));
            assert(!gd::preparation::running());gd::preparation::finish();
            assert(gd::preparation::state()==gd::preparation::State::Ready && !panes[0].drive);
        }
        assert(!panes[0].drive && !panes[1].drive);
        if(mode=="ux21-startup-offline" || mode=="ux21-startup-expired")assert(gd::preparation::state()==gd::preparation::State::Unavailable);
        if(mode=="ux21-startup-offline") {
            assert(!g_driveNotice.empty());
            assert(gd::reconnectSavedLogin());pump();
            assert(g_driveNotice.empty() && gd::isLoggedIn());
        }
    } else if(mode=="ux21-startup-blocked") {
        sfm::migration::testFault("espaco", EIO);
        host_input::tap(HidNpadButton_A);initializeLocalUi();
        assert(!sfm::paths::storageReady && !g_initNotice.empty() && !gd::preparation::running());
        assert(pathExists("sdmc:/fixtures/Beta.bin") && !panes[0].drive);
        assert(g_migrationState.stage=="espaco" && g_migrationState.code==EIO);
    } else if(mode=="preview-splash") {
        drawSplash("Verificando dados do aplicativo",0,0,30);snapshot(argv[2]);
    } else if (mode == "ux20-no-help-menu") {
        clearPreviewText();host_input::frames={0,HidNpadButton_B,0};globalMenu();
        int choices=0;
        for (const auto &row : previewText()) if (row.y>=80 && row.y<600) {
            assert(row.original != "Ajuda e atalhos");
            if(row.original=="Sair do aplicativo") ++choices;
        }
        assert(choices==1 && !g_quit);
        host_input::reset();clearPreviewText();host_input::frames={0,HidNpadButton_B,0};quickMenu();
        for(const auto &row:previewText()) if(row.y>=80 && row.y<600) assert(row.original!="Ajuda e atalhos");
    } else if (mode == "ux20-wait-cancel" || mode == "ux20-wait-touch") {
        showBusy({"Google Drive","Preparando seus arquivos para exibição","Carregando informações do Google Drive..."});
        assert(g_operationControls.cancel.w == 0);
        host_input::frames={0,0};g_lastUI=0;assert(driveNetworkPump());
        auto cancel=g_operationControls.cancel;assert(cancel.w>0);
        host_input::reset();tp={};
        if(mode=="ux20-wait-touch") {
            host_input::frames={0,0};const unsigned x=unsigned(cancel.x+cancel.w/2),y=unsigned(cancel.y+cancel.h/2);
            host_input::touches={{true,x,y},{false,x,y}};
            assert(driveNetworkPump());assert(!driveNetworkPump());
        } else {host_input::frames={HidNpadButton_B};assert(!driveNetworkPump());}
        assert(g_cancel && !g_quit && !g_dlPaused && !wifi::running());
        assert(panes[0].path=="sdmc:/fixtures" && pathExists("sdmc:/fixtures/Beta.bin"));
    } else if (mode.rfind("ux19-quick-", 0) == 0) {
        assert(argc == 3);
        gd::testPort = std::atoi(argv[2]); gd::testDir = "legacy";
        if (mode == "ux19-quick-retry") { assert(gd::netInit()); assert(!gd::loadSavedLogin()); }
        startDrivePreparation();
        for(int i=0;i<5000 && gd::preparation::running();++i) std::this_thread::sleep_for(std::chrono::milliseconds(1));
        assert(!gd::preparation::running());gd::preparation::finish();gd::setNetworkPump({});
        // − abre o Início; A no 1º cartão ("Meus arquivos") sai do Início
        // (B agora é consumido pelo piso da navegação, ver home-b-floor).
        host_input::frames = {HidNpadButton_Minus, 0, HidNpadButton_A, 0};
        padUpdate(&pad); handleInput();
        const bool expected = mode != "ux19-quick-disabled" && mode != "ux19-quick-failure" && mode != "ux19-quick-storage";
        assert(gd::isLoggedIn() == expected && !g_quit && !g_cancel);
        if (expected) {
            host_input::reset();
            host_input::tap(HidNpadButton_A); // Drive no menu rápido
            host_input::tap(HidNpadButton_A); // abrir painel, sem novo OAuth
            host_input::tap(HidNpadButton_B);
            quickMenu();
            assert(panes[active].drive && gd::isLoggedIn());
            assert(panes[active].items.size() == 1 && panes[active].items[0].name == "pasta fictícia");
            host_input::reset();
            host_input::tap(HidNpadButton_A);
            host_input::tap(HidNpadButton_A); // repetir: não alternar para SD
            host_input::tap(HidNpadButton_B);
            quickMenu();
            assert(panes[active].drive && gd::isLoggedIn());
            if (mode == "ux19-quick-logout") {
                assert(gd::logout());
                host_input::reset();host_input::tap(HidNpadButton_B);quickMenu();
                assert(!gd::isLoggedIn());
                assert(gd::reconnectSavedLogin());
                host_input::reset();host_input::tap(HidNpadButton_B);quickMenu();
                assert(gd::isLoggedIn());
            }
        }
        assert(!g_quit);
        if (mode == "ux19-quick-storage") {
            assert(!gd::sessionStatus().readable);
            host_input::reset();host_input::tap(HidNpadButton_A);host_input::tap(HidNpadButton_A);
            host_input::tap(HidNpadButton_B); // aviso
            host_input::tap(HidNpadButton_B); // conta
            host_input::tap(HidNpadButton_B); // menu rápido
            quickMenu();assert(!gd::isLoggedIn() && !g_quit);
        } else assert(gd::sessionStatus().saved);
        gd::netExit();
    } else if (mode == "ux19-ftp-quick-cancel") {
        host_input::tap(HidNpadButton_Down);host_input::tap(HidNpadButton_A); // FTP no menu rápido
        host_input::tap(HidNpadButton_A); // pedir início
        host_input::tap(HidNpadButton_A); // Cancelar é o padrão
        host_input::tap(HidNpadButton_B);host_input::tap(HidNpadButton_B);
        quickMenu();
        assert(!wifi::running() && !g_quit && !g_cancel && socketInitCalls == 0);
    } else if (mode == "ux19-no-ftp-controls") {
        clearPreviewText();
        g_pTitle = "Cópia local";g_pName = "sdmc:/fixtures/ação";
        beginTransferProgress();
        host_input::frames = {HidNpadButton_Y, 0};
        tickProgress(true);
        assert(!wifi::running() && !g_cancel && !g_quit);
        for (const auto &row : previewText()) assert(row.original.find("FTP") == std::string::npos);
        clearPreviewText();
        showBusy({"Pasta local", "Carregando uma pasta local...", ""});
        for (const auto &row : previewText()) {
            assert(row.original.find("FTP") == std::string::npos);
            assert(row.original.find("Cancelar") == std::string::npos);
        }
    } else if (mode == "ux19-migration-layout") {
        host_input::frames.assign(100,0);
        clearPreviewText();
        auto result = verifyMigration(false);
        assert(result.ready && !result.code && !g_cancel);
        for (const auto &row : previewText()) {
            assert(row.original.find("FTP") == std::string::npos);
            assert(row.original.find("Cancelar") == std::string::npos);
            assert(row.original == row.rendered);
            if (row.y < 100) continue; // cabeçalho da tela, atrás do painel
            assert(row.x >= 120 && row.x + row.width <= 1160);
        }
    } else if (mode == "ux19-busy-pages") {
        const std::string text = std::string(2500,'x') + "\nFINAL DO CAMINHO";
        showBusy({"Conferindo texto", text, ""}, true);
        host_input::frames = {HidNpadButton_Right, 0};
        g_lastUI = 0; assert(driveNetworkPump());
        assert(g_operationPage == 1 && !g_cancel && !wifi::running());
        host_input::reset();tp = {};
        host_input::frames = {0,0};
        const auto next = g_operationControls.next;
        const unsigned nx = unsigned(next.x + next.w / 2), ny = unsigned(next.y + next.h / 2);
        host_input::touches = {{true,nx,ny},{false,nx,ny}};
        g_lastUI = 0; assert(driveNetworkPump());
        g_lastUI = 0; assert(driveNetworkPump());
        assert(g_operationPage == 2 && !g_cancel && !g_quit);
    } else if (mode == "ux19-help-back") {
        clearPreviewText();drawMain();bool visible = false;
        for (const auto &row : previewText())
            if (row.original == "Ajuda") { visible = true;assert(row.px == fS.px && row.y + row.px <= 60); } // botão do topo (0.17)
        assert(visible);
        host_input::tap(HidNpadButton_A); // capítulo
        host_input::tap(HidNpadButton_B); // índice
        host_input::tap(HidNpadButton_B); // sair
        helpMenu();
        assert(host_input::position >= host_input::frames.size() - 1 && !g_quit && !g_cancel);
    } else if (mode == "ux-modal-back-touch") {
        host_input::frames = {0, 0, 0, HidNpadButton_B, 0};
        host_input::touches = {{true, 200, 610}, {false, 200, 610}};
        const auto result = modal("Teste do retorno", "", {"Voltar", "Informações"});
        assert(result == -1 && !g_quit && host_input::position == 2);
    } else if (mode == "ux-transfer-context") {
        const std::string destination = "sdmc:/destino";
        assert(mkdir(destination.c_str(), 0777) == 0);
        panes[1].path = destination;
        panes[0].marks = {"Beta.bin"};
        for (int i = 0; i < 40; ++i)
            host_input::frames.push_back(0);
        doCopyMove(false);
        assert(pathExists(destination + "/Beta.bin") && pathExists("sdmc:/fixtures/Beta.bin"));
        assert(g_transferContext.find("microSD → microSD") != std::string::npos &&
               g_transferContext.find("Origem: sdmc:/fixtures") != std::string::npos &&
               g_transferContext.find("Destino: sdmc:/destino") != std::string::npos);
    } else if (mode == "ux-update-check" || mode == "ux-auto-check") {
        assert(argc == 3);
        sfm::updates::httpTestPort = atoi(argv[2]);
        g_updates.initialize(sfm::paths::kMainNro, SFM_VERSION, SFM_BUILD_ID);
        if (mode == "ux-update-check") {
            host_input::tap(HidNpadButton_A);
            for (int i = 0; i < 40; ++i)
                host_input::frames.push_back(0);
            host_input::tap(HidNpadButton_B);
            host_input::tap(HidNpadButton_B);
            updatesMenu();
        } else {
            std::string error;
            assert(g_updates.check(true, error));
            g_autoAttempt = g_updates.status().attempt;
        }
        for (int i = 0; i < 2000 && g_updates.status().busy; ++i)
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        auto status = g_updates.status();
        assert(status.attempt == 1 && status.outcome == sfm::updates::Outcome::Current);
        if (mode == "ux-auto-check") {
            pump();
            assert(g_autoAttempt == 0 &&
                   g_updateNotice.find("seu aplicativo está atualizado") != std::string::npos);
        }
        assert(!g_quit && g_updateHelper.empty());
        g_updates.stop();
    } else if (mode == "ux-confirm-default") {
        host_input::tap(HidNpadButton_A);
        assert(modal("Apagar", "Apagar arquivos somente após confirmação.", {"Cancelar", "Apagar"}, 1) == 0);
        assert(!g_quit);
    } else if (mode == "ux-right-menu" || mode == "ux-both-menu") {
        host_input::tap(mode == "ux-right-menu" ? HidNpadButton_StickRDown
                                                : HidNpadButton_StickLDown | HidNpadButton_StickRDown);
        host_input::tap(HidNpadButton_A);
        assert(modal("Teste de menu", "", {"Primeiro", "Segundo", "Terceiro"}) == 1);
    } else if (mode == "ux-right-list") {
        const int before = panes[0].cur;
        host_input::frames = {HidNpadButton_StickRDown};
        padUpdate(&pad);
        handleInput();
        assert(panes[0].cur == before + 1);
    } else if (mode == "ux-help-touch") {
        host_input::frames = {0, 0, 0, HidNpadButton_B, 0};
        host_input::touches = {{true, 969, 34}, {false, 969, 34}}; // botão Ajuda do topo
        padUpdate(&pad);
        updateTouch();
        handleInput();
        padUpdate(&pad);
        updateTouch();
        handleInput();
        assert(!g_quit && g_menuStack.levels.empty());
        assert(host_input::position >= 4);
    } else if (mode == "ux-quick-cancel") {
        // − abre o Início; A no 1º cartão ("Meus arquivos") sai do Início
        // (B agora é consumido pelo piso da navegação, ver home-b-floor).
        host_input::frames = {HidNpadButton_Minus, 0, HidNpadButton_A, 0};
        padUpdate(&pad);
        handleInput();
        assert(!g_quit && !g_cancel && g_menuStack.levels.empty());
    } else if (mode == "ux-quick-busy") {
        OperationScope operation;
        host_input::tap(HidNpadButton_A);
        host_input::tap(HidNpadButton_B);
        host_input::tap(HidNpadButton_B);
        quickMenu();
        assert(!g_quit && !g_cancel && socketInitCalls == 0);
    } else if (mode == "ux-main-exit") {
        for (int i = 0; i < 6; ++i) // "Sair do aplicativo" é o 7º item do menu +
            host_input::tap(HidNpadButton_Down);
        host_input::tap(HidNpadButton_A);
        for (int i = 0; i < 5; ++i)
            host_input::tap(HidNpadButton_ZR);
        host_input::tap(HidNpadButton_Down);
        host_input::tap(HidNpadButton_A);
        globalMenu();
        assert(g_quit && g_cancel);
    } else if (mode == "i18n-engine") {
        namespace t = sfm::i18n;
        t::set(t::Lang::En);
        assert(t::tr("Parar agora?") == "Stop now?");
        // Frase-modelo com números e tamanhos.
        assert(t::tr("Instalar todos (12)") == "Install all (12)");
        assert(t::tr("A extração precisa de 3.2 GB, mas há 512 MB livres no cartão.") ==
               "Extraction needs 3.2 GB, but the card has 512 MB free.");
        // "Rótulo: valor" e várias frases numa linha.
        assert(t::tr("Meus arquivos: uma tela") == "My files: one screen");
        assert(t::tr("Origem e destino são a mesma pasta. Abra a pasta de destino antes de colar.") ==
               "Source and destination are the same folder. Open the destination folder before pasting.");
        // Mensagem quebrada pelo app em linhas: junta antes de traduzir.
        assert(t::tr("O que já terminou fica guardado. O item que\nestava pela metade é desfeito.") ==
               "What already finished is kept. The item that was halfway is undone.");
        // Nome de arquivo marcado como literal nunca é traduzido; frase desconhecida fica igual.
        assert(t::tr(t::literal("Abrir")) == "Abrir");
        assert(t::tr("frase que não existe 7") == "frase que não existe 7");
        // Toda frase-modelo precisa casar com números de verdade no lugar dos "#"
        // (uma chave com número fixo, como "limite 20", nunca casaria).
        for (const auto &entry : t::kTable) {
            const std::string key = entry.pt;
            if (key.find('#') == std::string::npos) continue;
            std::string sample;
            for (char c : key) sample += c == '#' ? std::string("7") : std::string(1, c);
            std::string out;
            if (!t::lookup(sample, t::Lang::En, out)) { fprintf(stderr, "modelo sem casar: %s\n", key.c_str()); assert(false); }
        }
        t::set(t::Lang::Es);
        assert(t::tr("Instalar todos (3)") == "Instalar todos (3)");
        assert(t::tr("Parar agora?") == "¿Detener ahora?");
        t::set(t::Lang::Pt);
        assert(t::tr("Parar agora?") == "Parar agora?");
    } else if (mode == "empty-tree") {
        // Limpeza após extração que falhou: só pastas vazias saem; arquivos ficam.
        mkdir("sdmc:/vazia", 0777); mkdir("sdmc:/vazia/a", 0777); mkdir("sdmc:/vazia/a/b", 0777);
        assert(removeEmptyTree("sdmc:/vazia"));
        assert(!std::ifstream("sdmc:/vazia").good() && access("sdmc:/vazia", F_OK) != 0);
        mkdir("sdmc:/meio", 0777); mkdir("sdmc:/meio/a", 0777); mkdir("sdmc:/meio/a/b", 0777); mkdir("sdmc:/meio/c", 0777);
        std::ofstream("sdmc:/meio/c/arquivo.txt") << "fica";
        assert(!removeEmptyTree("sdmc:/meio"));
        assert(access("sdmc:/meio/a", F_OK) != 0);
        assert(std::ifstream("sdmc:/meio/c/arquivo.txt").good());
    } else if (mode == "single-copy-paste" || mode == "single-move-paste") {
        // Tela única: escolhe o arquivo, X › Copiar, abre outra pasta, X › Colar aqui.
        const bool move = mode == "single-move-paste";
        std::ofstream("sdmc:/fixtures/folder space/colar-origem.txt") << "conteudo";
        panes[0].path = "sdmc:/fixtures/folder space"; panes[0].reload();
        for (size_t i = 0; i < panes[0].items.size(); ++i) if (panes[0].items[i].name == "colar-origem.txt") panes[0].cur = int(i);
        panes[0].contextFocused = true;
        clipCopy(move);
        assert(g_clip.active && g_clip.count == 1 && g_clip.label == "colar-origem.txt");
        assert(panes[0].marks.empty());  // a tela fica limpa; a origem está guardada
        if (move) {
            // Colar na mesma pasta é recusado e a cópia continua guardada.
            host_input::frames = {0, 0, HidNpadButton_A};
            clipPaste();
            assert(g_clip.active && g_clip.count == 1);
        }
        // Criar uma pasta que entra no topo da lista recarrega os painéis;
        // antes isso fazia Colar pegar outro arquivo (o que estava sob o cursor).
        mkdir("sdmc:/fixtures/folder space/aaa-nova", 0777);
        reloadBoth(); panes[1].reload();
        mkdir("sdmc:/fixtures/folder space/destino", 0777);
        panes[0].path = "sdmc:/fixtures/folder space/destino"; panes[0].reload();
        host_input::frames = {0};
        clipPaste();
        assert(!g_clip.active && active == 0 && g_viewPane == -1);
        assert(std::ifstream("sdmc:/fixtures/folder space/destino/colar-origem.txt").good());
        assert(std::ifstream("sdmc:/fixtures/folder space/colar-origem.txt").good() == !move);
        assert(!std::ifstream("sdmc:/fixtures/folder space/destino/aaa-nova").good());
        assert(!std::ifstream("sdmc:/fixtures/folder space/destino/Atualizacao v1.2.nsp").good());
        assert(panes[0].path == "sdmc:/fixtures/folder space/destino");
    } else if (mode == "ux-7z-senha" || mode == "ux-7z-senha-errada" || mode == "ux-zip-senha") {
        // Fluxo real das telas: aviso -> teclado de senha -> conferência -> extração.
        assert(argc == 3);
        const std::string source = argv[2];
        host_input::frames = {0};
        host_input::text = mode == "ux-7z-senha-errada" ? "errada" : "senha123";
        host_input::tap(HidNpadButton_A);  // 7z: OK no aviso; ZIP: "Digitar a senha" (foco)
        if (mode == "ux-7z-senha-errada") host_input::tap(HidNpadButton_B);  // "Senha incorreta": desiste
        const bool ok = mode == "ux-zip-senha" ? doExtractZip(source, "sdmc:/arquivos") : doExtract7z(source, "sdmc:/arquivos");
        assert(ok == (mode != "ux-7z-senha-errada"));
        assert(!g_quit);
    } else if (mode == "ux-fav-clear" || mode == "ux-fav-cancel" || mode == "ux-fav-io") {
        g_favs = {"sdmc:/fixtures", "sdmc:/fixtures/folder space"};
        saveLines("favoritos.txt", g_favs);
        const auto original = g_favs;
        std::ofstream personal("sdmc:/fixtures/folder space/pessoal.txt");
        personal << "preservar";
        personal.close();
        std::ofstream token(std::string(CFG_DIR) + "/token.txt");
        token << "fixture-privado";
        token.close();
        if (mode == "ux-fav-io")
            gd::persist::testFaults({{"sincronizar-temporario", 5}});
        if (mode != "ux-fav-cancel")
            host_input::tap(HidNpadButton_Down);
        host_input::tap(HidNpadButton_A);
        host_input::tap(HidNpadButton_A);
        clearFavorites();
        assert((mode == "ux-fav-clear" ? g_favs.empty() : g_favs == original));
        assert(loadLines("favoritos.txt") == g_favs);
        std::string contents;
        std::ifstream read("sdmc:/fixtures/folder space/pessoal.txt");
        read >> contents;
        assert(contents == "preservar");
        std::ifstream auth(std::string(CFG_DIR) + "/token.txt");
        auth >> contents;
        assert(contents == "fixture-privado");
    } else if (mode == "ux-session") {
        assert(sfm_diag::beginSession(SFM_VERSION, SFM_BUILD_ID,
                                      "sdmc:/switch/SwitchFileManager/SwitchFileManager.nro"));
        const auto text = sessionText();
        assert(text.find(SFM_VERSION) != std::string::npos && text.find(SFM_BUILD_ID) != std::string::npos &&
               text.find("Início (UTC)") != std::string::npos &&
               text.find("Agora (UTC)") != std::string::npos &&
               text.find("Sessão: SFM-") != std::string::npos);
        sfm_diag::endSession();
    } else if (mode == "ux-migration-summary") {
        sfm::migration::Result state;
        assert(migrationSummary(state).find("sucesso") == std::string::npos);
        state.ready = true;
        assert(migrationSummary(state).find("Nenhum erro encontrado") != std::string::npos);
        state.code = 5;
        assert(migrationSummary(state).find("sucesso") == std::string::npos);
    } else if (mode == "ux-ftp-stop") {
        std::string error;
        assert(wifi::start(error));
        host_input::tap(HidNpadButton_A); // Parar servidor FTP (primeiro item)
        host_input::tap(HidNpadButton_A); // Cancelar na confirmação
        host_input::tap(HidNpadButton_B);
        wifiMenu();
        assert(wifi::running());
        host_input::reset();
        host_input::tap(HidNpadButton_A); // Parar servidor FTP
        for (int i = 0; i < 5; ++i)
            host_input::tap(HidNpadButton_ZR);
        host_input::tap(HidNpadButton_Down);
        host_input::tap(HidNpadButton_A);
        host_input::tap(HidNpadButton_B);
        wifiMenu();
        assert(!wifi::running() && !g_cancel && !g_quit);
    } else if (mode == "preview-help-chapter") {
        Guide guide;guide.selected = 5;guide.open();guide.draw();snapshot(argv[2]);
    } else if (mode == "preview-progress") {
        g_pTitle = "Baixando do Google Drive";
        g_pName = "pasta de exemplo/arquivo com nome longo para demonstrar quebra completa no painel de progresso.bin";
        g_pDone = 128*1024;g_pTotal = 1024*1024;
        g_dlActive = true;g_dlStatus.state = gd::downloads::State::Downloading;
        g_dlStatus.attempt = 1;g_dlStatus.maxAttempts = 5;
        drawProgressOverlay();snapshot(argv[2]);
    } else if (mode == "preview-other-wait") {
        showBusy({"Atualização da lista", "Atualizando os itens exibidos", "Conferindo as informações da pasta..."});snapshot(argv[2]);
    } else if (mode == "preview-busy") {
        showBusy({"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."}, true);snapshot(argv[2]);
    } else if (mode == "preview-updates") {
        assert(argc == 3);
        host_input::frames = {0, HidNpadButton_B, 0};
        updatesMenu();
        snapshot(argv[2]);
    } else if (mode == "preview-help") {
        assert(argc == 3);
        host_input::frames = {0, HidNpadButton_B, 0};
        helpMenu();
        snapshot(argv[2]);
    } else if (mode == "preview-quick") {
        assert(argc == 3);
        host_input::frames = {0, HidNpadButton_B, 0};
        quickMenu();
        snapshot(argv[2]);
    } else if (mode == "preview-main-help") {
        assert(argc == 3);
        drawMain();
        snapshot(argv[2]);
    } else if (mode.rfind("preview-", 0) == 0) {
        assert(argc == 3);
        panes[0].marks = {"Beta.bin"};
        panes[0].contextFocused = true;
        if (mode == "preview-size" || mode == "preview-size-panel") {
            panes[0].sortMode = 1;
            panes[0].sortDesc = true;
            panes[0].resort();
            if (mode == "preview-size") {
                host_input::frames = {0, HidNpadButton_B, 0};
                sortMenu();
            } else
                drawMain();
        } else if (mode == "preview-about") {
            host_input::frames = {0, HidNpadButton_B, 0};
            aboutScreen();
        } else if (mode == "preview-menu") {
            host_input::frames = {0, HidNpadButton_B, 0};
            globalMenu();
        } else if (mode == "preview-sort") {
            nav::MenuScope root(g_menuStack, "Menu principal");
            nav::MenuScope org(g_menuStack, "Ordenar e buscar");
            host_input::frames = {0, HidNpadButton_B, 0};
            sortMenu();
        } else {
            std::string text =
                "Fixture do teste, não é log de hardware.\nSD: etapa=examinar-descritor-parcial; errno=13.\n";
            text += "Caminho técnico: sdmc:/switch/switch-manager/downloads/fixture/partial-0\n";
            for (int i = 0; i < 14; ++i)
                text +=
                    "Dados preservados; detalhes integrais, opção Voltar e indicadores de página visíveis.\n";
            host_input::frames = {0};
            if (mode == "preview-error-last")
                for (int i = 0; i < 12; ++i)
                    host_input::tap(HidNpadButton_ZR);
            host_input::tap(HidNpadButton_B);
            message("Diagnóstico completo (fixture)", text);
        }
        snapshot(argv[2]);
    } else if (mode == "hierarchy") {
        host_input::tap(HidNpadButton_Down);
        host_input::tap(HidNpadButton_Down);
        host_input::tap(HidNpadButton_A); // Favoritos e histórico
        host_input::tap(HidNpadButton_B); // volta raiz
        host_input::tap(HidNpadButton_A); // Favoritos e histórico de novo
        host_input::tap(HidNpadButton_B); // volta raiz
        host_input::tap(HidNpadButton_B); // fecha raiz
        globalMenu();
        assert(host_input::position >= host_input::frames.size() - 1);
        assert(!g_quit);
    } else if (mode == "layout-long") {
        std::string longText;
        for (int i = 0; i < 120; ++i)
            longText += "erro UTF-8: ação não concluída; caminho técnico preservado\n";
        std::vector<std::string> options(30, std::string(240, 'x'));
        Dialog dialog("Teste integral", longText, options, 0,
                      [](const std::string &t) { return textWidth(fM, t); });
        assert(dialog.pages.size() > 10);
        for (size_t p = 0; p < dialog.pages.size(); ++p) {
            dialog.page = p;
            for (size_t r = 0; r < dialog.pages[p].size(); ++r) {
                assert(textWidth(fM, dialog.pages[p][r].text) <= dialog.width - 80);
                const int rowH = dialog.pages[p][r].option >= 0 ? Dialog::optionHeight : Dialog::lineHeight;
                assert(dialog.rowY(r) + rowH <= dialog.contentY + dialog.contentHeight);
            }
        }
        // Janela inteira dentro da tela, com margem; rodapé abaixo do conteúdo.
        assert(dialog.x >= 36 && dialog.x + dialog.width <= 1280 - 36);
        assert(dialog.y >= 20 && dialog.y + dialog.height <= 720 - 20);
        assert(dialog.contentY + dialog.contentHeight <= dialog.backButton.y);
        dialog.page = 0;
        dialog.draw();
    } else if (mode == "selection-combination") {
        host_input::frames = {
            HidNpadButton_ZL, HidNpadButton_ZL | HidNpadButton_Y, 0, HidNpadButton_A, 0, HidNpadButton_B, 0};
        padUpdate(&pad);
        padUpdate(&pad);
        handleInput();
        assert(panes[0].marks.size() == panes[0].items.size());
        assert(panes[0].marks.size() >= 3);
    } else if (mode == "sort-size") {
        host_input::tap(HidNpadButton_Down);
        host_input::tap(HidNpadButton_A);
        host_input::frames.insert(host_input::frames.end(),120,0);
        host_input::tap(HidNpadButton_B);
        sortMenu();
        assert(panes[0].sortMode == 1 && panes[0].sortDesc);
        u64 previous = UINT64_MAX;
        for (const auto &e : panes[0].items)
            if (!e.dir) {
                assert(e.size <= previous);
                previous = e.size;
            }
    } else if (mode == "sort-modes") {
        const std::vector<std::vector<std::string>> expected = {{"alpha.zip", "Beta.bin", "zebra.txt"},
                                                                {"zebra.txt", "Beta.bin", "alpha.zip"},
                                                                {"Beta.bin", "zebra.txt", "alpha.zip"},
                                                                {"Beta.bin", "zebra.txt", "alpha.zip"},
                                                                {"zebra.txt", "Beta.bin", "alpha.zip"}};
        for (int choice = 0; choice < 5; ++choice) {
            seed();
            for (int i = 0; i < choice; ++i)
                host_input::tap(HidNpadButton_Down);
            host_input::tap(HidNpadButton_A);
            host_input::tap(HidNpadButton_B);
            sortMenu();
            std::vector<std::string> names;
            for (const auto &item : panes[0].items)
                if (!item.dir)
                    names.push_back(item.name);
            assert(names == expected[choice]);
            assert(panes[0].marks.empty());
        }
    } else if (mode == "selection-options") {
        for (int choice = 0; choice < 5; ++choice) {
            seed();
            if (choice >= 3)
                panes[0].marks.insert("Beta.bin");
            host_input::frames = {HidNpadButton_ZL, HidNpadButton_ZL | HidNpadButton_Y, 0};
            for (int i = 0; i < choice; ++i)
                host_input::tap(HidNpadButton_Down);
            host_input::tap(HidNpadButton_A);
            host_input::tap(HidNpadButton_B);
            padUpdate(&pad);
            padUpdate(&pad);
            handleInput();
            const auto &marks = panes[0].marks;
            if (choice == 0)
                assert(marks.size() == 4);
            if (choice == 1)
                assert(marks == std::set<std::string>({"alpha.zip", "Beta.bin", "zebra.txt"}));
            if (choice == 2)
                assert(marks == std::set<std::string>({"folder space"}));
            if (choice == 3)
                assert(marks == std::set<std::string>({"alpha.zip", "folder space", "zebra.txt"}));
            if (choice == 4)
                assert(marks.empty());
            assert(!g_quit && g_menuStack.levels.empty());
        }
    } else if (mode == "plus-reset") {
        panes[0].marks = {"Beta.bin"};
        panes[0].contextFocused = true;
        panes[0].cur = 2;
        host_input::tap(HidNpadButton_Down);
        host_input::tap(HidNpadButton_Down);
        host_input::tap(HidNpadButton_A);
        host_input::tap(HidNpadButton_A);
        host_input::tap(HidNpadButton_Plus);
        for (int i = 0; i < 4; ++i)
            host_input::tap(HidNpadButton_Down);
        host_input::tap(HidNpadButton_A);
        host_input::tap(HidNpadButton_B);
        host_input::tap(HidNpadButton_B);
        globalMenu();
        assert(!g_quit && g_menuStack.levels.empty());
        assert(panes[0].marks == std::set<std::string>{"Beta.bin"} && panes[0].cur == 2);
        assert(host_input::position >= host_input::frames.size() - 1);
    } else if (mode == "touch-footer") {
        host_input::frames = {0, 0, 0, HidNpadButton_B, 0};
        host_input::touches = {{true, 960, 675}, {false, 960, 675}};
        host_input::tap(HidNpadButton_B);
        padUpdate(&pad);
        updateTouch();
        handleInput();
        padUpdate(&pad);
        updateTouch();
        handleInput();
        assert(!g_quit && g_menuStack.levels.empty());
        host_input::reset();
        tp = {};
        host_input::frames = {0, 0, 0, HidNpadButton_B, 0};
        host_input::touches = {{true, 700, 675}, {false, 700, 675}};
        padUpdate(&pad);
        updateTouch();
        handleInput();
        padUpdate(&pad);
        updateTouch();
        handleInput();
        assert(!g_quit);
    } else if (mode == "progress-controls") {
        g_dlActive = true;
        g_dlPaused = false;
        beginTransferProgress();
        // B pergunta "Parar agora?": Continuar (padrão) segue; Parar cancela.
        host_input::frames = {HidNpadButton_X, 0, HidNpadButton_X, 0, HidNpadButton_B, 0, HidNpadButton_A, 0,
                              HidNpadButton_B, 0, HidNpadButton_Down, 0, HidNpadButton_A, 0};
        tickProgress(true);
        assert(g_bridge.action() == gd::downloads::Action::Pause);
        tickProgress(true);
        assert(g_dlPaused);
        tickProgress(true);
        assert(g_bridge.action() == gd::downloads::Action::Continue);
        tickProgress(true);
        tickProgress(true);
        assert(!g_cancel && g_bridge.action() == gd::downloads::Action::Continue);
        tickProgress(true);
        tickProgress(true);
        assert(g_cancel && g_bridge.action() == gd::downloads::Action::Cancel);
        // Depois de um + (menu fica pendente), o B ainda pergunta e para.
        g_cancel = false;
        host_input::reset();
        host_input::frames = {HidNpadButton_Plus, 0, HidNpadButton_B, 0, HidNpadButton_Down, 0, HidNpadButton_A, 0};
        tickProgress(true);
        assert(g_session.menuPending);
        tickProgress(true);
        tickProgress(true);
        assert(g_cancel && g_session.menuPending);
        g_session = {};
        g_dlActive = false;
    } else if (mode == "exit-progress") {
        // − abre Conexões (Drive/FTP), sem Sair: fechar não encerra nada.
        // Sair fica no + e continua pedindo confirmação com Cancelar focado.
        g_dlActive = true;
        beginTransferProgress();
        host_input::frames = {HidNpadButton_Minus};
        host_input::tap(HidNpadButton_B);
        tickProgress(true);
        assert(!g_quit && !g_cancel);
        host_input::reset();
        host_input::tap(HidNpadButton_B);
        assert(!requestExit() && !g_quit && !g_cancel);
        host_input::reset();
        host_input::tap(HidNpadButton_Down);
        host_input::tap(HidNpadButton_A);
        assert(requestExit() && g_quit && g_cancel);
        g_dlActive = false;
    } else if (mode == "size-realistic" || mode == "size-stale" || mode == "size-unknown") {
        const std::string dir = "sdmc:/fixtures/tamanhos";
        assert(mkdir(dir.c_str(), 0777) == 0);
        const std::vector<std::pair<std::string, size_t>> fixtures = {
            {"a-1.bin", 1},         {"b-9.bin", 9},    {"c-10.bin", 10}, {"d-1024.bin", 1024},
            {"e-2m.bin", 2u << 20}, {"f-zero.bin", 0}, {"g-tie.bin", 9}};
        for (const auto &item : fixtures) {
            std::ofstream file(dir + "/" + item.first, std::ios::binary);
            file << std::string(item.second, 'a');
            assert(file.good());
        }
        assert(mkdir((dir + "/z-folder").c_str(), 0777) == 0);
        assert(mkdir((dir + "/a-folder").c_str(), 0777) == 0);
        if (mode == "size-stale")
            setenv("SFM_TEST_SIZE_STALE_STAT", "1", 1);
        if (mode == "size-unknown")
            setenv("SFM_TEST_SIZE_FSTAT_ERROR", "1", 1);
        panes[0].path = dir;
        panes[0].reload();
        for (size_t i = 0; i < panes[0].items.size(); ++i)
            if (panes[0].items[i].key == "a-1.bin")
                panes[0].cur = int(i);
        panes[0].contextFocused = true;
        host_input::tap(HidNpadButton_Down);
        host_input::tap(HidNpadButton_A);
        host_input::frames.insert(host_input::frames.end(),120,0);
        host_input::tap(HidNpadButton_B);
        sortMenu();
        std::vector<std::string> names;
        for (const auto &item : panes[0].items)
            names.push_back(item.name);
        std::vector<std::string> expected = {"a-folder", "z-folder",  "e-2m.bin", "d-1024.bin", "c-10.bin",
                                             "b-9.bin",  "g-tie.bin", "a-1.bin",  "f-zero.bin"};
        if (mode == "size-unknown")
            expected = {"a-folder",  "z-folder", "d-1024.bin", "c-10.bin", "b-9.bin",
                        "g-tie.bin", "a-1.bin",  "f-zero.bin", "e-2m.bin"};
        assert(names == expected);
        assert(panes[0].items[panes[0].cur].key == "a-1.bin" && panes[0].marks.empty());
        if (mode == "size-unknown")
            assert(g_lastSort.find("desconhecidos=1") != std::string::npos);
        host_input::reset();
        for (int i = 0; i < 4; ++i)
            host_input::tap(HidNpadButton_Down);
        host_input::tap(HidNpadButton_A);
        host_input::frames.insert(host_input::frames.end(),120,0);
        host_input::tap(HidNpadButton_B);
        sortMenu();
        names.clear();
        for (const auto &item : panes[0].items)
            if (!item.dir)
                names.push_back(item.name);
        expected = {"f-zero.bin", "a-1.bin", "b-9.bin", "g-tie.bin", "c-10.bin", "d-1024.bin", "e-2m.bin"};
        assert(names == expected && !g_quit);
    } else if (mode == "queue-smoke") {
        const std::string source = "sdmc:/fixtures/queue-smoke", destination = "sdmc:/queue-dest";
        assert(mkdir(source.c_str(), 0777) == 0 && mkdir(destination.c_str(), 0777) == 0);
        for (int i = 0; i < 20; ++i) {
            std::ofstream file(source + "/tarefa " + std::to_string(i) + ".bin", std::ios::binary);
            file << "fixture íntegra " << i;
            assert(file.good());
        }
        panes[0].path = source;
        panes[0].reload();
        panes[1].path = destination;
        panes[1].reload();
        for (int i = 0; i < 20; ++i) {
            panes[0].marks = {"tarefa " + std::to_string(i) + ".bin"};
            host_input::reset();
            host_input::tap(HidNpadButton_A);
            enqueueTransfer(i == 19);
            assert(g_transferQueue.size() == size_t(i + 1));
        }
        host_input::reset();
        host_input::tap(HidNpadButton_A);
        enqueueTransfer(false);
        assert(g_transferQueue.size() == 20 && QUEUE_LIMIT == 20);
        active = 1;
        host_input::reset();
        for (int i = 0; i < 500; ++i)
            host_input::tap(HidNpadButton_A);
        runTransferQueue();
        assert(g_transferQueue.empty() && !g_cancel && !g_quit && g_err.empty());
        assert(active == 1 && panes[0].path == source && panes[1].path == destination);
        for (int i = 0; i < 20; ++i) {
            const std::string name = "/tarefa " + std::to_string(i) + ".bin";
            std::ifstream file(destination + name, std::ios::binary);
            std::string data((std::istreambuf_iterator<char>(file)), {});
            assert(data == "fixture íntegra " + std::to_string(i));
            assert(pathExists(source + name) == (i != 19));
        }
    } else if (mode == "favorites-history-smoke") {
        g_favs = {"sdmc:/fixtures", "sdmc:/fixtures/folder space"};
        saveLines("favoritos.txt", g_favs);
        assert(loadLines("favoritos.txt") == g_favs);
        const std::string path = "sdmc:/fixtures/Favorito ação com espaços";
        assert(mkdir(path.c_str(), 0777) == 0);
        panes[0].path = path;
        panes[0].reload();
        host_input::tap(HidNpadButton_Down);host_input::tap(HidNpadButton_Down);
        host_input::tap(HidNpadButton_A); // adicionar favorito no menu real
        host_input::tap(HidNpadButton_A); // fechar confirmação
        host_input::tap(HidNpadButton_B);
        favMenu();
        assert(g_favs.size() == 3 && g_favs.back() == path);
        assert(loadLines("favoritos.txt") == g_favs);
        g_hist.clear();
        for (int i = 0; i < 20; ++i)
            historyAdd("sdmc:/fictício " + std::to_string(i));
        assert(g_hist.size() == 15);
        historyAdd(path);
        historyAdd(path);
        assert(g_hist.size() == 15 && g_hist.front() == path);
        assert(loadLines("historico.txt") == g_hist);
        panes[0].path = "sdmc:/fixtures";
        panes[0].reload(); // navegar registra a pasta atual antes do histórico anterior
        assert(g_hist[0] == "sdmc:/fixtures" && g_hist[1] == path);
        host_input::reset();
        host_input::tap(HidNpadButton_Down);
        host_input::tap(HidNpadButton_A);
        host_input::tap(HidNpadButton_B);
        historyList();
        assert(panes[0].path == path && !g_quit);
        assert(loadLines("favoritos.txt") == g_favs && loadLines("historico.txt") == g_hist);
    } else if (mode == "drive-tree") {
        assert(argc == 3);
        gd::testPort = std::atoi(argv[2]);
        gd::testDir = "legacy";
        assert(gd::netInit() && gd::loadSavedLogin());
        Entry entry;
        entry.name = "Árvore de teste";
        entry.id = "tree";
        entry.dir = true;
        beginTransferProgress();
        std::set<std::string> seen;
        assert(scanDriveTree(entry, 0, seen));
        assert(g_pFilesTotal == 2 && g_pTotal == 1024 + (3u << 20));
        std::string destination;
        bool ok = dlTree(entry, "sdmc:/fixtures", destination, 0);
        if (!ok)
            std::cerr << g_err << " " << gd::lastError() << std::endl;
        assert(ok && isDir(destination));
        gd::netExit();
    } else if (mode == "sort-focus") {
        for (size_t i = 0; i < panes[0].items.size(); ++i)
            if (panes[0].items[i].key == "alpha.zip")
                panes[0].cur = int(i);
        panes[0].contextFocused = true;
        panes[0].marks.insert("Beta.bin");
        host_input::tap(HidNpadButton_Down);
        host_input::tap(HidNpadButton_A);
        host_input::frames.insert(host_input::frames.end(),120,0);
        host_input::tap(HidNpadButton_B);
        sortMenu();
        assert(panes[0].items[panes[0].cur].key == "alpha.zip");
        assert(panes[0].marks == std::set<std::string>{"Beta.bin"});
    } else if (mode == "filter-clear") {
        host_input::text = "zebra";
        for (int i = 0; i < 5; ++i)
            host_input::tap(HidNpadButton_Down);
        host_input::tap(HidNpadButton_A);
        host_input::frames.insert(host_input::frames.end(),120,0);
        host_input::tap(HidNpadButton_B);
        sortMenu();
        assert(panes[0].items.size() == 1 && panes[0].items[0].name == "zebra.txt");
        host_input::reset();
        for (int i = 0; i < 6; ++i)
            host_input::tap(HidNpadButton_Down);
        host_input::tap(HidNpadButton_A);
        host_input::frames.insert(host_input::frames.end(),120,0);
        host_input::tap(HidNpadButton_B);
        sortMenu();
        assert(panes[0].items.size() >= 3);
    } else if (mode == "home-b-floor") {
        // Piso da navegação: B na tela Início é consumido (a home continua
        // viva até os frames acabarem) em vez de devolver o controle à lista
        // de arquivos. Antes, o 1º B já encerrava homeScreen() (position=2).
        g_quit = false;
        host_input::reset();
        host_input::frames = {0, HidNpadButton_B, 0, 0, HidNpadButton_B, 0};
        homeScreen();
        assert(host_input::position == host_input::frames.size()); // seguiu até o fim
        assert(g_quit); // saiu só porque os frames acabaram (appletMainLoop=false)
        // Dois B seguidos são consumidos; A no cartão "Meus arquivos" (índice
        // 0) desce de propósito para a lista de arquivos.
        g_quit = false;
        host_input::reset();
        host_input::frames = {0, HidNpadButton_B, 0, HidNpadButton_B, 0, HidNpadButton_A};
        homeScreen();
        assert(host_input::position == host_input::frames.size());
        assert(!g_quit);
        // '+' abre o menu principal a partir do Início; B fecha o menu e volta
        // ao Início (antes caía na lista de arquivos — B ultrapassava o piso).
        g_quit = false;
        host_input::reset();
        host_input::frames = {0, HidNpadButton_Plus, 0, 0, HidNpadButton_B, 0};
        homeScreen();
        assert(host_input::position == host_input::frames.size());
        assert(g_quit);
    } else
        return 2;
    gd::preparation::stop();
    g_updates.stop();
    shutdown();
}
