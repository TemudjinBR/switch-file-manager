#include "app_input.h"
#define main sfm_application_main
#include "../../src/app/main.cpp"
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
        auto frames = [](std::vector<u64> f) { host_input::reset(); host_input::frames = std::move(f); };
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
        auto mount = [&] { openFreshDrivePanel(mode=="ux21-navigation-shared"?"shared-root":"root");assert(panes[active].drive); };
        mount();
        auto &pane=panes[active];
        assert(pane.driveRootResolved && pane.dstack.empty());
        const auto root=pane.driveRootId;
        if(mode=="ux21-navigation-empty") {
            assert(pane.items.empty());for(int i=0;i<8;++i)goUp();assert(pane.drive && pane.dstack.empty());
        } else {
            assert(pane.items[0].id=="folder-A");openCur();assert(pane.dstack.size()==1);
            if(mode=="ux21-navigation-failure" || mode=="ux21-navigation-invalid") {
                const auto before=pane.path;auto items=pane.items;
                host_input::reset();host_input::tap(HidNpadButton_A);
                goUp();assert(pane.path==before && pane.dstack.size()==1 && pane.items.size()==items.size());
                goUp();assert(pane.dstack.empty());
            } else {
                openCur();assert(pane.dstack.size()==2);
                goUp();assert(pane.dstack.size()==1);
                g_cancel=true;gd::setNetworkPump([] {return !g_cancel;});
                goUp();gd::setNetworkPump({});assert(pane.dstack.empty() && !g_cancel);
            }
            auto count=pane.items.size();for(int i=0;i<8;++i)goUp();
            assert(pane.driveRootId==root && pane.dstack.empty() && pane.items.size()==count);
            // Outra abertura e outro painel não herdam histórico/âncoras antigas.
            toggleDrive();assert(!pane.drive);mount();goUp();assert(pane.driveRootId==root);
            active=1;mount();openCur();goUp();goUp();assert(panes[1].dstack.empty());
            active=0;assert(panes[0].dstack.empty());
            assert(gd::logout());assert(gd::reconnectSavedLogin());resetDrivePanels();mount();goUp();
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
            assert(row.original == row.rendered && row.x >= 120 && row.x + row.width <= 1160);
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
