#include "storage/persistent_index.h"
#include "cloud/credential_store.h"
#include "cloud/session_preparation.h"
#include "ui/splash_view.h"
#include "ui/guide.h"
#include "ui/operation_panel.h"
#include "ui/extraction_progress.h"
#include "storage/migration.h"
#include "storage/nro_install.h"
#include "updates/update_service.h"
// Switch File Manager - interface Commander, dois paineis e operacoes seguras
// C++ / libnx (renderização por software, sem bibliotecas externas) + Google Drive

#include "diagnostics/build_info.h"
#include "sfm_diag.h" // SFM_DIAG_0107
#include "version.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <stdint.h>
#include <string>
#include <switch.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <unistd.h>
#include <vector>

#include "core/large_file.h"
#include "core/paths.h"
#include "core/worker.h"
#include "security/paths.h"
#include "storage/filesystem.h"
#include "storage/tree_index.h"
#include "storage/operations.h"
#include "ui/about_view.h"
#include "ui/context_actions.h"
#include "ui/dialog.h"
#include "ui/directional_input.h"
#include "ui/help.h"
#include "ui/menu_view.h"
#include "ui/navigation.h"
#include "ui/renderer.h"
#include "ui/official_icon.h"
using namespace sfm::paths;
using namespace sfm::storage;
using namespace sfm::security;
using namespace sfm::ui;
#include "gdrive.h"
#include "zipx.h"
#include "games/game_install.h"
#include "games/installed_titles.h"
#include "games/package_verify.h"
#include "games/save_backup.h"
#include "games/title_manage.h"
#include "network/web_install.h"
#include "games/title_info.h"
#include "storage/space_cleanup.h"
#include "ui/install_sound.h"
#include "ui/theme.h"
#include "ui/i18n.h"
#include "ui/home_led.h"
#include "qrcodegen.h"
#include "storage/big_file.h"
#ifdef SFM_WITH_RAR
#include "rar_preflight.h"
#include "rar_extract.h"
#endif
#include "archives/sevenz.h"
#include "wifi_transfer.h"
#include "network/torrent.h"
#include <atomic>
#include <pthread.h>
#include "store/catalog.h"
#include "store/catalog_net.h"
#include "store/images.h"
#include "store/library.h"
#include "store/cover_queue.h"
#include "store/download_queue.h"
#include <mutex>

#include <sys/stat.h>
#include <fstream>

static PadState pad;
namespace nav = sfm::ui::navigation;
static nav::Session g_session;
static nav::MenuStack g_menuStack;
static bool& g_quit = g_session.quit;
static bool& g_cancel = g_session.cancel;
static bool g_exitDialog = false;
static bool requestExit();
static void globalMenu();
static void quickMenu(bool operationActive = false);
static u64 progressNowMs();
static void helpMenu();
static void homeScreen();
static void installedGamesMenu(); // definida junto da UI da loja (StorePanel)
static bool addFilesWizard();
static void themePicker();
static void languagePicker();
static bool drawQr(const std::string& text, int x, int y, int size);
static bool operationActiveNow();
static bool g_quickOpen = false, g_startupBusy = false;
static bool g_tourAtStart = false, g_homeAtStart = false;
static bool awaitDrivePreparation();
static bool driveNetworkPump();
static void startDrivePreparation();
static std::string g_initNotice, g_driveNotice;
static unsigned g_operationDepth = 0;
struct OperationScope {
    OperationScope() { ++g_operationDepth; }
    ~OperationScope() { --g_operationDepth; }
};
static bool g_progressVisible = false;
// Há cópia, extração, download ou instalação acontecendo (ou o menu antigo de operação aberto).
static bool operationActiveNow() { return g_quickOpen || g_progressVisible || g_operationDepth > 0; }
static std::string g_updateNotice;
static sfm::migration::Result g_migrationState;
static uint64_t g_autoAttempt = 0, g_manualAttempt = 0;
static std::string updateSimple(bool fresh = false);
static std::string g_hint;
static std::string g_lastShortcut = "Nenhum Y observado nesta execução",
                   g_lastSort = "Nenhuma ordenação nesta execução";
static std::string g_executable = "indisponivel";
static sfm::updates::Service g_updates;
static std::string updateMenuText();
static u64 g_free = 0, g_total = 0;

// ---------------------------------------------------------------- utilidades

static std::string fmtSize(u64 b) {
    char buf[32];
    if (b < 1024ULL) snprintf(buf, sizeof buf, "%llu B", (unsigned long long)b);
    else if (b < 1024ULL * 1024) snprintf(buf, sizeof buf, "%.1f KB", b / 1024.0);
    else if (b < 1024ULL * 1024 * 1024) snprintf(buf, sizeof buf, "%.1f MB", b / 1048576.0);
    else snprintf(buf, sizeof buf, "%.2f GB", b / 1073741824.0);
    return buf;
}
// "10.0 GB livres / 59.5 GB": o livre e o total juntos, compacto para caber
// no canto da tela (uma casa decimal; a tela de informações tem o valor exato).
static std::string fmtSizeShort(u64 b) {
    if (b < 1024ULL * 1024 * 1024) return fmtSize(b);
    char buf[32];
    snprintf(buf, sizeof buf, "%.1f GB", b / 1073741824.0);
    return buf;
}
static std::string freeOfTotal() {
    return fmtSizeShort(g_free) + " " + sfm::i18n::trExact("livres") + " / " + fmtSizeShort(g_total);
}

static std::string lower(std::string s) {
    for (auto& c : s) c = (char)tolower((unsigned char)c);
    return s;
}

static void refreshSpace() {
    struct statvfs sv;
    if (statvfs("sdmc:/", &sv) == 0) {
        g_free = (u64)sv.f_bavail * sv.f_frsize;
        g_total = (u64)sv.f_blocks * sv.f_frsize;
    }
}

// ---------------------------------------------------------------- painéis

// ---------------------------------------------------------------- favoritos e histórico

static std::vector<std::string> g_favs, g_hist;
static const char *CFG_DIR = sfm::paths::kConfigDir;
static const int HIST_MAX = 15;

static std::string cfgFile(const char* name) { return std::string(CFG_DIR) + "/" + name; }

// Valores gravados nesta sessão valem na hora, mesmo quando o cartão não
// aceita a gravação (preparação dos dados pendente): o tema escolhido, o
// idioma e o tour visto não "voltam atrás" enquanto o app está aberto.
static std::map<std::string, std::vector<std::string>> g_sessionLines;

static std::vector<std::string> loadLines(const char* name) {
    std::vector<std::string> v;
    if (const auto it = g_sessionLines.find(name); it != g_sessionLines.end())
        return it->second;
    if (!sfm::paths::storageReady)
        return v;
    FILE* f = fopen(cfgFile(name).c_str(), "rb");
    if (!f) return v;
    std::string cur;
    int c;
    while ((c = fgetc(f)) != EOF) {
        if (c == '\n') { if (!cur.empty()) v.push_back(cur); cur.clear(); }
        else if (c != '\r') cur += (char)c;
    }
    if (!cur.empty()) v.push_back(cur);
    fclose(f);
    return v;
}

static bool saveLines(const char* name, const std::vector<std::string>& v) {
    if (!sfm::paths::storageReady) {
        g_sessionLines[name] = v; // só nesta sessão (cartão não aceita gravar agora)
        return false;
    }
    g_sessionLines.erase(name);
    mkdir("sdmc:/switch", 0777);
    mkdir(sfm::paths::kAppRoot, 0700);
    mkdir(CFG_DIR, 0700);
    FILE* f = fopen(cfgFile(name).c_str(), "wb");
    if (!f) return false;
    bool ok = true;
    for (auto& l : v) ok = ok && fputs(l.c_str(), f) >= 0 && fputc('\n', f) != EOF;
    // fsync antes de fechar: a marca precisa sobreviver a desligar o console.
    ok = ok && fflush(f) == 0 && fsync(fileno(f)) == 0;
    ok = fclose(f) == 0 && ok;
    if (!ok)
        sfm_diag::event(sfm_diag::Level::Warning, "CONFIG", "gravar", errno, name);
    return ok;
}

static void historyAdd(const std::string& path) {
    if (path == "sdmc:/" || path.compare(0, 5, "sdmc:") != 0) return;
    if (!g_hist.empty() && g_hist.front() == path) return;
    g_hist.erase(std::remove(g_hist.begin(), g_hist.end(), path), g_hist.end());
    g_hist.insert(g_hist.begin(), path);
    if ((int)g_hist.size() > HIST_MAX) g_hist.resize(HIST_MAX);
    saveLines("historico.txt", g_hist);
}

static sfm::storage::TreeIndex g_treeIndex;
static sfm::storage::PersistentIndex g_index;
static std::string g_indexNotice;
static sfm::storage::TreeSize indexedSize(const std::string& path);
struct Entry {
    std::string name;
    std::string key;    // chave única (local: o nome; Drive: o id)
    std::string id;     // somente no Drive
    bool dir = false;
    bool gdoc = false;  // arquivo nativo do Google (Docs, Planilhas...): não baixável
    u64 size = 0;
    u64 sizeCatalog = 0;
    bool sizeKnown = true, sizeChecked = false, sizeDiverged = false;
    int sizeError = 0;
    unsigned sizeResult = 0;
    time_t mtime = 0;
};

struct Pane;
static bool driveLoad(Pane& p);

struct Pane {
    std::string path = "sdmc:/";
    bool drive = false;
    std::string driveRootReference, driveRootId;
    bool driveRootResolved = false, rootBoundaryLogged = false;
    // A raiz é fixa; a pilha contém somente descendentes.
    std::vector<std::pair<std::string, std::string>> dstack;  // (id, nome) das pastas abertas no Drive
    std::vector<Entry> items;
    int cur = 0, scroll = 0;
    std::set<std::string> marks;
    bool contextFocused = false; // seleção por ação do usuário; cursor inicial não conta
    // Última pasta/cursor de cada origem, para o atalho R3 alternar sem perder o lugar.
    struct SavedView {
        std::string path = "sdmc:/";
        std::vector<std::pair<std::string, std::string>> dstack;
        int cur = 0, scroll = 0;
        std::string filter;
        bool visited = false;
    };
    SavedView sdView, driveView;
    int sortMode = 0;        // 0 nome, 1 tamanho, 2 data, 3 tipo
    bool sortDesc = false;
    std::string filter;      // busca por nome (vazio = sem filtro)

    static std::string extOf(const std::string& n) {
        size_t d = n.find_last_of('.');
        return (d == std::string::npos || d == 0) ? std::string() : lower(n.substr(d + 1));
    }
    void refreshSizes() {
        g_cancel=false;
        if (drive) {
            for(auto &item:items)if(item.dir)item.sizeKnown=false;
            return; // Sem varredura remota; pastas sem bytes conhecidos.
        }
        for(auto &item:items)item.sizeKnown=false;
        for (auto &item : items) {
            sfm::storage::PersistentIndex::Record indexed;
            if(!wifi::running()&&g_index.lookup(join(path,item.name),indexed)){item.size=indexed.size.bytes;item.sizeKnown=true;item.mtime=indexed.modified;continue;}
            if (item.dir) {
                auto result=indexedSize(join(path,item.name));
                item.sizeKnown=result.state==sfm::storage::TreeState::Valid;
                item.size=item.sizeKnown?result.bytes:0;item.sizeError=result.error;
                if(result.state==sfm::storage::TreeState::Cancelled)break;
                continue;
            }
            int flags = O_RDONLY;
#ifdef O_NOFOLLOW
            flags |= O_NOFOLLOW;
#endif
            const std::string full = join(path, item.name);
            int fd = open(full.c_str(), flags);
            struct stat info {};
            int cause = fd < 0 ? errno : 0;
            unsigned result = 0;
            if (fd >= 0 && fstat(fd, &info) != 0)
                cause = errno;
#ifndef HOST_TEST
            if (cause)
                result = fsdevGetLastResult();
#endif
            if (!cause && (!S_ISREG(info.st_mode) || info.st_size < 0))
                cause = EINVAL;
            if (fd >= 0) {
                int rc = close(fd);
                if (rc && !cause) {
                    cause = errno;
#ifndef HOST_TEST
                    result = fsdevGetLastResult();
#endif
                }
            }
            item.sizeChecked = true;
            item.sizeKnown = !cause;
            item.sizeError = cause;
            item.sizeResult = result;
            if (!cause) {
                item.size = uint64_t(info.st_size);
                item.sizeDiverged = item.sizeCatalog != item.size;
            }
        }
    }
    std::string sizeSummary(bool details = false) const {
        unsigned files = 0, known = 0, zero = 0, unknown = 0, different = 0;
        for (const auto &item : items)
            if (!item.dir) {
                ++files;
                if (item.sizeKnown) {
                    ++known;
                    zero += item.size == 0;
                } else
                    ++unknown;
                different += item.sizeDiverged;
            }
        std::string text = "arquivos=" + std::to_string(files) + " conhecidos=" + std::to_string(known) +
                           " zeros=" + std::to_string(zero) + " desconhecidos=" + std::to_string(unknown) +
                           " divergentes=" + std::to_string(different);
        text += "\nPastas primeiro; tamanhos recursivos em bytes. Desconhecidos no fim. Snapshot; X atualiza.";
        text += "\nFoco preservado: posição " + std::to_string(cur + 1) + "; início visível " +
                std::to_string(scroll + 1) + ".";
        if (details)
            for (const auto &item : items) {
                text +=
                    "\n" + item.name + " | " +
                    (item.dir
                         ? std::string("pasta; bytes=") + (item.sizeKnown ? std::to_string(item.size) : "desconhecido") + " fonte=índice; errno=" + std::to_string(item.sizeError)
                         : "bytes=" +
                               (item.sizeKnown ? std::to_string(item.size) : std::string("desconhecido")) +
                               " fonte=" +
                               (drive ? "API Drive"
                                      : (item.sizeChecked ? "descritor fstat" : "catálogo stat")) +
                               " catálogo=" + std::to_string(item.sizeCatalog) + " errno=" +
                               std::to_string(item.sizeError) + " Result=" + std::to_string(item.sizeResult));
            }
        return text;
    }
    void sortItems() {
        // Nome em minúsculas (e extensão) calculados uma vez por item, não a
        // cada comparação: numa pasta com 50 mil itens a ordenação caía de
        // ~1,9 milhão de cópias de texto para 50 mil. A ordem é a mesma.
        const size_t n = items.size();
        std::vector<std::string> low(n), ext(n);
        for (size_t i = 0; i < n; ++i) {
            low[i] = lower(items[i].name);
            if (sortMode == 3 && !items[i].dir) ext[i] = extOf(items[i].name);
        }
        auto nameCmp = [&](size_t ia, size_t ib) {
            const int c = low[ia].compare(low[ib]);
            return c < 0 ? -1 : (c > 0 ? 1 : 0);
        };
        std::vector<size_t> order(n);
        for (size_t i = 0; i < n; ++i) order[i] = i;
        std::sort(order.begin(), order.end(), [&](size_t ia, size_t ib) {
            const Entry& a = items[ia];
            const Entry& b = items[ib];
            if (a.dir != b.dir) return a.dir;
            if (sortMode == 1 && a.sizeKnown != b.sizeKnown)
                return a.sizeKnown;
            // fsdev_stat não fornece timestamp de diretórios no libnx 4.12.0.
            // Não ordenar ausência de data como se fosse uma data real de 1970.
            if (sortMode == 2 && (a.mtime > 0) != (b.mtime > 0))
                return a.mtime > 0;
            int r = 0;
            switch (sortMode) {
            case 1:
                if (a.sizeKnown && b.sizeKnown && a.size != b.size)
                    r = a.size < b.size ? -1 : 1;
                break;
            case 2:
                if (a.mtime > 0 && b.mtime > 0 && a.mtime != b.mtime)
                    r = a.mtime < b.mtime ? -1 : 1;
                break;
            case 3: {
                // Um ponto no nome de uma pasta não a transforma em extensão.
                if (!a.dir && ext[ia] != ext[ib])
                    r = ext[ia] < ext[ib] ? -1 : 1;
                break;
            }
                default: r = nameCmp(ia, ib); break;
            }
            if (r != 0) {
                if (sortDesc) r = -r;
            } else {
                r = nameCmp(ia, ib);
                // Pastas também obedecem à direção no fallback. Empates de
                // arquivos continuam A-Z, preservando o contrato já aprovado.
                if (a.dir && sortDesc && sortMode!=1) r = -r;
            }
            if (!r && a.name != b.name)
                return a.name < b.name;
            if (!r)
                return a.key < b.key;
            return r < 0;
        });
        std::vector<Entry> sorted;
        sorted.reserve(n);
        for (size_t i : order) sorted.push_back(std::move(items[i]));
        items.swap(sorted);
    }
    void resort() {
        const std::string key = cur >= 0 && cur < int(items.size()) ? items[cur].key : std::string();
        if (sortMode == 1)
            refreshSizes();
        sortItems();
        for (size_t i = 0; i < items.size(); ++i)
            if (items[i].key == key) {
                cur = int(i);
                break;
            }
        ensureVisible();
    }
    void applyFilter() {
        if (filter.empty()) return;
        const std::string f = lower(filter);
        items.erase(std::remove_if(items.begin(), items.end(),
                                   [&](const Entry& e) { return lower(e.name).find(f) == std::string::npos; }),
                    items.end());
    }
    std::string sortPolicy() const {
        const std::string order = sortDesc ? "Z-A" : "A-Z";
        std::string text = "Pastas primeiro; arquivos em grupo separado.";
        if (sortMode == 1 && drive)return text+"\nDrive: pastas sem tamanho recursivo; arquivos por metadados.";
        if (sortMode == 1)
            return text + "\nPastas por bytes recursivos; índice local e estado de conferência."
                          "\nArquivos por bytes; desconhecidos no fim.";
        if (sortMode == 3)
            return text + "\nPastas por nome (" + order + "); arquivos por extensão.";
        if (sortMode == 2) {
            unsigned missing = 0;
            for (const auto &entry : items) missing += entry.dir && entry.mtime <= 0;
            return text + "\nDatas disponíveis primeiro; sem data no fim."
                   "\nPastas sem data: " + std::to_string(missing) + "; por nome (" + order + ").";
        }
        return text + "\nNome (" + order + ") nos dois grupos.";
    }
    std::string sortLabel() const {
        static const char* nm[] = {"Nome", "Tamanho", "Data", "Tipo"};
        static const char* asc[] = {"A-Z", "menor", "antigo", "A-Z"};
        static const char* dsc[] = {"Z-A", "maior", "novo", "Z-A"};
        return std::string(nm[sortMode]) + " (" + (sortDesc ? dsc[sortMode] : asc[sortMode]) + ")";
    }

    std::string driveId() const { return dstack.empty() ? (driveRootResolved ? driveRootId : driveRootReference) : dstack.back().first; }
    void setDrivePath() {
        path = "Google Drive:/";
        for (size_t i = 0; i < dstack.size(); i++) {
            path += dstack[i].second;
            if (i + 1 < dstack.size()) path += "/";
        }
    }

    bool reload(const std::string& focus = "") {
        if (drive) {
            if (!driveLoad(*this)) return false;
        } else {
            items.clear();
            historyAdd(path);
            std::vector<std::string> listed;
            std::string listError;
            // Pasta que não pôde ser lida não pode parecer vazia.
            if (!sfm::storage::readDirectory(path, listed, listError))
                g_hint = "Não foi possível ler esta pasta inteira (sem permissão ou erro no cartão).";
            for (auto& n : listed) {
                struct stat st;
                if (stat(join(path, n).c_str(), &st) != 0) continue;
                Entry e;
                e.name = n;
                e.key = n;
                e.dir = S_ISDIR(st.st_mode);
                e.sizeKnown = st.st_size >= 0;
                e.size = e.sizeKnown ? uint64_t(st.st_size) : 0;
                e.sizeCatalog = e.size;
                e.mtime = st.st_mtime;
                items.push_back(e);
            }
        }
        if (sortMode == 1)
            refreshSizes();
        sortItems();
        applyFilter();
        marks.clear();
        contextFocused = false;
        int old = cur;
        cur = std::min(old, (int)items.size() - 1);
        if (cur < 0) cur = 0;
        if (!focus.empty()) {
            for (int i = 0; i < (int)items.size(); i++)
                if (items[i].key == focus || items[i].name == focus) { cur = i; scroll = std::max(0, i - 3); break; }
        }
        clamp();
        return true;
    }
    // Linhas que cabem de fato: no Drive, a faixa de aviso ocupa uma linha.
    // Rolagem, ZL/ZR e barra usam esta conta para o destaque nunca sumir.
    int visibleRows() const { return drive && !items.empty() ? ROWS - 1 : ROWS; }
    // Topo da lista; no Drive, abaixo da faixa de aviso (mesma conta do toque).
    int listTop() const { return LIST_TOP + (drive && !items.empty() ? ROW_H : 0); }
    int maxScroll() const { return std::max(0, (int)items.size() - visibleRows()); }
    void clamp() {
        if (scroll > maxScroll()) scroll = maxScroll();
        if (scroll < 0) scroll = 0;
    }
    void ensureVisible() {
        if (cur < scroll) scroll = cur;
        if (cur >= scroll + visibleRows()) scroll = cur - visibleRows() + 1;
        clamp();
    }
};

static Pane panes[2];
static int active = 0;

// Meus arquivos em uma tela (padrão, como no celular) ou duas listas lado a
// lado (opção em Configurações). Na tela única o painel escondido guarda a
// origem de Copiar/Mover até a pessoa escolher Colar aqui.
static bool g_singlePane = true;
struct Clipboard {
    bool active = false, move = false;
    size_t count = 0;
    std::string label;
    Pane source;  // cópia da pasta de origem com só os itens escolhidos marcados
};
static Clipboard g_clip;
static int g_viewPane = -1;  // durante Colar, a tela mostra o destino (não a origem escondida)
static bool g_copyMoveStarted = false;  // doCopyMove passou das confirmações e começou a copiar

static void installGames(const std::vector<std::string>& paths); // seção jogos
// Instalação de jogos (definida na seção jogos).
struct InstallJob {
    enum class Kind { Local, Drive, Link, Usb } kind = Kind::Local;
    std::string name;  // nome mostrado
    std::string path;  // Local: caminho; Link: URL já normalizada
    gd::Item item;     // Drive
    u64 size = 0;      // 0 = desconhecido (link)
};
static std::vector<bool> installJobs(const std::vector<InstallJob>& jobs, bool autoSd = false);
static InstallJob driveJob(const Entry& entry);
static void installFromLink();
static std::vector<Entry> selection(Pane& p) {
    std::vector<Entry> r;
    if (!p.marks.empty()) {
        for (auto& e : p.items) if (p.marks.count(e.key)) r.push_back(e);
    } else if (!p.items.empty()) {
        r.push_back(p.items[p.cur]);
    }
    return r;
}

// ---------------------------------------------------------------- desenho

// Caminho amigável: "microSD › Jogos › Zelda" em vez de "sdmc:/Jogos/Zelda".
// Se não couber, os primeiros níveis viram "…".
static std::string friendlyPath(const Pane& p, int maxW, const Fnt& f) {
    std::string root = p.drive ? "Google Drive" : "microSD";
    std::string rest = p.path;
    const std::string prefix = p.drive ? "Google Drive:/" : "sdmc:/";
    if (rest.rfind(prefix, 0) == 0) rest = rest.substr(prefix.size());
    else root.clear();
    std::vector<std::string> parts;
    for (size_t at = 0; at <= rest.size();) {
        size_t end = rest.find('/', at);
        if (end == std::string::npos) end = rest.size();
        if (end > at) parts.push_back(rest.substr(at, end - at));
        at = end + 1;
    }
    auto join3 = [&](size_t from, bool ellipsis) {
        std::string out = root;
        if (ellipsis) out += (out.empty() ? "" : " › ") + std::string("…");
        for (size_t i = from; i < parts.size(); ++i) out += (out.empty() ? "" : " › ") + parts[i];
        return out;
    };
    std::string text = join3(0, false);
    for (size_t from = 1; textWidth(f, text) > maxW && from < parts.size(); ++from) text = join3(from, true);
    return text;
}

static void drawPane(Pane& p, int x, bool act, int w = PANE_W, bool single = false) {
    const int y = PANE_Y, h = PANE_H;
    if (act) fillRound(x - 3, y - 3, w + 6, h + 6, 21, C_ACC);
    fillRound(x, y, w, h, 18, C_PANEL);

    // Cabeçalho do painel: tecla L/R, origem (microSD ou Drive), caminho e ordem.
    // Tela única: sem a tecla L/R (não há outro lado para escolher).
    const int pathX = single ? x + 54 : x + 80;
    if (!single) {
        fillCircle(x + 24, y + 22, 13, act ? C_ACC : C_PAN2);
        drawText(fXS, x < 640 ? "L" : "R", x + 24, y + 13, act ? C_BG : C_DIM, 0, 2);
    }
    drawIcon(p.drive ? Icon::Drive : Icon::Folder, single ? x + 18 : x + 46, y + 9, 26);
    const std::string sl = p.sortLabel();
    const int sw = textWidth(fXS, sfm::i18n::trExact(sl));
    drawText(fXS, sl, x + w - 18, y + 15, C_DIM, 0, 1);
    int r3w = 0;
    if (act) {
        const bool canToggle = p.drive || gd::isLoggedIn();
        const std::string r3 = p.drive ? "R3: microSD" : "R3: Drive";
        r3w = textWidth(fXS, sfm::i18n::trExact(r3)) + 16;
        drawText(fXS, r3, x + w - 30 - sw, y + 15, canToggle ? C_ACC : C_DIM, 0, 1);
    }
    drawText(fS, friendlyPath(p, w - (pathX - x) - 20 - sw - r3w - 24, fS), pathX, y + 11, act ? C_TXT : C_READ,
             w - (pathX - x) - 20 - sw - r3w - 16, 0, false);
    fillRect(x + 16, y + 42, w - 32, 1, C_PAN2);

    const int listTop = p.listTop();
    if (p.drive && !p.items.empty()) {
        fillRound(x + 12, LIST_TOP + 3, w - 24, ROW_H - 6, 10, C_PAN2);
        fillCircle(x + 32, LIST_TOP + ROW_H / 2, 10, C_ACC);
        drawText(fXS, "i", x + 32, LIST_TOP + ROW_H / 2 - 9, C_BG, 0, 2);
        drawWrapped(fXS, "Só aparecem aqui os arquivos que você liberou. Para mais, use Adicionar › Do meu Google Drive.",
                    x + 50, LIST_TOP + 6, w - 70, 17, C_READ);
    }
    setClip(x, listTop, w, LIST_TOP + ROWS * ROW_H + 6 - listTop);

    if (p.items.empty()) {
        const int cy = LIST_TOP + 70;
        fillCircle(x + w / 2, cy + 36, 54, C_PAN2);
        drawIcon(p.drive ? Icon::Drive : Icon::Folder, x + w / 2 - 32, cy + 4, 64);
        drawText(fM, "Esta pasta está vazia", x + w / 2, cy + 108, C_TXT, 0, 2);
        drawWrapped(fS, p.drive ? "Toque em Adicionar e escolha Do meu Google Drive para trazer seus arquivos."
                                : "Toque em Adicionar (ou aperte − e escolha Adicionar arquivos) para trazer arquivos do celular, do Drive ou de um link.",
                    x + 40, cy + 150, w - 80, 28, C_READ, 2);
    }
    for (int i = p.scroll; i < (int)p.items.size() && i < p.scroll + p.visibleRows() + 1; i++) {
        Entry& e = p.items[i];
        const int ry = listTop + (i - p.scroll) * ROW_H;
        if (i == p.cur) {
            if (act) {
                fillRound(x + 8, ry + 2, w - 16, ROW_H - 4, 12, p.contextFocused ? C_ACCD : C_SEL);
            } else { // lado inativo: contorno visível, para saber onde o cursor ficou
                fillRound(x + 8, ry + 2, w - 16, ROW_H - 4, 12, C_DIM);
                fillRound(x + 10, ry + 4, w - 20, ROW_H - 8, 10, C_SEL);
            }
            if (act) fillRound(x + 12, ry + 10, 4, ROW_H - 20, 2, C_ACC);
        }
        const bool marked = p.marks.count(e.key) > 0;
        if (marked) {
            fillCircle(x + 30, ry + ROW_H / 2, 11, C_YEL);
            drawLine(x + 24, ry + ROW_H / 2, x + 28, ry + ROW_H / 2 + 5, 3, C_BG);
            drawLine(x + 28, ry + ROW_H / 2 + 5, x + 36, ry + ROW_H / 2 - 5, 3, C_BG);
        }
        const Icon icon = e.gdoc ? Icon::Cloud : iconForName(e.name, e.dir);
        drawIcon(icon, x + (marked ? 48 : 26), ry + 8, 30);
        const int nameX = x + (marked ? 88 : 66);
        bool showDate = p.sortMode == 2 && e.mtime > 0;
        drawText(fM, e.name, nameX, ry + 8, e.gdoc ? C_DIM : C_TXT, w - (nameX - x) - (showDate ? 230 : 120), 0, false);
        if (showDate) {
            char db[24];
            time_t tt = e.mtime;
            struct tm* lt = localtime(&tt);
            if (lt) {
                strftime(db, sizeof db, "%d/%m/%Y", lt);
                drawText(fS, db, x + w - (e.dir ? 22 : 128), ry + 11, C_DIM, 0, 1);
            }
        }
        if (e.gdoc) drawText(fS, "Google", x + w - 22, ry + 11, C_DIM, 0, 1);
        else if (!e.dir || p.sortMode == 1)
            drawText(fS, e.sizeKnown ? fmtSize(e.size) : std::string("?"), x + w - 22, ry + 11, C_DIM, 0, 1);
    }
    resetClip();

    if ((int)p.items.size() > p.visibleRows()) {
        int trackH = p.visibleRows() * ROW_H - 8;
        int thumbH = std::max(30, trackH * p.visibleRows() / (int)p.items.size());
        int thumbY = listTop + 4 + (trackH - thumbH) * p.scroll / std::max(1, p.maxScroll());
        fillRound(x + w - 9, listTop + 4, 5, trackH, 2, C_PAN2);
        fillRound(x + w - 9, thumbY, 5, thumbH, 2, C_ACC);
    }
}

// Marca do app: o logotipo oficial (assets/icon.jpg, o mesmo ícone do .nro),
// só reduzido; nada redesenhado.
static void drawLogo(int x, int y, int s) {
    blitRgbDown(x, y, s, sfm::ui::brand::kIconSize, sfm::ui::brand::kRgb, s * 3 / 16);
}

static void drawHeaderButton(const nav::HeaderButton& b) {
    fillRound(b.x, b.y, b.w, b.h, b.h / 2, b.action == nav::Action::Add ? C_ACCD : C_PANEL);
    const Icon icon = b.action == nav::Action::Add ? Icon::Add : b.action == nav::Action::Help ? Icon::Help : Icon::Home;
    drawIcon(icon, b.x + 10, b.y + (b.h - 24) / 2, 24);
    drawText(fS, b.label, b.x + 42, b.y + (b.h - 24) / 2, C_TXT, b.w - 50);
}

static void drawMain() {
    fillGradientV(0, 0, W, H, C_BG, mix(C_BG, Col{0, 0, 0, 255}, 70));

    drawLogo(18, 8, 50);
    drawText(fM, "Switch File Manager", 80, 10, C_TXT, 460);
    std::string sub = "v" SFM_VERSION;
    if (wifi::running()) {
        // Traduzido em partes para a versão não entrar na frase-modelo.
        const std::string ftp = "FTP ligado (" + std::to_string(wifi::activeClients()) +
                                (wifi::activeClients() == 1 ? " conectado)" : " conectados)");
        sub = sfm::i18n::literal(sub + "  ·  " + sfm::i18n::trExact(ftp));
    }
    drawText(fXS, sub, 81, 42, wifi::running() ? C_GRN : C_DIM, 470);
    for (const auto& b : nav::header) drawHeaderButton(b);
    if (g_total > 0) {
        const std::string t = freeOfTotal();
        if (textWidth(fXS, t) + textWidth(fXS, "microSD") + 12 <= W - 22 - 1046)
            drawText(fXS, "microSD", 1046, 12, C_DIM);
        drawText(fXS, t, W - 22, 12, C_READ, 0, 1, false);
        fillRound(1046, 38, W - 22 - 1046, 10, 5, C_PAN2);
        const int barW = W - 22 - 1046;
        const int used = (int)(barW * (double)(g_total - g_free) / (double)g_total);
        const double freeShare = double(g_free) / double(g_total);
        if (used > 0) fillRound(1046, 38, std::max(10, used), 10, 5, freeShare < 0.1 ? C_RED : freeShare < 0.25 ? C_YEL : C_ACC);
    }

    if (g_singlePane) {
        drawPane(panes[g_viewPane >= 0 ? g_viewPane : active], 20, true, W - 40, true);
    } else {
        drawPane(panes[0], 20, active == 0);
        drawPane(panes[1], 650, active == 1);
    }

    // Faixa de avisos entre os painéis e o rodapé.
    int chipX = 22;
    auto chip = [&](const std::string& text, Col c) {
        const int cw = textWidth(fXS, sfm::i18n::trExact(text)) + 24;
        fillRound(chipX, 610, cw, 28, 14, C_PANEL);
        drawText(fXS, text, chipX + 12, 615, c);
        chipX += cw + 8;
    };
    if (!panes[active].marks.empty()) {
        // Conta direto na lista, sem copiar os itens marcados a cada desenho.
        const Pane& ap = panes[active];
        size_t markedCount = 0;
        u64 markedBytes = 0;
        bool markedSizeKnown = true;
        for (const auto& e : ap.items) {
            if (!ap.marks.count(e.key)) continue;
            ++markedCount;
            if (!e.sizeKnown) markedSizeKnown = false;
            else markedBytes += e.size;
        }
        std::string text = std::to_string(markedCount) + (markedCount == 1 ? " marcado" : " marcados");
        if (markedSizeKnown && markedBytes > 0) text += " · " + fmtSize(markedBytes);
        chip(text, C_YEL);
    }
    if (!panes[active].filter.empty()) chip(sfm::i18n::literal(sfm::i18n::trExact("Busca:") + " " + panes[active].filter), C_ACC);
    if (g_singlePane && g_clip.active)
        chip(sfm::i18n::literal(sfm::i18n::trExact(g_clip.move ? "Para mover:" : "Para copiar:") + " " + g_clip.label + "  ·  " +
                                sfm::i18n::trExact("X › Colar aqui")), C_GRN);
    const auto &notice = !g_initNotice.empty() ? g_initNotice : !g_indexNotice.empty() ? g_indexNotice : !g_driveNotice.empty() ? g_driveNotice : g_updateNotice;
    const std::string& line = !g_hint.empty() ? g_hint : notice;
    // Avisos costumam ser "Rótulo: valor": tr() traduz as duas partes e frases com números.
    if (!line.empty()) drawText(fXS, sfm::i18n::literal(sfm::i18n::tr(line)), W - 22, 615, g_hint.empty() ? C_READ : C_YEL, W - 44 - chipX, 1);
    drawFooter();
}

// ---------------------------------------------------------------- entrada

struct Touch { bool down = false, pressed = false, released = false, moved = false; int x = 0, y = 0, sx = 0, sy = 0, ly = 0; };
static Touch tp;

static void pump() {
    const bool indexing=g_index.pending();
    if(!wifi::running()&&!g_operationDepth){g_index.step(8);g_index.save();}
    if(indexing&&!g_index.pending()&&!g_index.error()){for(auto&p:panes)if(!p.drive)p.reload();}
    g_indexNotice=g_index.pending()?(g_index.isPaused()?"Índice pausado — X > Estado do índice":"Indexando microSD: "+std::to_string(g_index.discovered())+" itens — X > Estado do índice"):"" /* erro do índice só no log; uso local segue disponível */;
    if(g_index.running()){
        static const char* tips[]={"Y marca um item.","X abre ações rápidas.","X > Selecionar tudo marca os itens visíveis.","X > Ordenar e buscar organiza os itens.","X > Atualizar lista e tamanhos confere alterações externas.","B retorna ao nível anterior."};
        g_indexNotice="Indexando "+std::to_string(g_index.discovered())+" itens, "+std::to_string(g_index.elapsed())+"s. "+tips[(g_index.elapsed()/4)%6];
    }
    static int lastIndexError=0;if(g_index.error()!=lastIndexError){lastIndexError=g_index.error();if(lastIndexError)sfm_diag::event(sfm_diag::Level::Warning,"INDEX","metadados",lastIndexError,"Base local; dados pessoais preservados");}
    sfm_diag::flushDue();
    gd::preparation::finish();
    const auto state = gd::preparation::state();
    const bool connected = state != gd::preparation::State::Preparing && gd::isLoggedIn() &&
                           gd::connectionState() == gd::ConnectionState::Connected;
    g_driveNotice = state == gd::preparation::State::Preparing ? "Drive: preparando sessão em segundo plano" :
                    state == gd::preparation::State::Unavailable && !connected ? "Drive fora do ar agora. Tente de novo em Início › Google Drive." :
                    state == gd::preparation::State::Cancelled && !connected ? "Preparação Drive cancelada; conta salva preservada." : "";
    if (g_autoAttempt) {
        auto status = g_updates.status();
        if (!status.busy) {
            g_updateNotice = sfm::updates::checkSummary(status, status.attempt == g_autoAttempt);
            g_autoAttempt = 0;
        }
    }
}

static void updateTouch() {
    HidTouchScreenState st = {0};
    hidGetTouchScreenStates(&st, 1);
    bool now = st.count > 0;
    tp.pressed = now && !tp.down;
    tp.released = !now && tp.down;
    if (now) {
        tp.x = (int)st.touches[0].x;
        tp.y = (int)st.touches[0].y;
        if (tp.pressed) { tp.sx = tp.x; tp.sy = tp.y; tp.ly = tp.y; tp.moved = false; }
        else if (abs(tp.x - tp.sx) > 20 || abs(tp.y - tp.sy) > 20) tp.moved = true;
    }
    tp.down = now;
}

static bool inRect(int px, int py, int x, int y, int w, int h) {
    return px >= x && px < x + w && py >= y && py < y + h;
}

static sfm::ui::Direction readDirection(sfm::ui::DirectionRepeat &repeat) {
    const auto left = padGetStickPos(&pad, 0), right = padGetStickPos(&pad, 1);
    const u64 held = padGetButtons(&pad);
    return repeat.poll(left.x, left.y, right.x, right.y,
                       int(bool(held & HidNpadButton_Right)) - int(bool(held & HidNpadButton_Left)),
                       int(bool(held & HidNpadButton_Down)) - int(bool(held & HidNpadButton_Up)),
                       armTicksToNs(armGetSystemTick()) / 1000000);
}

// ---------------------------------------------------------------- janelas

static int modal(const std::string& title, const std::string& text, const std::vector<std::string>& opts, int sel = 0) {
    if (opts.empty())
        return -1;
    // O caminho do menu vai no cabeçalho (letra pequena), não no meio do texto.
    const std::string context = g_menuStack.breadcrumb();
    auto body = [](const std::string &value) { return value; };
    if (help::confirmation(opts))
        sel = 0;
    std::vector<std::string> descriptions;
    if (opts.size() > 1)
        for (const auto &option : opts) {
            std::string value = help::description(title, option);
            if (value == help::genericDescription()) value.clear(); // sem caixa para texto genérico
            descriptions.push_back(value);
        }
    const bool confirmation = help::confirmation(opts);
    Dialog dialog(
        title, body(text), opts, sel, [](const std::string &value) { return textWidth(fM, value); },
        // Aviso com um só botão (OK): o texto vem antes do botão, como se lê.
        descriptions, !confirmation && opts.size() > 1, sfm::ui::inferTone(title, text, opts.size(), confirmation), context);
    DirectionRepeat repeat;
    int drag = 0;
    std::string lastDrawn, lastNotices;
    u64 lastNoticeDraw = 0;
    for (;;) {
        if ((g_quit && g_cancel) || (g_session.menuPending && !g_exitDialog)) return -1;
        if (!appletMainLoop()) { g_quit = true; return -1; }
        padUpdate(&pad);
        updateTouch();
        pump();
        const u64 d = padGetButtonsDown(&pad);
        if (!g_exitDialog && !g_startupBusy && (d & HidNpadButton_Plus)) {
            g_session.menu();
            return -1;
        }
        if (!g_exitDialog && !g_startupBusy && (d & HidNpadButton_Minus)) {
            // − leva à tela Início fechando as janelas abertas. Durante uma
            // operação (cópia, extração, download) só fecha esta janela: pedir o
            // Início ali cancelaria a operação.
            if (!operationActiveNow()) g_session.home();
            return -1;
        }
        if (d & HidNpadButton_B)
            return -1;
        const auto direction = readDirection(repeat);
        if (direction.y)
            dialog.move(direction.y);
        if (direction.x)
            dialog.turn(direction.x);
        if (d & HidNpadButton_ZL)
            dialog.turn(-1);
        if (d & HidNpadButton_ZR)
            dialog.turn(1);
        if (d & HidNpadButton_A) {
            int result = dialog.choose();
            if (result >= 0)
                return result;
        }
        if (tp.down && tp.moved) {
            drag += tp.ly - tp.y;
            tp.ly = tp.y;
            if (abs(drag) >= 64) {
                dialog.turn(drag > 0 ? 1 : -1);
                drag = 0;
            }
        }
        if (tp.released && !tp.moved) {
            const auto footer = nav::touch(tp.x, tp.y);
            if (!g_exitDialog && !g_startupBusy && footer == nav::Action::Menu) {
                g_session.menu();
                return -1;
            }
            if (!g_exitDialog && !g_startupBusy && footer == nav::Action::QuickMenu) {
                if (!operationActiveNow()) g_session.home();
                return -1;
            }
            int result = dialog.touch(tp.x, tp.y);
            if (result != -2)
                return result;
        }
        if (title == "Atualizações" && opts.size() > 1)
            dialog.text(body(updateSimple()));
        if (title == "Verificar atualizações")
            dialog.text(body(updateSimple(g_manualAttempt && g_updates.status().attempt == g_manualAttempt)));
        if (title == "Servidor FTP ativo")
            dialog.text(body((wifi::running() ? "Endereço FTP: " + wifi::url()
                                              : std::string("FTP interrompido.")) +
                             "\nO destino é a pasta aberta no outro aparelho, independente dos painéis do app."
                             "\nConfira a pasta aberta no outro aparelho antes de enviar."
                             "\nClientes: " +
                             std::to_string(wifi::activeClients()) +
                             "\nArquivos concluídos: " + std::to_string(wifi::filesCompleted()) +
                             "\nBytes: " + fmtSize(wifi::bytesTransferred()) + "\nÚltima transferência: " +
                             wifi::lastTransfer() + "\nAtividade: " + wifi::lastActivity()));
        static unsigned lastModalFtpChanges = 0;
        unsigned changes = wifi::fileChanges();
        if (changes != lastModalFtpChanges) {
            lastModalFtpChanges = changes;
            for (auto &pane : panes)
                if (!pane.drive)
                    pane.reload();
        }
        // Anti-oscilação: só redesenha quando algo visível muda.
        // Os avisos do rodapé (contagem do índice, Drive, atualização) mudam a
        // cada quadro durante a indexação: entram no máximo uma vez por segundo,
        // senão a janela inteira era redesenhada sem parar.
        const std::string signature = title + "\n" + dialog.text() + "\n" +
            std::to_string(dialog.page) + "/" + std::to_string(dialog.selected) + "\n" + g_hint +
            std::to_string(wifi::activeClients()) + std::to_string(wifi::filesCompleted());
        const std::string notices = g_indexNotice + g_driveNotice + g_updateNotice;
        const u64 nowMs = progressNowMs();
        const bool noticeDue = notices != lastNotices && nowMs - lastNoticeDraw >= 1000;
        if (signature != lastDrawn || noticeDue) {
            lastDrawn = signature;
            lastNotices = notices;
            lastNoticeDraw = nowMs;
            drawMain();
            dialog.draw();
            present();
        } else {
            svcSleepThread(10000000ULL);
        }
    }
}

static bool requestExit() {
    if (g_exitDialog || g_quit) return g_quit;
    g_exitDialog = true;
    const int choice = modal("Sair do aplicativo?",
                             "Sair encerra serviços e solicita cancelamento das operações.\n"
                             "A fila local não é salva; downloads e credenciais são preservados.\n"
                             "O aplicativo aguarda o encerramento seguro.",
                             {"Cancelar", "Sair com segurança"});
    g_exitDialog = false;
    g_session.exit(choice == 1);
    if (g_quit) g_cancel = true;
    return g_quit;
}

static void message(const std::string& title, const std::string& text) {
    modal(title, text, {"OK"});
}

// Aviso de arquivo maior que 4 GiB: o formato do cartão não é detectável de
// forma confiável, então quem decide é o usuário. Cancelar é o foco inicial;
// a caixinha persiste a preferência (reativável em Sistema). O log registra
// sempre, mesmo com o aviso desativado.
static bool largeFileWarningSuppressed() {
    const auto lines = loadLines("aviso-arquivo-grande.txt");
    return !lines.empty() && sfm::largefile::parseSuppressed(lines.front());
}
static void setLargeFileWarningSuppressed(bool suppressed) {
    saveLines("aviso-arquivo-grande.txt",
              {suppressed ? "ocultar" : "mostrar"});
}
static bool g_largeApproved = false; // uma aprovação vale pela operação inteira
static bool confirmLargeFile(u64 size, const std::string& context) {
    if (!sfm::largefile::exceedsFat32(size)) return true;
    if (g_largeApproved) return true;
    const bool suppressed = largeFileWarningSuppressed();
    sfm_diag::event(sfm_diag::Level::Warning, "ARQUIVO-GRANDE", context, 0,
                    "Arquivo maior que 4 GiB (" + fmtSize(size) + "); aviso " +
                        (suppressed ? "desativado pelo usuario" : "exibido"));
    if (!sfm::largefile::shouldWarn(size, suppressed)) return true;
    bool hide = false;
    for (;;) {
        const int choice = modal(
            sfm::largefile::kTitle,
            std::string(sfm::largefile::kText) + "\nTamanho: " + fmtSize(size),
            {"Cancelar",
             std::string(hide ? "[x] " : "[ ] ") + "Não mostrar este aviso novamente",
             "Seguir mesmo assim"},
            0);
        if (choice == 1) { hide = !hide; continue; }
        if (choice == 2) {
            g_largeApproved = true;
            if (hide) setLargeFileWarningSuppressed(true);
            sfm_diag::event(sfm_diag::Level::Warning, "ARQUIVO-GRANDE", context, 0,
                            "Usuario seguiu mesmo assim");
            return true;
        }
        sfm_diag::event(sfm_diag::Level::Info, "ARQUIVO-GRANDE", context, 0,
                        "Usuario cancelou; nada foi transferido");
        return false;
    }
}
static u64 largestLocalFile(const std::string& path) {
    struct stat st;
    if (stat(path.c_str(), &st) != 0) return 0;
    if (!S_ISDIR(st.st_mode)) return st.st_size > 0 ? u64(st.st_size) : 0;
    u64 largest = 0;
    for (const auto& name : listNames(path))
        largest = std::max(largest, largestLocalFile(join(path, name)));
    return largest;
}

// progresso
static size_t g_phoneItem = 0, g_phoneTotal = 0;
static std::string g_pTitle, g_pName, g_err, g_transferContext, g_transferContextTitle;
static u64 g_pDone = 0, g_pTotal = 0, g_lastUI = 0;
static u64 g_pStartMs = 0;
static u64 g_pFilesDone = 0, g_pFilesTotal = 0;
static bool g_pCountFiles = false;
static bool g_dlActive = false, g_dlPaused = false;
// Download por torrente em andamento: X pausa sem perder o que já foi baixado.
static bool g_torrentActive = false, g_torrentPauseRequested = false;
static bool g_extractionProgressVisible = false;
static ExtractionProgress g_extractionProgress;
static int g_operationPage = 0;
struct WaitText { std::string title, primary, secondary; };
static WaitText g_waitText;
static PanelControls g_operationControls;
static gd::downloads::Status g_dlStatus;
static u64 g_dlBase = 0, g_dlOtherTotal = 0;
static u64 progressNowMs() { return armTicksToNs(armGetSystemTick()) / 1000000ULL; }
// Trava anti-descanso: impede o console de dormir durante transferência.
// Contagem de referências: travas aninhadas (FTP + transferência) não se
// desligam entre si; a última a sair restaura o descanso automático.
static int g_wakeRefs = 0;
static void wakeLockForceRelease(const char* reason) {
    if (g_wakeRefs <= 0) return;
    g_wakeRefs = 0;
    appletSetMediaPlaybackState(false);
    sfm_diag::write("ANTI-DESCANSO", std::string("liberado forcado motivo=") + reason);
}
struct WakeLock {
    explicit WakeLock(const char* what) : what_(what) {
        if (++g_wakeRefs == 1) appletSetMediaPlaybackState(true);
        sfm_diag::write("ANTI-DESCANSO", std::string("ativado contexto=") + what_ +
                                             " refs=" + std::to_string(g_wakeRefs));
    }
    ~WakeLock() { release(); }
    void release() {
        if (!held_) return;
        held_ = false;
        if (g_wakeRefs > 0 && --g_wakeRefs == 0) appletSetMediaPlaybackState(false);
        sfm_diag::write("ANTI-DESCANSO", std::string("liberado contexto=") + what_ +
                                             " refs=" + std::to_string(g_wakeRefs));
    }
    WakeLock(const WakeLock&) = delete;
    WakeLock& operator=(const WakeLock&) = delete;
    const char* what_;
    bool held_ = true;
};
struct ExtractionProgressScope {
    explicit ExtractionProgressScope(u64 total) {
        g_extractionProgressVisible = true;
        g_extractionProgress.start(total, progressNowMs());
        g_operationPage = 0;
        g_lastUI = 0;
    }
    ~ExtractionProgressScope() { g_extractionProgressVisible = false; }
};
static std::string formatDuration(u64 seconds) {
    char b[32];
    if (seconds >= 3600) snprintf(b, sizeof b, "%lluh %02llum", (unsigned long long)(seconds / 3600), (unsigned long long)((seconds / 60) % 60));
    else snprintf(b, sizeof b, "%llum %02llus", (unsigned long long)(seconds / 60), (unsigned long long)(seconds % 60));
    return b;
}
static void beginTransferProgress() {
    g_largeApproved = false;
    g_transferContext.clear();
    g_transferContextTitle.clear();
    g_progressVisible = true;
    g_operationPage = 0;
    g_pDone = 0; g_pTotal = 0; g_lastUI = 0;
    g_pFilesDone = 0; g_pFilesTotal = 0; g_pCountFiles = true;
    g_pStartMs = progressNowMs();
}
static void countLocalFiles(const std::string& path) {
    struct stat st;
    if (stat(path.c_str(), &st) != 0) return;
    if (!S_ISDIR(st.st_mode)) { ++g_pFilesTotal; return; }
    for (const auto& name : listNames(path)) countLocalFiles(join(path, name));
}


// Parar uma cópia, extração ou download longo por um B sem querer custa caro:
// com a barra de progresso na tela, pergunta antes. Esperas curtas param direto.
static void askStop() {
    if (g_cancel) return;
    if (!g_progressVisible) { g_cancel = true; return; }
    // Um + apertado durante a operação deixa o menu pendente, e modal() sairia
    // sem perguntar: segura o pendente enquanto a pergunta está na tela.
    const bool menuPending = g_session.menuPending;
    g_session.menuPending = false;
    struct Restore { bool v; ~Restore() { if (v) g_session.menuPending = true; } } restore{menuPending};
    const int choice = g_dlActive
        ? modal("Parar o download agora?", "O que já foi baixado fica guardado e continua depois, em Downloads do Google Drive.",
                {"Continuar", "Parar"}, 0)
        : modal("Parar agora?", "O que já terminou fica guardado. O item que estava pela metade é desfeito.",
                {"Continuar", "Parar"}, 0);
    if (choice == 1) g_cancel = true;
}

// ---- tela de downloads e instalações
// Imagem já no tamanho de desenho (capas da loja).
struct CoverCell {
    std::string key;
    std::vector<uint8_t> rgba;
    int w = 0, h = 0;
};
enum class TransferStep { Connect, Download, Verify, Install };
// O que a tela mostra além de g_pName/g_pDone/g_pTotal. Só a thread da UI usa.
struct Transfer {
    bool active = false, smooth = false; // smooth: o trabalho está em outra thread
    Icon icon = Icon::Torrent;
    TransferStep step = TransferStep::Download;
    std::string stage, note;
    int peers = -1, seeds = -1;  // -1 = não se aplica ou ainda não se sabe
    double speed = -1;           // -1 = medir pela diferença de g_pDone
    int64_t eta = -1;
};
static Transfer g_transfer;
static CoverCell g_transferArt; // capa do jogo baixado pela loja
struct TransferScope {
    explicit TransferScope(Icon icon) { g_transfer = {}; g_transfer.active = true; g_transfer.icon = icon; }
    ~TransferScope() { g_transfer = {}; }
};
static void drawScreenHeader(const std::string& title, const std::string& subtitle);

// Velocidade recente (média móvel) para quem não informa a própria.
static double measuredSpeed(std::vector<double>** history) {
    static u64 start = 0, lastMs = 0, lastBytes = 0;
    static double speed = 0;
    static std::vector<double> samples;
    const u64 now = progressNowMs();
    if (g_pStartMs != start || g_pDone < lastBytes) {
        start = g_pStartMs; lastMs = now; lastBytes = g_pDone;
        speed = 0;
        samples.clear();
    } else if (now - lastMs >= 500) {
        const double instant = double(g_pDone - lastBytes) * 1000.0 / double(now - lastMs);
        speed = samples.empty() ? instant : speed * 0.7 + instant * 0.3;
        samples.push_back(instant);
        if (samples.size() > 90) samples.erase(samples.begin());
        lastMs = now; lastBytes = g_pDone;
    }
    *history = &samples;
    return speed;
}

static void drawTransferScreen() {
    std::vector<double>* history = nullptr;
    const double measured = measuredSpeed(&history);
    const double speed = g_transfer.speed >= 0 ? g_transfer.speed : measured;
    const u64 frame = progressNowMs() / 120;
    const bool known = g_pTotal > 0;
    const double ratio = known ? double(std::min(g_pDone, g_pTotal)) / double(g_pTotal) : 0;
    drawScreenHeader("Downloads", g_phoneTotal ? "Item " + std::to_string(g_phoneItem) + " de " + std::to_string(g_phoneTotal)
                                  : g_pCountFiles && g_pFilesTotal
                                      ? "Item " + std::to_string(std::min(g_pFilesDone + 1, g_pFilesTotal)) + " de " + std::to_string(g_pFilesTotal)
                                      : g_pTitle);
    drawShadow(36, 104, 1208, 528, 24, 14);
    fillRound(36, 104, 1208, 528, 24, C_PANEL);
    // Capa do jogo ou ícone da origem.
    const int ax = 64, ay = 132, aw = 256, ah = 398;
    if (g_transferArt.rgba.empty()) fillRound(ax, ay, aw, ah, 20, mix(C_PANEL, C_ACC, 28));
    if (!g_transferArt.rgba.empty())
        blitRgba(ax + (aw - g_transferArt.w) / 2, ay + (ah - g_transferArt.h) / 2, g_transferArt.w, g_transferArt.h,
                 g_transferArt.w * 4, g_transferArt.rgba.data());
    else drawIcon(g_transfer.icon, ax + aw / 2 - 56, ay + ah / 2 - 56, 112);
    const int x = 352, w = 860, right = x + w;
    const auto title = wrapMeasured(g_pName.substr(0, g_pName.find('\n')), w, [](const std::string& v) { return textWidth(fL, v); });
    for (size_t i = 0; i < title.size() && i < 2; ++i)
        drawText(fL, i == 1 && title.size() > 2 ? title[i] + "…" : title[i], x, 128 + int(i) * 40, C_TXT, w, 0, false);
    // Estado atual, com o indicador girando.
    drawSpinner(x + 18, 242, 15, frame, C_ACC);
    drawText(fM, g_transfer.stage, x + 50, 226, C_ACC, w - 50);
    const size_t line = g_pName.find('\n'); // segunda linha: detalhe que o instalador informa
    drawText(fS, line == std::string::npos ? g_transfer.note : g_pName.substr(line + 1), x, 268, C_READ, w);
    // Porcentagem, baixado/total e barra.
    drawText(fXL, known ? std::to_string(int(ratio * 100)) + "%" : "—", x, 304, C_TXT);
    drawText(fM, known ? fmtSize(g_pDone) + " / " + fmtSize(g_pTotal) : g_pDone ? fmtSize(g_pDone) : "Tamanho ainda desconhecido",
             right, 318, C_READ, 560, 1);
    fillRound(x, 366, w, 22, 11, C_PAN2);
    if (known) {
        if (ratio > 0) fillRound(x, 366, std::max(22, int(w * ratio)), 22, 11, C_ACC);
    } else {
        const int segment = w / 5;
        fillRound(x + (w - segment) * std::abs(int(frame % 48) - 24) / 24, 366, segment, 22, 11, C_ACC);
    }
    int64_t eta = g_transfer.eta;
    if (eta < 0 && known && g_pTotal > g_pDone && speed >= 1024) eta = int64_t(double(g_pTotal - g_pDone) / speed);
    const std::pair<const char*, std::string> metrics[] = {
        {"Velocidade", speed >= 1 ? fmtSize(u64(speed)) + "/s" : "—"},
        {"Tempo restante", eta >= 0 ? formatDuration(u64(eta)) : known && g_pDone && speed >= 1 ? "calculando..." : "—"},
        {"Peers conectados", g_transfer.peers >= 0 ? std::to_string(g_transfer.peers) : "—"},
        {"Seeds", g_transfer.seeds >= 0 ? std::to_string(g_transfer.seeds) : "—"}};
    const int shown = g_transfer.peers >= 0 ? 4 : 2, gap = 14, cell = (w - gap * (shown - 1)) / shown;
    for (int i = 0; i < shown; ++i) {
        const int cx = x + i * (cell + gap);
        fillRound(cx, 406, cell, 82, 16, C_PAN2);
        drawText(fXS, metrics[i].first, cx + 18, 418, C_READ, cell - 36);
        drawText(fM, metrics[i].second, cx + 18, 444, C_TXT, cell - 36);
    }
    // Histórico da velocidade.
    if (history->size() >= 2) {
        const double top = std::max(1.0, *std::max_element(history->begin(), history->end()));
        const int slots = 90, n = int(history->size());
        for (int i = 0; i < n; ++i) {
            const int h = std::max(2, int((*history)[size_t(i)] / top * 30));
            fillRound(x + (slots - n + i) * w / slots, 530 - h, w / slots - 2, h, 1, mix(C_PANEL, C_ACC, 150));
        }
    }
    // Etapas do começo ao fim.
    const char* steps[] = {"Conectar", "Baixar", "Verificar", "Instalar"};
    const int current = int(g_transfer.step), sw = (1208 - 56) / 4;
    for (int i = 0; i < 4; ++i) {
        const int sx = 64 + i * sw, sy = 582;
        const Col color = i < current ? C_GRN : i == current ? C_ACC : C_PAN2;
        if (i < 3) fillRound(sx + 46 + textWidth(fS, sfm::i18n::trExact(steps[i])), sy - 1, std::max(0, sw - 62 - textWidth(fS, sfm::i18n::trExact(steps[i]))), 3, 1, i < current ? C_GRN : C_PAN2);
        fillCircle(sx + 14, sy, 14, color);
        drawText(fXS, std::to_string(i + 1), sx + 14, sy - 11, i <= current ? C_BG : C_READ, 0, 2);
        drawText(fS, steps[i], sx + 38, sy - 13, i == current ? C_TXT : C_READ);
    }
    const int cancelW = drawKeyHint("B", "Cancelar", 36, 656, C_TXT);
    drawKeyHint("ZR", "Detalhes", 36 + cancelW + 22, 656, C_TXT);
    g_operationControls = {};
    g_operationControls.cancel = {30, 648, cancelW + 12, 46};
}

static void drawProgressOverlay() {
    if (g_transfer.active) { drawTransferScreen(); return; }
    std::string body = g_pName;
    ExtractionStatus extraction;
    if (g_extractionProgressVisible) {
        extraction = g_extractionProgress.update(g_pDone, progressNowMs());
        body = "Extraído: " + fmtSize(extraction.bytes);
        if (extraction.total) body += " / " + fmtSize(extraction.total);
        if (extraction.verifying)
            body += "\nVerificando integridade...";
        else if (extraction.hasEstimate)
            body += "\nTempo restante estimado: " + formatDuration(extraction.remainingSeconds);
        else if (extraction.percent < 100)
            body += extraction.total ? "\nTempo restante: calculando..." : "\nTotal e tempo restante indisponíveis";
        if (!g_pName.empty()) body += "\n" + g_pName;
    } else if (g_pTotal) {
        body += "\n" + fmtSize(g_pDone) + " / " + fmtSize(g_pTotal);
    }
    if (!g_extractionProgressVisible && g_pCountFiles && g_pFilesTotal)
        body += "\nArquivos: " + std::to_string(g_pFilesDone) + " / " + std::to_string(g_pFilesTotal);
    if (!g_extractionProgressVisible && g_pStartMs && progressNowMs() - g_pStartMs >= 1000) {
        const u64 bytes = g_dlActive ? g_dlStatus.networkBytes : g_pDone;
        const bool moving = !g_dlActive || g_dlStatus.state == gd::downloads::State::Downloading;
        const auto speed = moving ? u64(double(bytes) * 1000 / double(progressNowMs() - g_pStartMs)) : 0;
        body += "\nVelocidade média: " + fmtSize(speed) + "/s";
        if (g_pTotal > g_pDone && speed >= 1024)
            body += " | Restante estimado: " + formatDuration((g_pTotal - g_pDone) / speed);
    }
    if (g_dlActive) {
        body += "\n" + std::string(gd::downloads::label(g_dlStatus.state)) + " | tentativa " +
                std::to_string(g_dlStatus.attempt) + "/" + std::to_string(g_dlStatus.maxAttempts);
        if (g_dlStatus.delayMs) body += " | espera " + std::to_string((g_dlStatus.delayMs + 999) / 1000) + " s";

    }
    const std::string heading = g_phoneTotal ? "Downloads  " + std::to_string(g_phoneItem) + "/" +
        std::to_string(g_phoneTotal) + "  ·  " + g_pTitle : g_pTitle;
    OperationPanel panel(heading, body);
    panel.cancellable = true; panel.quick = true;
    panel.download = g_dlActive; panel.paused = g_dlPaused;
    if (g_extractionProgressVisible) {
        panel.done = extraction.percent >= 0 ? u64(extraction.percent) : 0;
        panel.total = extraction.percent >= 0 ? 100 : 0;
        panel.percentOverride = extraction.percent;
    } else {
        panel.done = g_pDone;
        panel.total = g_pTotal;
    }
    // Sparkline de velocidade (estilo SpeedSparklineView do TorrentShopNX):
    // amostra por desenho; a janela zera quando uma operação nova começa.
    static u64 sparkOpStart = 0, sparkLastMs = 0, sparkLastBytes = 0;
    static std::vector<double> sparkSamples;
    if (g_pStartMs != sparkOpStart) {
        sparkOpStart = g_pStartMs;
        sparkLastMs = 0;
        sparkSamples.clear();
    }
    const u64 sparkNow = progressNowMs();
    if (sparkLastMs && sparkNow > sparkLastMs) {
        double inst = double(g_pDone - sparkLastBytes) * 1000.0 / double(sparkNow - sparkLastMs);
        if (inst < 0) inst = 0;
        sparkSamples.push_back(inst);
        if (sparkSamples.size() > 40) sparkSamples.erase(sparkSamples.begin());
    }
    sparkLastMs = sparkNow;
    sparkLastBytes = g_pDone;
    if (sparkSamples.size() >= 2) panel.sparkline = sparkSamples;
    panel.turn(g_operationPage); g_operationPage = int(panel.page);
    g_operationControls = panel.layout().controls;
    panel.draw(progressNowMs() / 120);
}

static void operationTouch() {
    if (!tp.released || tp.moved) return;
    switch (g_operationControls.hit(tp.x, tp.y)) {
        case PanelAction::Cancel: askStop(); break;
        case PanelAction::Pause: if (g_dlActive) g_dlPaused = !g_dlPaused; break;
        case PanelAction::Previous: --g_operationPage; break;
        case PanelAction::Next: ++g_operationPage; break;
        default: break;
    }
}

static void tickProgress(bool force = false) {
    OperationScope operation;
    u64 now = progressNowMs();
    // Capturar B em toda chamada, mesmo quando o desenho da tela é limitado a 80 ms.
    padUpdate(&pad);
    u64 down = padGetButtonsDown(&pad);
    if (down & HidNpadButton_Plus) { g_session.menu(); g_hint = "Menu disponível após encerrar esta operação"; }
    if (down & HidNpadButton_Minus)
        quickMenu(true);
    if (down & HidNpadButton_ZR)
        message("Detalhes da transferência",
                g_pTitle + "\n" +
                    (g_transferContextTitle == g_pTitle ? g_transferContext + "\n" : std::string()) +
                    g_pName + "\n" + fmtSize(g_pDone) + " / " + fmtSize(g_pTotal) + "\n" + g_dlStatus.reason);
    if (down & HidNpadButton_B) askStop();

    updateTouch();
    if (down & HidNpadButton_Left) --g_operationPage;
    if (down & HidNpadButton_Right) ++g_operationPage;
    operationTouch();
    if (g_dlActive && (down & HidNpadButton_X)) g_dlPaused = !g_dlPaused;
    if (g_torrentActive && (down & HidNpadButton_X)) g_torrentPauseRequested = true;
    // Trabalho em outra thread: animação fluida. Aqui dentro, cada quadro atrasa a cópia.
    const u64 pace = g_transfer.smooth ? 120 : 300;
    if (!force && now - g_lastUI < pace) return;
    g_lastUI = now;
    pump();
    static std::string lastProgress;
    const std::string signature = g_pTitle + "\n" + g_pName + std::to_string(g_pDone) + "/" +
        std::to_string(g_pTotal) + std::to_string(g_pFilesDone) + std::to_string(g_operationPage) +
        std::to_string(g_transfer.active ? now / pace : now / 1000) + g_transfer.stage + (g_dlPaused ? "p" : "") +
        std::to_string(g_dlStatus.attempt) + std::to_string(int(g_dlStatus.state));
    if (!force && signature == lastProgress) return;
    lastProgress = signature;
    drawProgressOverlay();
    present();
}

// ---- telas de estado: carregando, vazio, erro e concluído
enum class StateKind { Busy, Empty, Error, Done };
struct StateView {
    StateKind kind = StateKind::Busy;
    Icon icon = Icon::Store;
    std::string header, place, title, text, detail;
    u64 done = 0, total = 0; // total 0 = sem porcentagem
    std::vector<std::pair<std::string, std::string>> keys;
};
// Botão da ação principal, dentro do cartão (também por toque).
static PanelRect stateButton(const StateView& view) {
    if (view.kind == StateKind::Busy || view.keys.empty() || view.keys[0].first != "A") return {0, 0, 0, 0};
    const int width = std::max(220, textWidth(fM, sfm::i18n::tr(view.keys[0].second)) + 64);
    return {(W - width) / 2, 510, width, 54};
}
static void drawStateScreen(const StateView& view) {
    if (view.kind == StateKind::Busy) markWaiting();
    const u64 frame = progressNowMs() / 120;
    const Col tone = view.kind == StateKind::Error ? C_RED : view.kind == StateKind::Done ? C_GRN : C_ACC;
    drawScreenHeader(view.header, view.place);
    const int x = 190, y = 120, w = 900, h = 500, cx = W / 2;
    const int top = view.kind == StateKind::Busy ? y : y + 36; // sem barra, o conteúdo desce para o centro
    drawShadow(x, y, w, h, 28, 14);
    fillRound(x, y, w, h, 28, C_PANEL);
    fillCircle(cx, top + 104, 50, mix(C_PANEL, tone, 50));
    drawIcon(view.icon, cx - 30, top + 74, 60);
    if (view.kind == StateKind::Busy) drawSpinner(cx, top + 104, 70, frame, tone);
    else {
        // Selo no canto do ícone: certo, exclamação ou traço.
        const int bx = cx + 40, by = top + 142;
        fillCircle(bx, by, 20, C_PANEL);
        fillCircle(bx, by, 17, tone);
        if (view.kind == StateKind::Done) {
            drawLine(bx - 7, by, bx - 2, by + 6, 4, C_BG);
            drawLine(bx - 2, by + 6, bx + 8, by - 6, 4, C_BG);
        } else if (view.kind == StateKind::Error) {
            fillRound(bx - 2, by - 9, 4, 11, 1, C_BG);
            fillRound(bx - 2, by + 5, 4, 4, 1, C_BG);
        } else fillRound(bx - 7, by - 2, 14, 4, 1, C_BG);
    }
    drawText(fL, view.title, cx, top + 196, C_TXT, w - 80, 2);
    const int lines = drawWrapped(fS, view.text, x + 70, top + 250, w - 140, 30, C_READ, 2);
    if (view.kind == StateKind::Busy) {
        const int bx = x + 110, bw = w - 220, by = std::max(y + 370, y + 266 + lines * 30);
        fillRound(bx, by, bw, 16, 8, C_PAN2);
        if (view.total)
            fillRound(bx, by, std::max(16, int(bw * double(std::min(view.done, view.total)) / double(view.total))), 16, 8, tone);
        else {
            const int segment = bw / 5;
            fillRound(bx + (bw - segment) * std::abs(int(frame % 48) - 24) / 24, by, segment, 16, 8, tone);
        }
        if (view.total) drawText(fS, std::to_string(std::min<u64>(100, view.done * 100 / view.total)) + "%", bx + bw, by + 28, C_TXT, 0, 1);
        drawText(fS, view.detail, bx, by + 28, C_READ, bw - 90);
    } else {
        if (const PanelRect button = stateButton(view); button.w) {
            fillRound(button.x, button.y, button.w, button.h, 16, C_ACC);
            drawText(fM, view.keys[0].second, cx, button.y + 11, C_BG, button.w - 20, 2);
        }
        if (!view.detail.empty()) drawText(fXS, view.detail, cx, y + h - 40, C_READ, w - 80, 2);
    }
    int kx = 36;
    for (const auto& key : view.keys) kx += drawKeyHint(key.first, key.second, kx, 656, C_TXT) + 22;
}
// Lê A/B e o toque nas dicas do rodapé. 0 = primeira tecla, 1 = segunda, -1 = nada.
static int stateKey(const StateView& view, u64 down) {
    const PanelRect button = stateButton(view);
    if (button.w && tp.released && !tp.moved && inRect(tp.x, tp.y, button.x, button.y, button.w, button.h)) return 0;
    int kx = 36;
    for (size_t i = 0; i < view.keys.size(); ++i) {
        const int width = keyHintWidth(view.keys[i].first, view.keys[i].second);
        if (down & (view.keys[i].first == "A" ? HidNpadButton_A : HidNpadButton_B)) return int(i);
        if (tp.released && !tp.moved && inRect(tp.x, tp.y, kx - 6, 648, width + 12, 46)) return int(i);
        kx += width + 22;
    }
    return -1;
}
// Fim de uma operação, em tela cheia. Devolve a tecla escolhida (B sempre é a última).
static int resultScreen(StateKind kind, const std::string& title, const std::string& text,
                        std::vector<std::pair<std::string, std::string>> keys = {{"A", "Continuar"}},
                        const std::string& detail = "") {
    StateView view;
    view.kind = kind;
    view.icon = g_transferArt.rgba.empty() ? Icon::Install : Icon::Game;
    view.header = "Downloads";
    view.place = title;
    view.title = title;
    view.text = text;
    view.detail = detail;
    view.keys = std::move(keys);
    const int last = int(view.keys.size()) - 1;
    for (bool drawn = false;;) {
        if (!appletMainLoop()) { g_quit = true; return last; }
        padUpdate(&pad);
        updateTouch();
        const u64 down = padGetButtonsDown(&pad);
        const int key = stateKey(view, down);
        if (key >= 0) return key;
        if (down & HidNpadButton_B) return last;
        if (!drawn) { drawStateScreen(view); present(); drawn = true; }
        svcSleepThread(10000000ULL);
    }
}

// ---------------------------------------------------------------- operações

// Antes a quebra era por número de letras, o que deixava uma coluna fina
// dentro de uma janela grande. Agora a janela mede a fonte e quebra sozinha;
// as quebras de linha escritas no texto continuam valendo.
static std::string wrapText(const std::string& s, size_t) { return s; }

static void renderBusy(bool interactive) {
    OperationPanel panel(g_waitText.title, g_waitText.primary, g_waitText.secondary);
    panel.cancellable = interactive;
    panel.turn(g_operationPage); g_operationPage = int(panel.page);
    g_operationControls = panel.layout().controls;
    const u64 frame = progressNowMs() / 120;
    static std::string lastBusy;
    const std::string signature = g_waitText.title + "\n" + g_waitText.primary + "\n" +
        g_waitText.secondary + std::to_string(g_operationPage) + std::to_string(frame % 240) +
        (interactive ? "1" : "0");
    if (signature == lastBusy) return;
    lastBusy = signature;
    panel.draw(frame);
    present();
}
static void showBusy(const WaitText& text, bool interactive = false) {
    if (g_waitText.title != text.title || g_waitText.primary != text.primary || g_waitText.secondary != text.secondary)
        g_operationPage = 0;
    g_waitText = text;
    renderBusy(interactive);
}

// A UI e o Drive permanecem na mesma thread; somente FTP possui workers.
// Nunca chamar uma API Drive neste callback (evita reentrancia do OAuth/SSL).
static bool driveNetworkPump() {
    OperationScope operation;
    if (!appletMainLoop()) { g_quit = true; g_cancel = true; return false; }
    if (g_progressVisible) tickProgress();
    else {
        padUpdate(&pad);
        u64 down = padGetButtonsDown(&pad);
        if (down & HidNpadButton_Plus) { g_session.menu(); g_hint = "Menu disponível após encerrar esta operação"; }
        if (down & HidNpadButton_Minus)
            quickMenu(true);
        if (down & HidNpadButton_ZR)
            message("Detalhes da operação", g_waitText.title + "\n" + g_waitText.primary + "\n" + g_waitText.secondary + "\n" + gd::lastError());
        if (down & HidNpadButton_B) g_cancel = true;

        updateTouch();
        if (down & HidNpadButton_Left) --g_operationPage;
        if (down & HidNpadButton_Right) ++g_operationPage;
        operationTouch();
        u64 now = progressNowMs();
        if (now - g_lastUI >= 300) { g_lastUI = now; renderBusy(true); }
    }
    return !g_cancel;
}

static void startDrivePreparation() {
    gd::preparation::finish();
    if (sfm::paths::storageReady) gd::preparation::start(driveNetworkPump);
}
static bool awaitDrivePreparation() {
    if (!sfm::paths::storageReady) {
        message("Configuração protegida", "Conclua a verificação da migração em + Menu › Configurações › Sistema antes de usar o Drive.");
        return false;
    }
    if (!gd::preparation::running()) { gd::preparation::finish(); return !g_quit; }
    OperationScope operation;
    showBusy({"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."}, true);
    while (gd::preparation::running()) {
        if (!appletMainLoop()) { g_quit = true; gd::preparation::cancel(); return false; }
        padUpdate(&pad); updateTouch(); pump();
        const auto down = padGetButtonsDown(&pad);
        if ((down & HidNpadButton_B) || (tp.released && !tp.moved &&
            g_operationControls.hit(tp.x, tp.y) == PanelAction::Cancel)) {
            gd::preparation::cancel(); return false;
        }
        if (down & HidNpadButton_Plus) { g_session.menu(); return false; }
        if (down & HidNpadButton_Minus) quickMenu(true);
        if (g_quit || g_session.menuPending) return false;
        static u64 lastBusyDraw = 0;
        if (progressNowMs() - lastBusyDraw >= 120) { lastBusyDraw = progressNowMs(); renderBusy(true); }
        else svcSleepThread(10000000ULL); // sem girar a CPU à toa entre os quadros
    }
    gd::preparation::finish();
    return !g_quit && !g_session.menuPending;
}

struct LocalProgress : sfm::storage::Progress {
    bool cancelled() const override { return g_cancel; }
    void update(const std::string& name, uint64_t bytes, bool completed) override {
        g_pName = name; g_pDone += bytes;
        if (completed && g_pCountFiles) ++g_pFilesDone;
        tickProgress();
    }
};
static LocalProgress g_localProgress;
static bool copyTree(const std::string& source, const std::string& target) {
    return sfm::storage::copyTree(source, target, &g_localProgress, g_err);
}
static bool verifyTreeCopy(const std::string& source, const std::string& target) {
    return sfm::storage::verifyTreeCopy(source, target, &g_localProgress, g_err);
}
static bool removeTree(const std::string& path) {
    return sfm::storage::removeTree(path, &g_localProgress, g_err);
}

// Depois de uma extração que falhou: apaga só pastas vazias, da mais funda
// para cima. Qualquer arquivo encontrado faz a pasta (e as de cima) ficar.
static bool removeEmptyTree(const std::string& path, int depth = 0) {
    if (depth > 64) return false;
    struct stat st{};
    if (lstat(path.c_str(), &st) != 0 || !S_ISDIR(st.st_mode)) return false;
    bool empty = true;
    if (DIR* d = opendir(path.c_str())) {
        std::vector<std::string> subdirs;
        while (dirent* e = readdir(d)) {
            const std::string name = e->d_name;
            if (name == "." || name == "..") continue;
            struct stat cs{};
            const std::string child = path + "/" + name;
            if (lstat(child.c_str(), &cs) == 0 && S_ISDIR(cs.st_mode)) subdirs.push_back(child);
            else empty = false;
        }
        closedir(d);
        for (const auto& sub : subdirs)
            if (!removeEmptyTree(sub, depth + 1)) empty = false;
    } else return false;
    return empty && rmdir(path.c_str()) == 0;
}

static bool askText(const char* guide, const std::string& init, std::string& out) {
    SwkbdConfig k;
    if (R_FAILED(swkbdCreate(&k, 0))) return false;
    swkbdConfigMakePresetDefault(&k);
    swkbdConfigSetGuideText(&k, guide);
    swkbdConfigSetInitialText(&k, init.c_str());
    swkbdConfigSetStringLenMax(&k, 200);
    char buf[256] = {0};
    Result rc = swkbdShow(&k, buf, sizeof buf);
    swkbdClose(&k);
    if (R_FAILED(rc)) return false;
    out = buf;
    return !out.empty();
}

static void reloadBoth() {
    g_treeIndex.clear();g_index.invalidate(panes[active].path);g_index.invalidate(panes[1-active].path);
    g_progressVisible = false;
    // Recarregar os paineis nao deve apagar o resultado de cancelamento da operacao.
    const bool cancelled = g_cancel;
    g_cancel = false;
    // Tela única: o painel escondido não aparece nem guarda a cópia; não precisa recarregar.
    const int visible = g_viewPane >= 0 ? g_viewPane : active;
    for (int i = 0; i < 2; i++) {if (g_singlePane && i != visible) continue; panes[i].reload();if(g_cancel)break;}
    g_cancel = cancelled || g_cancel;
    refreshSpace();
}

// ---------------------------------------------------------------- Google Drive

struct Bridge : gd::Progress {
    bool restart(const std::string& reason) override {
        std::string explanation = reason == "versao-remota-alterada" ? "O arquivo mudou no Drive." : "O Drive não deixou continuar este download.";
        return modal("Não dá para continuar", explanation + "\nO que já foi baixado fica guardado. Começar de novo do zero?",
                     {"Guardar e voltar", "Começar de novo"}) == 1;
    }
    bool tick(uint64_t n) override {
        if (!g_dlActive) g_pDone += n;
        tickProgress();
        return !g_cancel;
    }
    gd::downloads::Action action() override {
        return g_cancel ? gd::downloads::Action::Cancel : g_dlPaused ? gd::downloads::Action::Pause : gd::downloads::Action::Continue;
    }
    void transfer(const gd::downloads::Status& value) override {
        g_dlStatus = value;
        g_pDone = g_dlBase + value.current;
        g_pTotal = g_dlOtherTotal + value.total;
    }
};
static Bridge g_bridge;
static int g_skipped = 0;

static bool driveLoad(Pane& p) {
    if (!awaitDrivePreparation()) return false;
    showBusy({"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."});
    gd::Item root;
    if (!p.driveRootResolved && !gd::resolveFolderIdentity(p.driveRootReference, root)) {
        sfm_diag::write("DRIVE_NAV", "etapa=resolver-raiz resultado=falha");
        message("Google Drive", "Não foi possível validar a raiz. A pasta anterior foi preservada.\n" + gd::lastError());
        return false;
    }
    const auto rootId = p.driveRootResolved ? p.driveRootId : root.id;
    const auto folderId = p.dstack.empty() ? rootId : p.dstack.back().first;
    std::vector<gd::Item> v;
    if (!gd::listFolder(folderId, v)) {
        sfm_diag::write("DRIVE_NAV", "etapa=listar-pasta resultado=falha profundidade=" + std::to_string(p.dstack.size()));
        message("Google Drive", "Não foi possível abrir a pasta. A pasta anterior foi preservada.\n" + wrapText(gd::lastError(), 52));
        return false;
    }
    std::vector<Entry> entries;
    for (const auto& it : v) {
        Entry e;
        e.name = it.name; e.id = it.id; e.key = it.id; e.dir = it.dir; e.gdoc = it.gdoc;
        e.sizeKnown = !it.gdoc; e.size = it.size; e.sizeCatalog = it.size;
        e.mtime = static_cast<time_t>(it.modified);
        entries.push_back(std::move(e));
    }
    if (!p.driveRootResolved) sfm_diag::write("DRIVE_NAV", "etapa=fixar-raiz validada=1 profundidade=0");
    p.driveRootId = rootId; p.driveRootResolved = true;
    p.items.swap(entries);
    return true;
}

// Login do acesso simplificado: código de dispositivo confirmado no celular.
static bool ensureDriveLoginSimple(bool newAccount = false) {
    if (!awaitDrivePreparation()) return false;
    OperationScope operation;
    g_cancel = false;
    if (!gd::netInit()) {
        message("Sem rede", wrapText(gd::lastError(), 52));
        return false;
    }
    if (!newAccount && gd::isLoggedIn()) return true;
    if (!gd::simpleModeAvailable()) {
        message("Conectar",
                wrapText("A conexão com o Google Drive não está disponível nesta versão.", 48));
        return false;
    }
    gd::DeviceLoginInfo info;
    showBusy({"Google Drive", "Conectar", "Gerando o código de entrada..."});
    if (!gd::deviceLoginStart(info)) {
        message("Conectar", wrapText(gd::lastError(), 52));
        return false;
    }
    bool ok = false;
    std::string lastErr;
    long lastRemaining = -1; // por sessão: primeiro desenho sempre acontece
    const auto started = std::chrono::steady_clock::now();
    for (;;) {
        if (g_quit || g_session.menuPending) break;
        if (!appletMainLoop()) { g_quit = true; break; }
        padUpdate(&pad);
        updateTouch();
        pump();
        const u64 keys = padGetButtonsDown(&pad);
        if (keys & HidNpadButton_B) break;
        const int bw = 880, bh = 520, bx = (W - bw) / 2, by = (H - bh) / 2;
        if (tp.released && !tp.moved && inRect(tp.x, tp.y, bx + bw / 2 - 150, by + bh - 76, 300, 56)) break;
        int r = gd::deviceLoginPoll();
        if (r == 1) { ok = true; break; }
        if (r == -1) { lastErr = gd::lastError(); break; }
        const long elapsed = (long)std::chrono::duration_cast<std::chrono::seconds>(
            std::chrono::steady_clock::now() - started).count();
        const long remaining = std::max(0L, (long)info.expiresIn - elapsed);
        // Código estável: redesenha só quando a contagem muda (1x/s).
        if (remaining == lastRemaining) { svcSleepThread(10000000ULL); continue; }
        lastRemaining = remaining;
        drawMain();
        fillRect(0, 0, W, H, Col{0, 0, 0, 190});
        fillRound(bx, by, bw, bh, 20, C_PANEL);
        drawText(fL, "Entrar no Google Drive", bx + 36, by + 26, C_TXT, bw - 72);
        drawWrapped(fM, "1. No celular, abra o navegador e acesse:", bx + 36, by + 88, bw - 72, 32, C_DIM);
        fillRound(bx + 36, by + 126, bw - 72, 70, 14, C_PAN2);
        drawText(textWidth(fL, info.verificationUrl) <= bw - 100 ? fL : fM, info.verificationUrl,
                 bx + bw / 2, by + 142, C_ACC, bw - 100, 2);
        drawWrapped(fM, "2. Digite este código e autorize com a sua conta Google:",
                    bx + 36, by + 212, bw - 72, 32, C_DIM);
        fillRound(bx + 36, by + 250, bw - 72, 92, 14, C_PAN2);
        drawText(fL, info.userCode, bx + bw / 2, by + 272, C_TXT, bw - 100, 2);
        drawWrapped(fS, "O aplicativo acessa a pasta \"Switch File Manager\" e os arquivos que você "
                        "liberar. Senha só no site do Google, nunca aqui.",
                    bx + 36, by + 356, bw - 72, 26, C_DIM);
        drawWrapped(fS, "O código vale por " + std::to_string(remaining / 60) + " min " +
                            std::to_string(remaining % 60) + " s. Aguardando confirmação...",
                    bx + 36, by + 410, bw - 72, 26, C_DIM);
        fillRound(bx + bw / 2 - 150, by + bh - 76, 300, 56, 14, C_PAN2);
        drawText(fM, "B  Cancelar", bx + bw / 2, by + bh - 66, C_TXT, 0, 2);
        present();
    }
    gd::deviceLoginStop();
    if (!ok && !lastErr.empty())
        message("Conectar", wrapText(lastErr, 52));
    return ok;
}

// Adicionar arquivos pré-existentes pelo Google Picker (modo simples):
// página local no celular abre a tela oficial do Google para escolher.
static bool addPickedFiles() {
    if (!awaitDrivePreparation()) return false;
    OperationScope operation;
    g_cancel = false;
    if (!gd::netInit()) {
        message("Sem rede", wrapText(gd::lastError(), 52));
        return false;
    }
    if (!gd::pickerAvailable()) {
        message("Liberar arquivos",
                wrapText("Liberar arquivos não está disponível nesta versão.", 48));
        return false;
    }
    std::string url;
    if (!gd::pickerServerStart(url)) {
        message("Liberar arquivos", wrapText(gd::lastError(), 52));
        return false;
    }
    bool ok = false;
    std::string lastErr;
    u64 lastPickerDraw = 0;
    std::string lastPickerErr;
    gd::PickerResult granted;
    for (;;) {
        if (g_quit || g_session.menuPending) break;
        if (!appletMainLoop()) { g_quit = true; break; }
        padUpdate(&pad);
        updateTouch();
        pump();
        const u64 keys = padGetButtonsDown(&pad);
        if (keys & HidNpadButton_B) break;
        const int bw = 880, bh = 520, bx = (W - bw) / 2, by = (H - bh) / 2;
        if (tp.released && !tp.moved && inRect(tp.x, tp.y, bx + bw / 2 - 150, by + bh - 76, 300, 56)) break;
        int r = gd::pickerServerPoll(granted);
        if (r == 1) { ok = true; break; }
        if (r == -2) { lastErr = gd::lastError(); break; }
        if (r == -1) lastErr = gd::lastError();
        if (progressNowMs() - lastPickerDraw < 1000 && lastErr == lastPickerErr) {
            svcSleepThread(10000000ULL); continue;
        }
        lastPickerDraw = progressNowMs(); lastPickerErr = lastErr;
        drawMain();
        fillRect(0, 0, W, H, Col{0, 0, 0, 190});
        fillRound(bx, by, bw, bh, 20, C_PANEL);
        drawText(fL, "Liberar novos arquivos", bx + 36, by + 26, C_TXT, bw - 72);
        // 0.17: QR code ao lado; o celular abre o endereço sem digitar.
        const int qrSize = 232, tw = bw - 72 - qrSize - 24;
        drawQr(url, bx + bw - 36 - qrSize, by + 84, qrSize);
        drawWrapped(fM, "1. No celular (mesmo Wi-Fi), aponte a câmera para o código ou digite:",
                    bx + 36, by + 84, tw, 30, C_READ);
        fillRound(bx + 36, by + 150, tw, 52, 14, C_PAN2);
        drawText(textWidth(fM, url) <= tw - 24 ? fM : fS, url, bx + 36 + tw / 2, by + 162, C_ACC, tw - 24, 2, false);
        drawWrapped(fM, "2. Toque em Escolher arquivos e selecione no Google Drive.",
                    bx + 36, by + 216, tw, 30, C_READ);
        drawWrapped(fS, "3. Se o celular mostrar uma página de erro no fim, copie o endereço dela e cole na página.",
                    bx + 36, by + 270, tw, 26, C_READ);
        drawWrapped(fS, "Só os arquivos escolhidos ficam acessíveis neste aplicativo. "
                        "Senha só no site do Google, nunca aqui.",
                    bx + 36, by + 352, bw - 72, 26, C_DIM);
        if (!lastErr.empty())
            drawText(fS, "Último erro: " + lastErr, bx + 36, by + 406, C_RED, bw - 72, 0, false);
        fillRound(bx + bw / 2 - 150, by + bh - 76, 300, 56, 14, C_PAN2);
        drawText(fM, "B  Cancelar", bx + bw / 2, by + bh - 66, C_TXT, 0, 2);
        present();
    }
    gd::pickerServerStop();
    if (ok) {
        std::string text = granted.added == 1
            ? "1 arquivo liberado. Ele já aparece no painel do Google Drive."
            : std::to_string(granted.added) + " arquivos liberados. Eles já aparecem no painel do Google Drive.";
        if (granted.skipped > 0)
            text += "\n" + std::to_string(granted.skipped) +
                    " não puderam ser confirmados e foram ignorados.";
        message("Liberar arquivos", wrapText(text, 48));
    } else if (!lastErr.empty()) {
        message("Liberar arquivos", wrapText(lastErr, 52));
    }
    return ok;
}

// Primeira conexão: oferece liberar arquivos uma única vez (marca persistente).
static void offerFirstDriveFiles() {
    if (!loadLines("drive-primeira-liberacao.txt").empty()) return;
    // Marca gravada (com fsync) antes de mostrar: cancelar/"Depois" conta
    // como oferecido e não repete a oferta na próxima conexão.
    if (!saveLines("drive-primeira-liberacao.txt", {"ofertado"}))
        sfm_diag::write("DRIVE", "etapa=marca-primeira-liberacao resultado=falha");
    const int choice = modal("Escolha seus arquivos",
        wrapText("Sua pasta do aplicativo foi criada no Google Drive. Só aparecem aqui os "
                 "arquivos enviados pelo aplicativo e os que você liberar. Quer liberar "
                 "arquivos do seu Drive agora? Você pode fazer isso depois em "
                 "Liberar novos arquivos.", 44),
        {"Liberar arquivos", "Depois"});
    if (choice == 0) addPickedFiles();
}
static void toggleDrive(bool fromShortcut = false) {
    Pane& p = panes[active];
    // Guarda a vista atual para voltar exatamente onde estava.
    Pane::SavedView& current = p.drive ? p.driveView : p.sdView;
    current.path = p.path; current.dstack = p.dstack;
    current.cur = p.cur; current.scroll = p.scroll; current.filter = p.filter;
    current.visited = true;
    if (p.drive) {
        p.drive = false;
        p.dstack.clear();
        p.path = p.sdView.visited ? p.sdView.path : "sdmc:/";
        p.cur = p.sdView.cur; p.scroll = p.sdView.scroll; p.filter = p.sdView.filter;
        p.reload();
        return;
    }
    if (!gd::isLoggedIn()) {
        if (fromShortcut) {
            g_hint = "Drive desconectado: aperte − e toque em Google Drive.";
            return;
        }
        if (!ensureDriveLoginSimple()) return;
    }
    Pane next = p;
    next.drive = true;
    next.dstack = p.driveView.visited ? p.driveView.dstack
                                      : std::vector<std::pair<std::string, std::string>>{};
    next.cur = p.driveView.cur; next.scroll = p.driveView.scroll;
    next.filter = p.driveView.filter;
    {
        std::string rootRef;
        if (!gd::ensureAppFolder(rootRef)) {
            message("Google Drive", wrapText(gd::lastError(), 52));
            return;
        }
        next.driveRootReference = rootRef;
    }
    next.driveRootResolved = false; next.driveRootId.clear(); next.rootBoundaryLogged = false;
    next.setDrivePath();
    g_cancel = false;
    if (next.reload()) p = std::move(next);
}

// Preflight: calcula o total antes do download e falha de forma explícita
// quando a listagem do Drive não está completa. Não modifica arquivos locais.
static bool scanDriveTree(const Entry& e, int depth, std::set<std::string>& seen) {
    if (g_cancel) { g_err = "Operação cancelada durante a análise do Drive."; return false; }
    if (e.gdoc) return true; // formatos nativos Google não são exportados nesta versão
    if (!e.dir) {
        if (UINT64_MAX - g_pTotal < e.size) { g_err = "Tamanho total excede o limite."; return false; }
        g_pTotal += e.size;
        ++g_pFilesTotal;
        return true;
    }
    if (depth > 20) { g_err = "Pasta do Drive excede 20 níveis."; return false; }
    if (e.id.empty() || !seen.insert(e.id).second) {
        g_err = "Pasta repetida ou identificador inválido no Drive."; return false;
    }
    std::vector<gd::Item> items;
    if (!gd::listFolder(e.id, items)) {
        g_err = "Falha ao listar " + e.name + ": " + gd::lastError();
        seen.erase(e.id);
        return false;
    }
    for (const auto& it : items) {
        Entry child;
        child.name = it.name; child.id = it.id; child.dir = it.dir;
        child.gdoc = it.gdoc; child.size = it.size;
        if (!scanDriveTree(child, depth + 1, seen)) { seen.erase(e.id); return false; }
    }
    seen.erase(e.id);
    return true;
}

// baixa um item (arquivo ou pasta) do Drive para dentro de dstDir
static bool dlTree(const Entry& e, const std::string& dstDir, std::string& outPath, int depth) {
    if (g_cancel) return false;
    if (e.gdoc) { g_skipped++; return true; }
    g_pName = e.name;
    std::string dst = uniqueName(join(dstDir, safeName(e.name)));
    if (depth == 0) outPath.clear();
    if (e.dir) {
        if (depth > 20) { g_err = "Pasta do Drive excede 20 níveis."; return false; }
        if (mkdir(dst.c_str(), 0777) != 0) {
            g_err = "Não foi possível criar pasta no SD: " + dst;
            return false;
        }
        if (depth == 0) outPath = dst;  // somente a pasta que este pedido conseguiu criar
        std::vector<gd::Item> v;
        if (!gd::listFolder(e.id, v)) { g_err = gd::lastError(); return false; }
        for (auto& it : v) {
            Entry c;
            c.name = it.name;
            c.id = it.id;
            c.dir = it.dir;
            c.gdoc = it.gdoc;
            c.size = it.size;
            std::string tmp;
            if (!dlTree(c, dst, tmp, depth + 1)) return false;
        }
        return true;
    }
    if (!confirmLargeFile(e.size, "download-drive")) {
        g_err = "Download cancelado no aviso de arquivo maior que 4 GiB.";
        return false;
    }
    gd::Item it;
    it.id = e.id;
    it.name = e.name;
    it.size = e.size;
    g_dlBase = g_pDone; g_dlOtherTotal = g_pTotal >= e.size ? g_pTotal - e.size : 0;
    g_dlActive = true; g_dlPaused = false;
    bool downloaded = gd::downloadFile(it, dst, &g_bridge);
    g_dlActive = false; g_dlPaused = false;
    if (!downloaded) { g_err = gd::lastError(); return false; }
    if (g_pCountFiles) ++g_pFilesDone;
    return true;
}

// envia um item (arquivo ou pasta) do cartão SD para a pasta parentId do Drive
static bool ulTree(const std::string& src, const std::string& parentId) {
    if (g_cancel) return false;
    g_pName = baseName(src);
    if (isDir(src)) {
        std::string nid;
        if (!gd::createFolder(parentId, baseName(src), nid)) { g_err = gd::lastError(); return false; }
        // Uma subpasta ilegível interrompe o envio com erro: nunca sobe "pela metade" dizendo que deu certo.
        std::vector<std::string> names;
        if (!sfm::storage::readDirectory(src, names, g_err)) return false;
        for (auto& n : names)
            if (!ulTree(join(src, n), nid)) return false;
        return true;
    }
    if (!gd::uploadFile(src, parentId, baseName(src), &g_bridge)) { g_err = gd::lastError(); return false; }
    if (g_pCountFiles) ++g_pFilesDone;
    return true;
}

// ---------------------------------------------------------------- ZIP

struct ZBridge : zx::Progress {
    bool tick(uint64_t n, const char* name) override {
        g_pDone += n;
        g_pName = name ? name : "";
        tickProgress();
        return !g_cancel;
    }
};
static ZBridge g_zbridge;

static bool endsWithZip(const std::string& n) {
    return n.size() > 4 && lower(n.substr(n.size() - 4)) == ".zip";
}

static std::string stemOf(const std::string& n) {
    std::string t = n;
    size_t d = t.find_last_of('.');
    if (d != std::string::npos && d > 0) t = t.substr(0, d);
    return t;
}

static void focusOn(const std::string& parent, const std::string& name) {
    for (int i = 0; i < 2; i++)
        if (!panes[i].drive && panes[i].path == parent) panes[i].reload(name);
}

// Teclado de senha do sistema (o texto digitado aparece como pontos).
static bool readArchivePassword(char (&buffer)[256], const char* guide) {
    SwkbdConfig keyboard;
    if (R_FAILED(swkbdCreate(&keyboard, 0))) return false;
    swkbdConfigMakePresetPassword(&keyboard);
    swkbdConfigSetGuideText(&keyboard, guide);
    swkbdConfigSetStringLenMax(&keyboard, 127);
    const auto rc = swkbdShow(&keyboard, buffer, sizeof buffer);
    swkbdClose(&keyboard);
    return R_SUCCEEDED(rc) && buffer[0] != 0;
}
static void wipe(std::string& secret) {
    for (auto& c : secret) static_cast<volatile char&>(c) = 0;
    secret.clear();
}
// Pede a senha até conferir. check: 1 confere, 0 senha errada, -1 outro erro
// (a própria verificação já explicou). false = a pessoa desistiu.
static bool askArchivePassword(const char* guide, const std::function<int(const std::string&)>& check, std::string& out) {
    for (;;) {
        char buffer[256] = {0};
        if (!readArchivePassword(buffer, guide)) return false;
        std::string password = buffer;
        for (size_t i = 0; i < sizeof buffer; ++i) static_cast<volatile char*>(buffer)[i] = 0;
        showBusy({"Senha", "Conferindo a senha", "Isso pode levar alguns segundos."});
        const int result = check(password);
        if (result == 1) { out = password; wipe(password); return true; }
        wipe(password);
        if (result < 0 || g_quit) return false;
        if (modal("Senha incorreta", "A senha não confere. Confira maiúsculas, minúsculas e acentos.",
                  {"Cancelar", "Tentar de novo"}, 1) != 1)
            return false;
    }
}

static bool doExtractZip(const std::string& zipPath, const std::string& destParent) {
    g_treeIndex.clear();g_index.invalidate(panes[active].path);g_index.invalidate(panes[1-active].path);
    zx::Info info;
    if (!zx::inspect(zipPath, info)) { message("ZIP", wrapText(zx::lastError(), 52)); return false; }
    refreshSpace();
    if (g_total > 0 && info.totalBytes > g_free) {
        message("Espaço insuficiente", wrapText("A extração precisa de " + fmtSize(info.totalBytes) +
            ", mas há " + fmtSize(g_free) + " livres no cartão.\nLibere espaço e tente novamente.", 52));
        return false;
    }
    g_largeApproved = false;
    if (!confirmLargeFile(info.maxFileBytes, "extracao-zip")) return false;
    std::string password;
    if (info.encrypted) {
        const int choice = modal("ZIP com senha", "Este ZIP tem arquivos protegidos por senha.",
                                 {"Cancelar", "Digitar a senha", "Extrair só os que não têm senha"}, 1);
        if (choice <= 0) return false;
        if (choice == 1 &&
            !askArchivePassword("Senha do arquivo ZIP", [&](const std::string& pw) { return zx::checkPassword(zipPath, pw) == 0 ? 0 : 1; }, password))
            return false;
    }
    std::string dest = uniqueName(join(destParent, safeName(stemOf(baseName(zipPath)))));
    g_cancel = false;
    g_pTitle = "Extraindo...";
    g_pDone = 0;
    g_pTotal = info.totalBytes;
    g_pName = baseName(zipPath);
    ExtractionProgressScope extractionProgress(g_pTotal);
    tickProgress(true);
    int skipped = 0;
    bool destinationCreated = false;
    bool ok = zx::extract(zipPath, dest, &g_zbridge, skipped, &destinationCreated, password);
    wipe(password);
    std::string err = zx::lastError();
    if (!ok && zx::lastWrongPassword()) err = "A senha não confere com os arquivos do ZIP. Nada foi perdido: tente de novo com a senha certa.";
    if (ok && !g_cancel && skipped == 0 && g_pTotal > 0 && g_pDone == g_pTotal) {
        g_extractionProgress.verified(g_pDone);
        drawProgressOverlay();
        present();
    }
    if (!ok && destinationCreated) {
        // Não apagar recursivamente: pode haver itens concluídos ou dados de outro produtor.
        // rmdir só remove a raiz se estiver vazia; arquivos nunca são apagados aqui.
        if (!removeEmptyTree(dest))
            err += " Pasta parcial preservada em: " + dest;
    }
    reloadBoth();
    if (ok) focusOn(destParent, baseName(dest));
    if (!ok) message(g_cancel ? "Cancelado" : "Erro ao extrair", wrapText(g_cancel ? std::string("A extração foi cancelada. ") + err : err, 52));
    else if (skipped > 0)
        message("Concluído", std::to_string(skipped) + " item(ns) foram ignorados\n(caminho inseguro, senha ou formato não suportado).");    return ok;
}

static void doCompressZip(int level) {
    g_treeIndex.clear();g_index.invalidate(panes[active].path);g_index.invalidate(panes[1-active].path);
    Pane& p = panes[active];
    if (p.drive) { message("ZIP", "Compactar só funciona com arquivos do cartão SD.\nBaixe os arquivos primeiro."); return; }
    auto sel = selection(p);
    if (sel.empty()) return;
    std::vector<std::string> paths;
    for (auto& e : sel) paths.push_back(join(p.path, e.name));
    std::string base = sel.size() == 1 ? sel[0].name : std::string("Arquivos");
    if (sel.size() == 1 && !sel[0].dir) base = stemOf(base);
    std::string zipPath = uniqueName(join(p.path, safeName(base) + ".zip"));
    g_cancel = false;
    g_pTitle = "Compactando...";
    g_pDone = 0;
    g_pTotal = 0;
    for (auto& e : sel) g_pTotal += treeSize(join(p.path, e.name));
    g_pName = baseName(zipPath);
    tickProgress(true);
    bool ok = zx::compress(paths, zipPath, level, &g_zbridge);
    std::string err = zx::lastError();
    reloadBoth();
    if (ok) focusOn(p.path, baseName(zipPath));
    else if (g_cancel)
        message("Cancelado", err.find("não removido") != std::string::npos
                                 ? "A compactação foi cancelada. " + err
                                 : std::string("A compactação foi cancelada. O ZIP incompleto foi apagado."));
    else message("Erro ao compactar", err);
}

// ---------------------------------------------------------------- 7z
namespace sz = sfm::sevenz;

// Abre o 7z pedindo a senha quando a lista de nomes é protegida.
static bool open7z(const std::string& path, sz::Info& info, std::string& password) {
    std::string error;
    showBusy({"7z", "Lendo o arquivo", baseName(path)});
    sz::Status st = sz::inspect(path, "", info, error);
    if (st == sz::Status::NeedPassword) {
        modal("7z com senha", "Este 7z protege até a lista de arquivos. Digite a senha para continuar.", {"OK"}, 0);
        const bool ok = askArchivePassword("Senha do arquivo 7z", [&](const std::string& pw) {
            st = sz::inspect(path, pw, info, error);
            return st == sz::Status::Ok ? 1 : st == sz::Status::WrongPassword ? 0 : -1;
        }, password);
        if (!ok) {
            if (st != sz::Status::WrongPassword && st != sz::Status::NeedPassword && st != sz::Status::Ok)
                message("7z", wrapText(error, 52));
            return false;
        }
    } else if (st != sz::Status::Ok) {
        message("7z", wrapText(error, 52));
        return false;
    }
    if (!info.supported) { message("7z", wrapText(error, 52)); wipe(password); return false; }
    return true;
}

// "nome.7z.002", ".003"...: parte do meio de um 7z dividido.
static bool isLaterSevenZipPart(const std::string& name) {
    if (name.size() < 8) return false;
    std::string tail = name.substr(name.size() - 7);
    for (auto& c : tail) c = char(tolower(static_cast<unsigned char>(c)));
    return tail.compare(0, 4, ".7z.") == 0 && isdigit(static_cast<unsigned char>(tail[4])) &&
           isdigit(static_cast<unsigned char>(tail[5])) && isdigit(static_cast<unsigned char>(tail[6])) &&
           tail.compare(4, 3, "001") != 0;
}

static bool doExtract7z(const std::string& path, const std::string& destParent) {
    g_treeIndex.clear(); g_index.invalidate(panes[active].path); g_index.invalidate(panes[1 - active].path);
    sz::Info info;
    std::string password, error;
    if (!open7z(path, info, password)) return false;
    refreshSpace();
    if (g_total > 0 && info.totalBytes > g_free) {
        wipe(password);
        message("Espaço insuficiente", wrapText("A extração precisa de " + fmtSize(info.totalBytes) +
            ", mas há " + fmtSize(g_free) + " livres no cartão.\nLibere espaço e tente novamente.", 52));
        return false;
    }
    g_largeApproved = false;
    if (!confirmLargeFile(info.maxFileBytes, "extracao-7z")) { wipe(password); return false; }
    if (info.encrypted && password.empty()) {
        modal("7z com senha", "Os arquivos deste 7z são protegidos por senha.", {"OK"}, 0);
        if (!askArchivePassword("Senha do arquivo 7z", [&](const std::string& pw) {
                const sz::Status st = sz::checkPassword(path, pw, error);
                if (st == sz::Status::Ok) return 1;
                if (st == sz::Status::WrongPassword) return 0;
                message("7z", wrapText(error, 52));
                return -1;
            }, password))
            return false;
    }
    std::string name = baseName(path);
    std::string lower = name;
    for (auto& c : lower) c = char(tolower(static_cast<unsigned char>(c)));
    // "Jogo.7z.001" vira a pasta "Jogo" (as outras partes são lidas junto).
    if (lower.size() > 7 && lower.compare(lower.size() - 7, 7, ".7z.001") == 0) name.resize(name.size() - 7);
    else name = stemOf(name);
    std::string dest = uniqueName(join(destParent, safeName(name)));
    g_cancel = false;
    g_pTitle = "Extraindo...";
    g_pDone = 0;
    g_pTotal = info.totalBytes;
    g_pName = baseName(path);
    ExtractionProgressScope extractionProgress(g_pTotal);
    tickProgress(true);
    int skipped = 0;
    bool destinationCreated = false;
    const sz::Status st = sz::extract(path, dest, password, &g_zbridge, skipped, error, &destinationCreated);
    wipe(password);
    const bool ok = st == sz::Status::Ok;
    if (ok && skipped == 0 && g_pTotal > 0 && g_pDone == g_pTotal) {
        g_extractionProgress.verified(g_pDone);
        drawProgressOverlay();
        present();
    }
    if (!ok && destinationCreated && !removeEmptyTree(dest))
        error += " Os arquivos já extraídos ficaram em: " + dest;
    reloadBoth();
    if (ok) focusOn(destParent, baseName(dest));
    if (!ok) message(st == sz::Status::Cancelled ? "Cancelado" : "Erro ao extrair",
                     wrapText(st == sz::Status::Cancelled ? "A extração foi cancelada. " + error : error, 52));
    else if (skipped > 0)
        message("Concluído", std::to_string(skipped) + " item(ns) com caminho inseguro foram ignorados.");
    return ok;
}

static void show7zInfo(const std::string& path) {
    sz::Info info;
    std::string password;
    if (!open7z(path, info, password)) return;
    wipe(password);
    message(baseName(path), "Arquivos: " + std::to_string(info.files) + "\nPastas: " + std::to_string(info.dirs) +
            "\nTamanho descompactado: " + fmtSize(info.totalBytes) +
            (info.dictionaryBytes ? "\nMemória para descompactar: " + fmtSize(info.dictionaryBytes) : std::string()) +
            (info.headerEncrypted ? "\nProtegido por senha, inclusive os nomes."
                                  : info.encrypted ? "\nArquivos protegidos por senha." : std::string()));
}

static void showZipInfo(const std::string& zipPath) {
    zx::Info info;
    if (!zx::inspect(zipPath, info)) { message("ZIP", wrapText(zx::lastError(), 52)); return; }
    message(baseName(zipPath), "Arquivos: " + std::to_string(info.files) + "\nPastas: " + std::to_string(info.dirs) +
                                  "\nTamanho descompactado: " + fmtSize(info.totalBytes) + (info.encrypted ? "\nContém itens com senha." : ""));
}


#ifdef SFM_WITH_RAR
static bool endsWithRar(const std::string& n) {
    return n.size() > 4 && lower(n.substr(n.size() - 4)) == ".rar";
}
static bool readRarPassword(char (&buffer)[256]) { return readArchivePassword(buffer, "Senha do arquivo RAR"); }
struct RarPassword {
    char buffer[256]{};
    ~RarPassword() {
        for (size_t i = 0; i < sizeof buffer; ++i) static_cast<volatile char*>(buffer)[i] = 0;
    }
};
static void openLocalRar(const std::string& source, const std::string& current) {
    if (source.compare(0, 6, "sdmc:/") != 0 || current.compare(0, 6, "sdmc:/") != 0) return;
    namespace rar = sfm::rar;
    const std::string file = baseName(source);
    g_cancel = false;
    g_pTitle = "Verificando arquivo RAR...";
    g_pName = file;
    g_pTotal = g_pDone = 0;
    g_pCountFiles = false;
    tickProgress(true);
    const auto info = rar::inspect(source, +[](void*) {
        tickProgress();
        return !g_cancel && !g_quit && !g_session.menuPending;
    });
    if (g_quit || g_session.menuPending || info.status == rar::Status::Cancelled) return;
    const bool hidden = info.status == rar::Status::PasswordRequired;
    if (!hidden && info.status != rar::Status::Ok) {
        message("RAR", info.status == rar::Status::NotFirstPart ?
            "Este RAR está dividido em partes. Abra a primeira parte (\"part1\" ou \"part01\", ou o .rar ao lado dos .r00)." :
            info.status == rar::Status::MissingPart ?
            "Falta uma parte deste RAR. Coloque todas as partes na mesma pasta e abra a primeira." :
            info.status == rar::Status::Unsupported ?
            "Esta variante do RAR não é compatível com esta compilação." :
            "Não foi possível ler o índice do RAR. A proteção por senha não foi confirmada.");
        return;
    }
    const std::string details = hidden ? "Índice protegido por senha." :
        std::string(info.multipart ? "RAR em várias partes (todas na mesma pasta).\n" : "") +
        (info.encrypted ? "Conteúdo protegido por senha.\n" : "Proteção por senha não detectada no índice.\n") +
        std::string("Tamanho extraído: ") + fmtSize(info.bytes) + "\nArquivos: " + std::to_string(info.files);
    const int action = g_singlePane ? modal("Arquivo RAR", file + "\n" + details, {"Cancelar", "Extrair aqui"}, 0)
                                    : modal("Arquivo RAR", file + "\n" + details,
                                            {"Cancelar", "Extrair aqui", "Extrair no outro painel"}, 0);
    if (action < 1 || action > 2 || g_quit || g_session.menuPending) return;
    g_largeApproved = false;
    if (!hidden && !confirmLargeFile(info.maxFileBytes, "extracao-rar")) return;
    const auto& other = panes[1 - active];
    if (action == 2 && (other.drive || other.path.compare(0, 6, "sdmc:/") != 0)) {
        message("RAR", "Escolha uma pasta do cartão SD no outro painel.");
        return;
    }
    const std::string destParent = action == 1 ? current : other.path;
    const std::string destName = baseName(uniqueName(join(destParent, safeName(stemOf(file)))));
    RarPassword password;
    const bool needsPassword = hidden || info.encrypted;
    if (needsPassword && !readRarPassword(password.buffer)) return;
    if (g_quit || g_session.menuPending) return;
    sfm::restore::Result result;
    {
        ExtractionProgressScope progress(info.bytes);
        g_cancel = false;
        g_pTitle = "Extraindo...";
        g_pName = file;
        g_pTotal = info.bytes;
        g_pDone = 0;
        result = restoreRar(source, destParent, destName, needsPassword ? password.buffer : nullptr,
            info.bytes, progressNowMs, +[](sfm::ui::ExtractionStatus status, void*) {
                g_pDone = status.bytes;
                if (status.percent == 100) {
                    g_extractionProgress.verified(status.bytes);
                    drawProgressOverlay();
                    present();
                } else tickProgress();
                return !g_cancel && !g_quit && !g_session.menuPending;
            }, nullptr);
    }
    if (g_quit || g_session.menuPending) return;
    reloadBoth();
    switch (result) {
        case sfm::restore::Result::Ok:
            focusOn(destParent, destName);
            message("Extração concluída", destName); break;
        case sfm::restore::Result::Cancelled:
            message("Cancelado", "Nenhuma pasta final foi publicada."); break;
        case sfm::restore::Result::Password:
            message("Senha não aceita", "Confira a senha e tente extrair novamente."); break;
        case sfm::restore::Result::Unsupported:
            message("RAR não compatível", "Confira a variante, o tamanho e o tipo de senha. Em RAR dividido, abra a primeira parte."); break;
        case sfm::restore::Result::MissingPart:
            message("Falta uma parte", "Coloque todas as partes do RAR na mesma pasta e extraia de novo."); break;
        case sfm::restore::Result::Busy:
            message("Destino já existe", "Nenhuma pasta existente foi substituída."); break;
        case sfm::restore::Result::Io:
            message("Erro ao gravar", "Confira o espaço livre e o cartão SD."); break;
        default:
            message("Erro ao extrair", "Confira a integridade do arquivo RAR."); break;
    }
}
#endif

// ---------------------------------------------------------------- propriedades e espaço

struct TreeInfo {
    u64 bytes = 0;
    u64 files = 0;
    u64 dirs = 0;
    bool cached = false;
    int64_t modified=0,contentModified=0,checked=0;bool indexed=false;
};

static sfm::storage::TreeSize indexedSize(const std::string& path) {
    if(g_index.configured()){sfm::storage::PersistentIndex::Record r;if(!wifi::running()&&g_index.lookup(path,r)){r.size.cached=true;return r.size;}sfm::storage::TreeSize out;out.state=g_index.error()?sfm::storage::TreeState::Error:sfm::storage::TreeState::Calculating;out.error=g_index.error();return out;}
    if(g_cancel||g_quit||g_session.menuPending){sfm::storage::TreeSize r;r.state=sfm::storage::TreeState::Cancelled;r.error=ECANCELED;return r;}
    g_pTitle="Indexando tamanhos";g_pTotal=0;g_pDone=0;g_pFilesTotal=0;g_pFilesDone=0;
    auto result=g_treeIndex.get(path,[](const sfm::storage::TreeSize &r){
        g_pName="Itens lidos: "+std::to_string(r.visited);g_pDone=r.bytes;g_pFilesDone=r.files;
        tickProgress(true);return !g_cancel && !g_quit && !g_session.menuPending;
    },wifi::running() || g_dlActive);
    g_progressVisible=false;return result;
}
static bool calcTree(const std::string& p, TreeInfo& t, int) {
    auto r=indexedSize(p);
    sfm::storage::PersistentIndex::Record meta;if(g_index.lookup(p,meta)){t.indexed=true;t.modified=meta.modified;t.contentModified=std::max(t.contentModified,meta.contentModified);t.checked=meta.checked;}
    if(r.state!=sfm::storage::TreeState::Valid){if(r.error)sfm_diag::event(sfm_diag::Level::Warning,"INDEX","calculo-tamanho",r.error,"Total nao confirmado");g_err=r.state==sfm::storage::TreeState::Calculating?"Os tamanhos ainda estão sendo conferidos. Tente de novo em instantes.":r.state==sfm::storage::TreeState::Cancelled?"Cálculo cancelado; sem total final.":"Não foi possível confirmar o tamanho total desta pasta.";return false;}
    if(r.bytes>UINT64_MAX-t.bytes||r.files>UINT64_MAX-t.files||r.dirs>UINT64_MAX-t.dirs){g_err="Total excede 64 bits";return false;}
    t.bytes+=r.bytes;t.files+=r.files;t.dirs+=r.dirs;t.cached|=r.cached;return true;
}

static std::string fmtDate(time_t tt) {
    if (tt <= 0) return "-";
    struct tm* lt = localtime(&tt);
    if (!lt) return "-";
    char b[32];
    strftime(b, sizeof b, "%d/%m/%Y %H:%M", lt);
    return b;
}

// texto da janela de propriedades (separado para facilitar testes)
static std::string propsText(const std::vector<Entry>& sel, const TreeInfo& t, const std::string& where) {
    int selDirs = 0;
    for (auto& e : sel) if (e.dir) selDirs++;
    std::string r;
    if (sel.size() == 1) r += std::string("Tipo: ") + (sel[0].dir ? "Pasta" : "Arquivo") + "\n";
    else r += "Itens selecionados: " + std::to_string(sel.size()) + "\n";
    r += "Tamanho: " + fmtSize(t.bytes);
    if (t.bytes >= 1024) r += " (" + std::to_string((unsigned long long)t.bytes) + " bytes)";
    r += "\n";
    if (selDirs > 0 || sel.size() > 1)
        r += "Conteúdo: " + std::to_string((unsigned long long)t.files) + " arquivo(s) e " +
             std::to_string((unsigned long long)(t.dirs >= (u64)selDirs ? t.dirs - selDirs : 0)) + " pasta(s)\n";
    if (sel.size() == 1) r += "Modificado: " + fmtDate(sel[0].mtime) + "\n";
    r += "Estado: válido; " + std::string(t.indexed ? "índice local conferido nesta execução" : t.cached ? "resultado guardado (até 5 s)" : "varredura atual") + "\n";
    if(t.indexed){r+="Data própria: "+(t.modified?fmtDate(t.modified):std::string("indisponível"))+"\n";r+="Última alteração de conteúdo (calculada): "+(t.contentModified?fmtDate(t.contentModified):std::string("indisponível"))+"\n";r+="Última conferência: "+fmtDate(t.checked)+"\n";}
    r += "Local: " + where;
    return r;
}

static void doProperties(bool current = false) {
    Pane& p = panes[active];
    auto sel = selection(p);
    if(current){Entry e;e.name=p.path;e.dir=true;e.key=p.path;sel={e};}
    if (sel.empty()) return;
    std::string title = sel.size() == 1 ? sel[0].name : std::to_string(sel.size()) + " itens";
    if (p.drive) {
        if (sel.size() == 1 && !sel[0].dir)
            message(title, std::string("Tipo: Arquivo") + (sel[0].gdoc ? " nativo do Google" : "") + "\nTamanho: " + fmtSize(sel[0].size) + "\nLocal: " + p.path);
        else
            message(title, "O tamanho de pastas do Google Drive não é calculado aqui.\nLocal: " + p.path);
        return;
    }
    g_cancel = false;
    g_pTitle = "Calculando...";
    g_pDone = 0;
    g_pTotal = 0;
    g_pName = title;
    tickProgress(true);
    TreeInfo t;
    for (auto& e : sel) {
        if (!calcTree(current?p.path:join(p.path, e.name), t, 0)) {
            message("Cálculo não concluído", g_err);
            return;
        }
    }
    message(title, propsText(sel, t, p.path));
}

static void doSpaceAnalyzer() {
    Pane& p = panes[active];
    if (p.drive) { message("Espaço ocupado", "O analisador funciona somente no cartão SD."); return; }
    g_cancel = false;
    g_pTitle = "Analisando o espaço...";
    g_pDone = 0;
    g_pTotal = 0;
    g_pName = p.path;
    tickProgress(true);
    TreeInfo overall; if(!calcTree(p.path,overall,0)){message("Índice não concluído",g_err);return;}
    std::vector<std::pair<u64, std::string>> v;
    u64 total = 0;
    std::vector<std::string> names;
    DIR *dir=opendir(p.path.c_str());int readError=dir?0:errno;
    if(dir){for(;;){errno=0;auto e=readdir(dir);if(!e){readError=errno;break;}std::string n=e->d_name;if(n!="."&&n!="..")names.push_back(n);}if(closedir(dir)!=0&&!readError)readError=errno;}
    if(readError){g_treeIndex.invalidate(p.path);sfm_diag::event(sfm_diag::Level::Warning,"INDEX","listar-pasta",readError,"Analise nao concluida"),message("Análise não concluída","Não foi possível ler esta pasta do cartão.");return;}
    for (auto& n : names) {
        TreeInfo t;
        if (!calcTree(join(p.path, n), t, 0)) {
            message("Análise não concluída", g_err);
            return;
        }
        v.push_back(std::make_pair(t.bytes, n));
        if(t.bytes>UINT64_MAX-total){message("Erro", "Total excede 64 bits");return;}
        total += t.bytes;
    }
    if (v.empty()) { message("Espaço ocupado", "Esta pasta está vazia."); return; }
    std::sort(v.begin(), v.end(), [](const std::pair<u64, std::string>& a, const std::pair<u64, std::string>& b) { return a.first > b.first; });
    std::vector<std::string> opts;
    size_t shown = std::min<size_t>(v.size(), 9);
    for (size_t i = 0; i < shown; i++) {
        int pct = total > 0 ? (int)((long double)v[i].first * 100 / total) : 0;
        opts.push_back(sfm::i18n::literal(fmtSize(v[i].first) + " (" + std::to_string(pct) + "%)  " + v[i].second));
    }
    int r = modal("Maiores itens", "Total desta pasta: " + fmtSize(total) + "\nToque em um item para ir até ele.", opts);
    if (r >= 0 && r < (int)shown) {
        p.filter.clear();
        p.reload(v[r].second);
    }
}

// ---------------------------------------------------------------- ações

static void doCopyMove(bool move) {
    g_copyMoveStarted = false;
    g_treeIndex.clear();g_index.invalidate(panes[active].path);g_index.invalidate(panes[1-active].path);
    if ((panes[active].drive || panes[1-active].drive) && !awaitDrivePreparation()) return;
    Pane& s = panes[active];
    Pane& d = panes[1 - active];
    auto sel = selection(s);
    if (sel.empty()) return;
    if (s.drive && d.drive) {
        message("Aviso", g_singlePane ? "Copiar de uma pasta do Drive para outra ainda não é suportado.\nCole numa pasta do cartão SD."
                                      : "Copiar de uma pasta do Drive para outra ainda não é suportado.\nUse o outro painel para o cartão SD.");
        return;
    }
    if (move && (s.drive || d.drive)) {
        message("Movimentação protegida", "Mover entre cartão SD e Google Drive está temporariamente bloqueado.\nUse Copiar e confira os arquivos antes de excluir a origem.");
        return;
    }
    if (!s.drive && !d.drive && move && s.path == d.path) {
        message("Aviso", g_singlePane ? "Origem e destino são a mesma pasta.\nAbra a pasta de destino antes de colar."
                                      : "Origem e destino são a mesma pasta.\nAbra outra pasta no painel ao lado.");
        return;
    }
    g_cancel = false;
    g_err.clear();
    g_skipped = 0;
    g_pTitle = move ? "Movendo..." : (s.drive ? "Baixando..." : (d.drive ? "Enviando..." : "Copiando..."));
    beginTransferProgress();
    WakeLock wakeLock(s.drive || d.drive ? "drive" : "local");
    auto place = [](const Pane &pane) {
        return pane.drive ? "Google Drive (pasta " + pane.driveId() + ")" : pane.path;
    };
    g_transferContext = "Direção: " + std::string(s.drive ? "Google Drive" : "microSD") + " → " +
                        (d.drive ? "Google Drive" : "microSD") + "\nOrigem: " + place(s) +
                        "\nDestino: " + place(d);
    g_transferContextTitle = g_pTitle;
    if (s.drive) {
        showBusy({"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."});
        std::set<std::string> seen;
        bool scanOk = true;
        for (const auto& e : sel) {
            if (!scanDriveTree(e, 0, seen)) { scanOk = false; break; }
        }
        if (!scanOk) {
            message("Google Drive", "Download não iniciado. " + wrapText(g_err, 52));
            return;
        }
    } else {
        for (auto& e : sel) {
            const std::string src = join(s.path, e.name);
            g_pTotal += treeSize(src);
            countLocalFiles(src);
        }
    }
    if (!s.drive && !d.drive) {
        u64 largest = 0;
        for (auto& e : sel)
            largest = std::max(largest, largestLocalFile(join(s.path, e.name)));
        if (!confirmLargeFile(largest, move ? "mover-local" : "copia-local")) {
            message("Cancelado", "Nada foi copiado.");
            return;
        }
    }
    // Excluir tempo gasto na contagem inicial da velocidade media.
    g_pStartMs = progressNowMs();
    tickProgress(true);
    g_copyMoveStarted = true;

    int fail = 0;
    for (auto& e : sel) {
        if (g_cancel) break;
        bool ok = true;
        if (s.drive) {
            std::string outPath;
            ok = dlTree(e, d.path, outPath, 0);
            if (!ok) g_err += " Arquivos concluidos e parciais preservados; use Downloads do Drive.";
            if (ok && move && !e.gdoc && !gd::trashItem(e.id)) { ok = false; g_err = gd::lastError(); }
        } else if (d.drive) {
            std::string from = join(s.path, e.name);
            // A API de upload não oferece aqui uma conferência integral do arquivo remoto.
            // Por segurança, não remover a origem em operações de mover para o Drive.
            if (move) {
                ok = false;
                g_err = "Mover para o Drive está bloqueado: use Copiar e confira o destino antes de apagar a origem.";
            } else {
                ok = ulTree(from, d.driveId());
            }
        } else {
            std::string from = join(s.path, e.name);
            std::string to = uniqueName(join(d.path, e.name));
            if (pathExists(to)) {
                fail++;
                g_err = "Destino já existe; nenhum arquivo foi sobrescrito: " + e.name;
                continue;
            }
            if (e.dir && (to == from || to.compare(0, from.size() + 1, from + "/") == 0)) {
                fail++;
                g_err = "Não é possível copiar uma pasta para dentro dela mesma.";
                continue;
            }
            if (move && rename(from.c_str(), to.c_str()) == 0) {
                // Renomeacao no mesmo volume e instantanea, sem transferencia de bytes.
                g_pDone += treeSize(to);
                g_pFilesDone += 1;
                ok = true;
            } else {
                const bool copied = copyTree(from, to);
                ok = copied;
                if (ok && move) ok = verifyTreeCopy(from, to);
                if (!ok) {
                    // Em caso de falha, manter a origem e tentar limpar a cópia incompleta.
                    std::string cause = g_err;
                    if (copied && !removeTree(to))
                        g_err = cause + " ATENÇÃO: restos da cópia podem permanecer em " + to;
                    else
                        g_err = cause;
                } else if (move) {
                    // Só excluir a origem depois da comparação integral bem-sucedida.
                    ok = removeTree(from);
                }
            }
        }
        if (!ok) fail++;
    }
    reloadBoth();
    if (g_cancel) message("Cancelado", wrapText(
        g_err.find("ATENÇÃO:") != std::string::npos ? g_err :
        std::string("Operação interrompida. A origem foi preservada quando a cópia não foi concluída. ") +
        "Confira o destino antes de reutilizar os arquivos.", 52));
    else if (fail > 0) message("Atenção", wrapText(g_err.empty() ? std::string("Alguns itens falharam.") : g_err, 52));
    else if (g_skipped > 0)
        message("Concluído", std::to_string(g_skipped) + " arquivo(s) nativos do Google (Docs/Planilhas)\nforam ignorados: não podem ser baixados.");
}

static void doDelete() {
    g_treeIndex.clear();g_index.invalidate(panes[active].path);g_index.invalidate(panes[1-active].path);
    if ((panes[active].drive) && !awaitDrivePreparation()) return;
    Pane& p = panes[active];
    auto sel = selection(p);
    if (sel.empty()) return;
    std::string what = sel.size() == 1 ? "\"" + sel[0].name + "\"" : std::to_string(sel.size()) + " itens";
    if (sel.size() > 1) {
        // Listar o que será apagado (até 6 nomes) e o tamanho total conhecido,
        // para a confirmação não depender só da contagem.
        u64 totalBytes = 0;
        bool sizeKnown = true;
        what += ":";
        for (size_t i = 0; i < sel.size(); i++) {
            if (!sel[i].sizeKnown) sizeKnown = false;
            else totalBytes += sel[i].size;
            if (i < 6) what += "\n• " + sel[i].name;
        }
        if (sel.size() > 6) what += "\n• e mais " + std::to_string(sel.size() - 6) + " item(ns)";
        if (sizeKnown && totalBytes > 0) what += "\nTotal: " + fmtSize(totalBytes);
    }
    if (p.drive) {
        if (modal("Apagar", "Mover " + what + " para a lixeira do Google Drive?\nVocê pode restaurar depois pelo próprio Drive.", {"Cancelar", "Apagar (lixeira)"}, 0) != 1) return;
        showBusy({"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."});
        int fail = 0;
        for (auto& e : sel) if (!gd::trashItem(e.id)) fail++;
        std::string err = gd::lastError();
        reloadBoth();
        if (fail) message("Atenção", wrapText(err, 52));
        return;
    }
    if (modal("Apagar", "Apagar " + what + "?\nEsta ação não pode ser desfeita.", {"Cancelar", "Apagar"}, 0) != 1) return;
    for (auto& e : sel) {
        if (isCritical(join(p.path, e.name))) {
            if (modal("Pasta importante", "\"" + e.name + "\" é usada pelo seu sistema/CFW.\nApagar pode causar problemas.", {"Cancelar", "Apagar mesmo assim"}, 0) != 1) return;
        }
    }
    g_cancel = false;
    g_pTitle = "Apagando...";
    g_pDone = 0;
    g_pTotal = 0;
    g_err.clear();
    int failed = 0;
    for (auto& e : sel) if (!removeTree(join(p.path, e.name))) failed++;
    reloadBoth();
    if (failed) message("Exclusão incompleta", std::to_string(failed) +
        " item(ns) não puderam ser removidos.\n" + wrapText(g_err, 48));
}

static void doRename() {
    g_treeIndex.clear();g_index.invalidate(panes[active].path);g_index.invalidate(panes[1-active].path);
    if ((panes[active].drive) && !awaitDrivePreparation()) return;
    Pane& p = panes[active];
    const auto chosen = selection(p);
    if (chosen.size() != 1) return;
    Entry cur = chosen.front();
    std::string nn;
    if (!askText("Novo nome", cur.name, nn)) return;
    if (!validName(nn)) { message("Nome inválido", "O nome contém caracteres não permitidos."); return; }
    if (nn == cur.name) return;
    if (p.drive) {
        showBusy({"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."});
        if (!gd::renameItem(cur.id, nn)) { message("Erro", wrapText(gd::lastError(), 52)); return; }
    } else {
        if (pathExists(join(p.path, nn))) { message("Já existe", "Já existe um item com esse nome."); return; }
        if (rename(join(p.path, cur.name).c_str(), join(p.path, nn).c_str()) != 0) {
            message("Erro", "Não foi possível renomear.");
            return;
        }
    }
    p.reload(nn);
    if (!panes[1 - active].drive && !p.drive && panes[1 - active].path == p.path) panes[1 - active].reload();
}

static void doMkdir() {
    g_treeIndex.clear();g_index.invalidate(panes[active].path);g_index.invalidate(panes[1-active].path);
    if ((panes[active].drive) && !awaitDrivePreparation()) return;
    Pane& p = panes[active];
    std::string nn;
    if (!askText("Nome da nova pasta", "", nn)) return;
    if (!validName(nn)) { message("Nome inválido", "O nome contém caracteres não permitidos."); return; }
    if (p.drive) {
        showBusy({"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."});
        std::string nid;
        if (!gd::createFolder(p.driveId(), nn, nid)) { message("Erro", wrapText(gd::lastError(), 52)); return; }
    } else if (mkdir(join(p.path, nn).c_str(), 0777) != 0) {
        message("Erro", "Não foi possível criar a pasta.");
        return;
    }
    p.reload(nn);
    if (!panes[1 - active].drive && !p.drive && panes[1 - active].path == p.path) panes[1 - active].reload();
}

static bool endsWithNro(const std::string& n) {
    return n.size() > 4 && lower(n.substr(n.size() - 4)) == ".nro";
}

// Fecha o Switch File Manager e abre outro programa (.nro) pelo Homebrew Menu
static void launchNro(const std::string& path) {
    if (!envHasNextLoad()) {
        message("Não disponível", "Este modo de execução não permite abrir outros programas.\nAbra o Switch File Manager pelo Homebrew Menu.");
        return;
    }
    std::string argv = "\"" + path + "\"";
    Result rc = envSetNextLoad(path.c_str(), argv.c_str());
    if (R_FAILED(rc)) {
        char b[80];
        snprintf(b, sizeof b, "Código do erro: 2%03d-%04d", (int)R_MODULE(rc), (int)R_DESCRIPTION(rc));
        message("Não foi possível abrir", b);
        return;
    }
    g_quit = true;
}

static void installNroFromSd(const std::string& source, const std::string& filename) {
    namespace install = sfm::nro_install;
    if (source.compare(0, 6, "sdmc:/") != 0) return;
    std::string name;
    auto suggestion = stemOf(filename);
    if (!install::validStem(suggestion)) suggestion = "MeuHomebrew";
    if (!askText("Nome da pasta e do homebrew", suggestion, name) || g_quit || g_session.menuPending) return;
    if (!install::validStem(name)) {
        message("Nome inválido", "Use até 64 letras sem acento, números, hífen ou sublinhado.");
        return;
    }
    const std::string destination = "sdmc:/switch/" + name;
    if (modal("Instalar homebrew para o Sphaira",
              filename + "\nDestino: " + destination + "/" + name +
              ".nro\nNada será executado nem sobrescrito.", {"Cancelar", "Instalar"}, 0) != 1 ||
        g_quit || g_session.menuPending) return;

    g_cancel = false;
    beginTransferProgress();
    g_pTitle = "Instalando homebrew...";
    g_pName = filename;
    g_pCountFiles = false;
    const auto progress = +[](void* state, install::Phase phase, uint64_t done, uint64_t total) {
        const auto& file = *static_cast<const std::string*>(state);
        g_pName = phase == install::Phase::Verify ? "Verificando: " + file : file;
        g_pTotal = 2 * total;
        g_pDone = phase == install::Phase::Verify ? total + done : done;
        if (g_pDone == g_pTotal && g_pTotal) --g_pDone;
        // Keep a rounded percent strictly below 100 until folder publication succeeds.
        if (g_pTotal && g_pDone > g_pTotal - (g_pTotal + 99) / 100)
            g_pDone = g_pTotal - (g_pTotal + 99) / 100;
        tickProgress();
        return !g_cancel && !g_quit && !g_session.menuPending;
    };
    auto operationFilename = filename;
    const auto result = install::installNew(source, "sdmc:/switch", name, progress, &operationFilename);
    if (result == install::Result::Ok) {
        g_pDone = g_pTotal;
        drawProgressOverlay();
        present();
    }
    g_progressVisible = false;
    if (g_quit || g_session.menuPending) return;
    if (result == install::Result::Ok) {
        g_treeIndex.clear();
        g_index.invalidate("sdmc:/switch");
        refreshSpace();
        focusOn("sdmc:/switch", name);
        message("Homebrew instalado", destination + "/" + name + ".nro\nAbra pelo Sphaira quando quiser.");
        return;
    }
    switch (result) {
        case install::Result::Cancel:
            message("Instalação cancelada", "O arquivo de origem foi preservado."); break;
        case install::Result::Exists:
            message("Nome em uso", "Nada foi sobrescrito. Escolha outro nome."); break;
        case install::Result::Unsupported:
            message("NRO inválido", "Selecione um homebrew .nro válido de até 512 MiB."); break;
        case install::Result::Source:
        case install::Result::Read:
            message("Falha de leitura", "Confira o arquivo e o microSD."); break;
        default:
            message("Não foi possível instalar", "Confira o espaço livre e a pasta /switch do microSD."); break;
    }
}

static void openCur() {
    Pane& p = panes[active];
    if (p.items.empty()) return;
    Entry e = p.items[p.cur];
    if (e.dir) {
        if (p.drive) {
            if (e.id == p.driveRootId || std::any_of(p.dstack.begin(), p.dstack.end(), [&](const auto& item) { return item.first == e.id; })) {
                message("Limite da navegação", "Esta pasta já pertence ao caminho atual. A raiz foi preservada."); return;
            }
            Pane next = p;
            next.dstack.push_back(std::make_pair(e.id, e.name)); next.setDrivePath();
            next.rootBoundaryLogged = false; next.cur = 0; next.scroll = 0; next.filter.clear();
            g_cancel = false;
            if (next.reload()) p = std::move(next);
            return;
        } else {
            p.path = join(p.path, e.name);
        }
        p.cur = 0;
        p.scroll = 0;
        p.filter.clear();
        p.reload();
    } else if (!p.drive && endsWithZip(e.name)) {
        int r = g_singlePane ? modal("Arquivo ZIP", "\"" + e.name + "\"", {"Cancelar", "Extrair aqui", "Informações"}, 1)
                             : modal("Arquivo ZIP", "\"" + e.name + "\"", {"Cancelar", "Extrair aqui", "Extrair no outro painel", "Informações"}, 1);
        if (g_singlePane && r == 2) r = 3;
        std::string zp = join(p.path, e.name);
        if (r == 1) doExtractZip(zp, p.path);
        else if (r == 2) {
            if (panes[1 - active].drive) message("ZIP", "O outro painel precisa ser uma pasta do cartão SD.");
            else doExtractZip(zp, panes[1 - active].path);
        } else if (r == 3) showZipInfo(zp);
    } else if (!p.drive && isLaterSevenZipPart(e.name)) {
        message("7z dividido", "Este arquivo é uma das partes de um 7z.\nAbra a parte que termina em .001: as outras são lidas junto.");
    } else if (!p.drive && sz::isSevenZipName(e.name)) {
        int r = g_singlePane ? modal("Arquivo 7z", "\"" + e.name + "\"", {"Cancelar", "Extrair aqui", "Informações"}, 1)
                             : modal("Arquivo 7z", "\"" + e.name + "\"", {"Cancelar", "Extrair aqui", "Extrair no outro painel", "Informações"}, 1);
        if (g_singlePane && r == 2) r = 3;
        const std::string path = join(p.path, e.name);
        if (r == 1) doExtract7z(path, p.path);
        else if (r == 2) {
            if (panes[1 - active].drive) message("7z", "O outro painel precisa ser uma pasta do cartão SD.");
            else doExtract7z(path, panes[1 - active].path);
        } else if (r == 3) show7zInfo(path);
#ifdef SFM_WITH_RAR
    } else if (!p.drive && endsWithRar(e.name)) {
        openLocalRar(join(p.path, e.name), p.path);
#endif
    } else if (!p.drive && sfm::games::isInstallable(e.name)) {
        installGames({join(p.path, e.name)});
    } else if (!p.drive && endsWithNro(e.name)) {
        const std::string source = join(p.path, e.name);
        const int action = modal("Homebrew (.nro)", e.name + "\nAbrir fecha o Switch File Manager.",
                                 {"Cancelar", "Abrir agora", "Instalar para o Sphaira"}, 0);
        if (g_quit || g_session.menuPending) return;
        if (action == 1) launchNro(source);
        if (action == 2) installNroFromSd(source, e.name);
    } else if (p.drive && !e.gdoc && sfm::games::isInstallable(e.name)) {
        installJobs({driveJob(e)});
    } else if (e.gdoc) {
        message(e.name, "Arquivo nativo do Google (Docs/Planilhas/Slides).\nEle não pode ser baixado por aqui.");
    } else {
        message(e.name, "Tamanho: " + fmtSize(e.size) + "\nPasta: " + p.path);
    }
}

static void goUp() {
    Pane& p = panes[active];
    if (p.drive) {
        if (p.dstack.empty()) {
            if (!p.rootBoundaryLogged) { sfm_diag::write("DRIVE_NAV", "etapa=limite-raiz profundidade=0 sem-requisicao=1"); p.rootBoundaryLogged = true; }
            // B no topo do Drive volta ao Início, igual aos outros menus.
            sfm_diag::write("ENTRADA", "acao=voltar-raiz tela=drive destino=inicio");
            homeScreen();
            return;
        }
        Pane next = p;
        std::string was = next.dstack.back().second;
        next.dstack.pop_back(); next.setDrivePath(); next.filter.clear();
        g_cancel = false;
        if (next.reload(was)) p = std::move(next);
        return;
    }
    if (p.path == "sdmc:/") {
        // B na raiz do cartão volta ao Início, igual aos outros menus (antes
        // o B não fazia nada na raiz e a tela de arquivos não tinha volta).
        sfm_diag::write("ENTRADA", "acao=voltar-raiz tela=arquivos destino=inicio raiz=sdmc");
        homeScreen();
        return;
    }
    std::string was = baseName(p.path);
    p.path = parentOf(p.path);
    p.filter.clear();
    p.reload(was);
}

static void toggleMark() {
    Pane& p = panes[active];
    if (p.items.empty()) return;
    const std::string& k = p.items[p.cur].key;
    if (p.marks.count(k)) p.marks.erase(k);
    else p.marks.insert(k);
    p.contextFocused = true;
    if (p.cur + 1 < (int)p.items.size()) p.cur++;
    p.ensureVisible();
}

static void resetDrivePanels() {
    if (g_clip.active && g_clip.source.drive) g_clip = Clipboard();
    for (int i = 0; i < 2; ++i) {
        if (!panes[i].drive) continue;
        Pane& p = panes[i];
        p.drive = false; p.dstack.clear(); p.marks.clear(); p.items.clear(); p.filter.clear();
        p.path = "sdmc:/"; p.cur = 0; p.scroll = 0; p.reload();
    }
}
static void openFreshDrivePanel(std::string rootReference = "") {
    if (rootReference.empty() && !gd::ensureAppFolder(rootReference)) {
        message("Google Drive", wrapText(gd::lastError(), 52));
        return;
    }
    Pane next = panes[active];
    next.drive = true; next.dstack.clear(); next.marks.clear(); next.items.clear(); next.filter.clear();
    next.driveRootReference = rootReference; next.driveRootResolved = false; next.driveRootId.clear();
    next.rootBoundaryLogged = false; next.setDrivePath(); next.cur = 0; next.scroll = 0;
    g_cancel = false;
    if (next.reload()) panes[active] = std::move(next);
}
static void logoutAll() {
    bool saved = gd::logout();
    resetDrivePanels();
    if (!saved) message("Google Drive", "Sessão encerrada, mas a desconexão não foi salva. " + wrapText(gd::lastError(), 48));
}

// O mesmo caminho atende inicialização, menu central e Conexões.
// Falha transitória mantém a conta salva e nunca abre OAuth automaticamente.
static void restoreDriveForMenu() {
    if (!awaitDrivePreparation()) return;
    if (gd::isLoggedIn() || !gd::autoLoginAvailable()) return;
    OperationScope operation;
    g_cancel = false;
    showBusy({"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."});
    if (gd::netInit()) gd::loadSavedLogin();
}
static std::string driveMenuLabel() {
    if (gd::preparation::running()) return "Google Drive (preparando sessão)";
    gd::preparation::finish();
    if (!sfm::paths::storageReady) return "Google Drive (configuração protegida)";
    const auto status = gd::sessionStatus();
    return "Google Drive (" + (status.connected ? std::string("Conectado") : gd::connectionLabel()) + ")";
}
// Tira arquivos da lista do app (o arquivo continua no Drive). Usado pelo menu
// do Drive e pelo assistente Adicionar arquivos.
static void removePickedFlow() {
    for (;;) {
        auto picked = gd::pickedItems();
        if (picked.empty()) {
            message("Tirar do aplicativo", "Nenhum arquivo do Drive foi liberado para este aplicativo ainda.");
            return;
        }
        std::vector<std::string> names;
        for (const auto& item : picked) names.push_back(sfm::i18n::literal(item.name));
        const int chosen = modal("Tirar do aplicativo",
                                 "Escolha o arquivo. Ele some só deste aplicativo e continua no seu Google Drive.",
                                 names);
        if (chosen < 0 || chosen >= (int)picked.size()) return;
        if (!gd::removePickedItem(picked[chosen].id)) { message("Google Drive", gd::lastError()); return; }
        for (auto& pane : panes)
            if (pane.drive) { g_cancel = false; pane.reload(); }
        g_hint = "\"" + picked[chosen].name + "\" saiu da lista do aplicativo.";
    }
}

static void cloudMenu() {
    if (!awaitDrivePreparation()) return;
    nav::MenuScope level(g_menuStack, "Google Drive e conta");
    restoreDriveForMenu();
    enum class Act { Primary, Simple, Picker, RemovePicked, BackToSd, Keep, Disconnect, Switch, Forget };
    for (;;) {
        const auto session = gd::sessionStatus();
        // Uma ação por item, sem repetir rótulos. Só existe o acesso simplificado.
        std::vector<std::string> options;
        std::vector<Act> actions;
        auto add = [&](const std::string& label, Act act) {
            options.push_back(label); actions.push_back(act);
        };
        if (!session.readable) {
            add("Verificar erro de armazenamento", Act::Primary);
        } else if (session.connected) {
            add(g_singlePane ? "Abrir o Google Drive" : "Abrir o Google Drive neste painel", Act::Primary);
        } else if (session.saved) {
            add("Reconectar conta salva", Act::Primary);
        } else {
            add("Conectar", Act::Simple);
        }
        if (session.connected) {
            add("Liberar novos arquivos", Act::Picker);
            if (!gd::pickedItems().empty())
                add("Remover da lista de liberados", Act::RemovePicked);
        }
        if (panes[active].drive)
            add(g_singlePane ? "Voltar ao cartão SD" : "Voltar este painel ao cartão SD", Act::BackToSd);
        add(std::string("Manter conectado: ") + (gd::keepConnected() ? "ativado" : "desativado"),
            Act::Keep);
        if (session.saved || session.connected) {
            add("Desconectar conta", Act::Disconnect);
            add("Trocar de conta", Act::Switch);
            add("Esquecer esta conta", Act::Forget);
        }
        std::string state = gd::connectionLabel();
        if ((session.saved || session.connected))
            state += " — só pasta do app + arquivos liberados";
        else if (gd::legacyFullSessionInvalidated())
            state = "Sessão antiga encerrada. Toque em Conectar para continuar; seus arquivos foram preservados.";
        if (gd::isLoggedIn() && !gd::accountName().empty()) state += " — " + gd::accountName();
        int r = modal("Google Drive e conta", wrapText(state, 44), options, level.selection());
        if (r >= 0)
            level.selection(r);
        if (r < 0 || r >= (int)actions.size()) return;
        switch (actions[r]) {
        case Act::Primary:
            if (!session.readable) {
                message("Conta preservada", "Não foi possível ler a conta no SD. Nenhuma nova autorização foi iniciada.\n" + gd::lastError());
            } else if (session.connected) {
                if (panes[active].drive) { g_cancel = false; panes[active].reload(); }
                else openFreshDrivePanel();
                return;
            } else if (session.saved) {
                g_cancel = false;
                showBusy({"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."});
                if (gd::netInit() && gd::reconnectSavedLogin()) { openFreshDrivePanel(); return; }
                message("Google Drive", gd::lastError());
            }
            break;
        case Act::Simple:
            if ((session.saved || session.connected) &&
                modal("Conectar",
                      wrapText("O aplicativo acessa só a pasta \"Switch File Manager\" do seu "
                               "Drive e os arquivos que você liberar. Ele substitui a conta "
                               "atual neste aplicativo; cancelar mantém tudo como está.", 44),
                      {"Cancelar", "Continuar"}) != 1)
                break;
            if (ensureDriveLoginSimple()) { offerFirstDriveFiles(); resetDrivePanels(); openFreshDrivePanel(); return; }
            break;
        case Act::Picker:
            if (addPickedFiles()) {
                if (panes[active].drive) { g_cancel = false; panes[active].reload(); }
                else openFreshDrivePanel();
                return;
            }
            break;
        case Act::RemovePicked:
            removePickedFlow();
            break;
        case Act::BackToSd:
            toggleDrive();
            return;
        case Act::Keep:
            if (!gd::setKeepConnected(!gd::keepConnected())) message("Google Drive", wrapText(gd::lastError(), 52));
            break;
        case Act::Disconnect:
            if (modal("Desconectar conta", wrapText("Encerra a sessão e impede reconexão automática. Arquivos e autorização local são preservados.", 44), {"Cancelar", "Desconectar"}) == 1) logoutAll();
            break;
        case Act::Switch:
            if (modal("Trocar de conta", wrapText("As operações remotas ficarão pausadas. A conta anterior é mantida se você cancelar ou a nova autorização falhar.", 44), {"Cancelar", "Autorizar outra conta"}) == 1 && ensureDriveLoginSimple(true)) {
                offerFirstDriveFiles(); resetDrivePanels(); openFreshDrivePanel(); return;
            }
            break;
        case Act::Forget:
            if (modal("Esquecer esta conta", wrapText("Remove a autorização local identificada desta conta, incluindo suas cópias. Não apaga arquivos no Drive nem revoga o acesso no Google. O acesso do aplicativo continua disponível para conectar de novo.", 44), {"Cancelar", "Esquecer esta conta"}) == 1) {
                bool ok = gd::forgetAccount(); resetDrivePanels();
                message("Google Drive", ok ? "Conta esquecida neste aplicativo. Nenhuma revogação remota foi realizada." : wrapText(gd::lastError(), 52));
            }
            break;
        }
    }
}

static bool goToPath(const std::string& path) {
    if (!isDir(path)) {
        message("Pasta não encontrada", "Essa pasta não existe mais:\n" + path);
        return false;
    }
    Pane& p = panes[active];
    p.drive = false;
    p.dstack.clear();
    p.path = path;
    p.cur = 0;
    p.scroll = 0;
    p.filter.clear();
    p.reload();
    return true;
}

static void clearFavorites() {
    if (modal("Limpar favoritos",
              "Remover todas as referências da lista? Nenhum arquivo ou pasta real será apagado.",
              {"Cancelar", "Limpar favoritos"}, 0) != 1)
        return;
    if (!sfm::paths::storageReady) {
        message("Favoritos preservados", "Conclua a migração antes de alterar esta lista.");
        return;
    }
    // O armazenamento transacional admite listas vazias com uma quebra de linha.
    gd::persist::Error error;
    if (!gd::persist::save(CFG_DIR, gd::persist::File::Favorites, "\n", error)) {
        message("Favoritos preservados", "Não foi possível salvar a lista. " + gd::persist::describe(error));
        return;
    }
    g_favs.clear();
    sfm_diag::event(sfm_diag::Level::Info, "FAVORITOS", "lista-limpa", 0,
                    "Somente referências removidas; arquivos preservados");
    message("Favoritos", "Lista de favoritos limpa. Seus arquivos e pastas foram preservados.");
}
static void favoritesList() {
    nav::MenuScope level(g_menuStack, "Favoritos");
    for (;;) {
        if (g_favs.empty()) {
            message("Favoritos", "Você ainda não tem favoritos.\nAbra uma pasta e use \"Adicionar esta pasta aos favoritos\".");
            return;
        }
        int r =
            modal("Favoritos", "Toque em uma pasta para escolher o que fazer.", [] {
                std::vector<std::string> shown;
                for (const auto& f : g_favs) shown.push_back(sfm::i18n::literal(f));
                return shown;
            }(), level.selection());
        if (r >= 0)
            level.selection(r);
        if (r < 0) return;
        int a = modal(sfm::i18n::literal(baseName(g_favs[r])), sfm::i18n::literal(g_favs[r]), {"Ir para a pasta", "Remover dos favoritos"}, 0);
        if (a == 0) { goToPath(g_favs[r]); return; }
        if (a == 1) {
            g_favs.erase(g_favs.begin() + r);
            saveLines("favoritos.txt", g_favs);
        }
    }
}

static void historyList() {
    nav::MenuScope level(g_menuStack, "Histórico");
    while (!g_quit && !g_session.menuPending) {
        if (g_hist.empty()) {
            message("Pastas recentes", "Ainda não há pastas recentes.");
            return;
        }
        std::vector<std::string> o;
        for (const auto& h : g_hist) o.push_back(sfm::i18n::literal(h));
        o.push_back("Limpar o histórico");
        int r = modal("Pastas recentes", "Toque em uma pasta para ir até ela.", o, level.selection());
        if (r < 0)
            return;
        level.selection(r);
        if (r < 0)
            return;
        if (r == (int)g_hist.size()) {
            if (modal("Limpar o histórico", "Apagar a lista de pastas recentes?", {"Cancelar", "Limpar"},
                      0) == 1) {
                g_hist.clear();
                saveLines("historico.txt", g_hist);
            }
            return;
        }
        goToPath(g_hist[r]);
    }
}

static void favMenu() {
    nav::MenuScope level(g_menuStack, "Favoritos e histórico");
    while (!g_quit && !g_session.menuPending) {
        Pane &p = panes[active];
        std::vector<std::string> o = {
            "Ver favoritos (" + std::to_string(g_favs.size()) + ")",
            "Pastas recentes (" + std::to_string(g_hist.size()) + ")",
            "Adicionar esta pasta aos favoritos", "Limpar favoritos"};
        int r = modal("Favoritos e histórico", p.drive ? std::string() : "Pasta atual: " + p.path, o,
                      level.selection());
        if (r < 0)
            return;
        level.selection(r);
        if (r == 2) {
            if (p.drive) {
                message("Favoritos", "Só pastas do cartão SD podem ser favoritas.");
                return;
            }
            if (std::find(g_favs.begin(), g_favs.end(), p.path) != g_favs.end()) {
                message("Favoritos", "Essa pasta já está nos favoritos.");
                return;
            }
            g_favs.push_back(p.path);
            saveLines("favoritos.txt", g_favs);
            message("Favoritos", "Pasta adicionada aos favoritos.");
        } else if (r == 0)
            favoritesList();
        else if (r == 1)
            historyList();
        else if (r == 3)
            clearFavorites();
    }
}

static void sortMenu() {
    nav::MenuScope level(g_menuStack, "Ordenar e buscar");
    while (!g_quit && !g_session.menuPending) {
        Pane &p = panes[active];
        std::vector<std::string> o = {
            "Ordenar por nome", "Ordenar por tamanho", "Ordenar por data",
            "Ordenar por tipo", "Inverter a ordem",    "Buscar por nome...",
            "Limpar a busca",   "Detalhes de tamanhos (somente leitura)"};
        int r = modal("Ordenar e buscar",
                      "Ordem atual: " + p.sortLabel() + "\n" + p.sortPolicy() + (p.filter.empty() ? "" : "\nBusca: " + p.filter) +
                          (p.sortMode == 1 ? "\n" + p.sizeSummary() : ""),
                      o, level.selection());
        if (r < 0)
            return;
        level.selection(r);
        if (r >= 0 && r <= 3) {
            p.sortMode = r;
            p.sortDesc = (r == 1 || r == 2); // tamanho e data: maiores/mais novos primeiro
            p.resort();
        } else if (r == 4) {
            p.sortDesc = !p.sortDesc;
            p.resort();
        } else if (r == 5) {
            std::string q;
            if (askText("Buscar por nome", p.filter, q)) {
                p.filter = q;
                p.cur = 0;
                p.scroll = 0;
                p.reload();
            }
        } else if (r == 6) {
            p.filter.clear();
            p.reload();
        } else if (r == 7) {
            message("Diagnóstico de tamanhos", p.path + "\n" + p.sortLabel() + "\n" + p.sizeSummary(true));
        }

        g_lastSort = p.sortLabel() + "\n" + p.sortPolicy() + "; itens=" + std::to_string(p.items.size()) +
                     "; filtro=" + (p.filter.empty() ? "não" : "sim") +
                     (p.sortMode == 1 ? "\n" + p.sizeSummary() : "");
        g_hint = "Organização aplicada: " + p.sortLabel() + (p.sortMode==1?"; snapshot de tamanhos; X atualiza":"");
        sfm_diag::write("ORDENACAO", "modo=" + std::to_string(p.sortMode) +
                                         " desc=" + std::to_string(p.sortDesc) +
                                         " itens=" + std::to_string(p.items.size()) +
                                         " filtro=" + std::to_string(!p.filter.empty()));
    }
}

// Seleção em lote no painel ativo. Respeita a busca atual e não altera arquivos.
static void selectionMenu() {
    nav::MenuScope level(g_menuStack, "Opções de seleção");
    while (!g_quit && !g_session.menuPending) {
        Pane &p = panes[active];
        const std::vector<std::string> opts = {"Marcar todos os itens visíveis", "Marcar somente arquivos",
                                               "Marcar somente pastas", "Inverter marcação visível",
                                               "Limpar todas as marcações"};
        int choice = modal("Opções de seleção",
                           std::to_string(p.marks.size()) + " marcado(s) / " +
                               std::to_string(p.items.size()) + " item(ns) visíveis",
                           opts, level.selection());
        if (choice < 0)
            return;
        level.selection(choice);
        if (choice < 0)
            return;
        if (choice == 4)
            p.marks.clear();
        for (const auto &e : p.items) {
            if (choice == 0 || (choice == 1 && !e.dir) || (choice == 2 && e.dir))
                p.marks.insert(e.key);
            else if (choice == 3) {
                if (p.marks.count(e.key))
                    p.marks.erase(e.key);
                else
                    p.marks.insert(e.key);
            }
        }
        p.contextFocused = !p.marks.empty();
        g_lastShortcut +=
            "; callback=" + std::to_string(choice) + " marcados=" + std::to_string(p.marks.size());
        g_hint = "Seleção aplicada: " + std::to_string(p.marks.size()) + " marcado(s)";
        sfm_diag::write("SELECAO",
                        "comando=" + std::to_string(choice) + " marcados=" + std::to_string(p.marks.size()));
    }
}

// Fila v0.8.0: instantâneos locais; nenhuma operação ocorre ao adicionar.
struct QueuedTransfer {
    std::string source, destination;
    std::vector<Entry> entries;
    bool move = false;
};
static std::vector<QueuedTransfer> g_transferQueue;
static const size_t QUEUE_LIMIT = 20;

static void enqueueTransfer(bool move) {
    if (g_singlePane) {
        message("Fila local", "Na tela única, use X › Copiar ou Mover e depois X › Colar aqui.\n"
                              "Para montar uma fila, ligue as duas listas em Configurações.");
        return;
    }
    Pane& source = panes[active];
    Pane& destination = panes[1 - active];
    if (source.drive || destination.drive) {
        message("Fila local", "A fila aceita apenas transferências entre pastas do cartão SD nesta versão. Para Google Drive, use a operação direta.");
        return;
    }
    auto chosen = selection(source);
    if (chosen.empty()) { message("Fila", "Selecione um arquivo ou pasta primeiro."); return; }
    if (source.path == destination.path) {
        message("Fila", "Abra pastas diferentes nos dois painéis."); return;
    }
    if (g_transferQueue.size() >= QUEUE_LIMIT) {
        message("Fila cheia", "Execute ou limpe a fila antes de adicionar mais tarefas."); return;
    }
    QueuedTransfer job;
    job.source = source.path;
    job.destination = destination.path;
    job.entries = chosen;
    job.move = move;
    g_transferQueue.push_back(job);
    message("Adicionado à fila", std::to_string(chosen.size()) + " item(ns). Tarefas na fila: " + std::to_string(g_transferQueue.size()) + ". Nenhum arquivo foi alterado.");
}

static void runTransferQueue() {
    if (g_transferQueue.empty()) { message("Fila vazia", "Adicione tarefas antes de executar."); return; }
    // Manter a interface do usuário e suas marcações intactas ao processar a fila.
    Pane saved0 = panes[0], saved1 = panes[1];
    int savedActive = active;
    size_t finished = 0;
    bool interrupted = false;
    while (!g_transferQueue.empty()) {
        QueuedTransfer job = g_transferQueue.front();
        Pane source, destination;
        source.path = job.source;
        destination.path = job.destination;
        source.items = job.entries;
        source.cur = 0;
        for (const auto& e : job.entries) source.marks.insert(e.key);
        panes[0] = source;
        panes[1] = destination;
        active = 0;
        // doCopyMove verifica destino e preserva a origem em falhas de cópia.
        doCopyMove(job.move);
        interrupted = g_cancel || !g_err.empty();
        if (interrupted) break;
        g_transferQueue.erase(g_transferQueue.begin());
        ++finished;
    }
    panes[0] = saved0;
    panes[1] = saved1;
    active = savedActive;
    reloadBoth();
    if (interrupted) {
        message("Fila interrompida", std::to_string(finished) + " tarefa(s) concluída(s). A tarefa interrompida e as restantes continuam na fila. Confira os arquivos antes de tentar novamente.");
    } else {
        message("Fila concluída", std::to_string(finished) + " tarefa(s) processada(s).");
    }
}

static void transferQueueMenu() {
    nav::MenuScope level(g_menuStack, "Fila local");
    while (!g_quit && !g_session.menuPending) {
        std::vector<std::string> options = {
            "Adicionar cópia do painel ativo", "Adicionar movimentação do painel ativo", "Executar fila",
            "Ver tarefas pendentes", "Limpar fila (sem apagar arquivos)"};
        std::string info = std::to_string(g_transferQueue.size()) + " tarefa(s) pendente(s) / limite 20";
        // Tela única: montar a fila precisa das duas listas; o resto continua valendo.
        if (g_singlePane) {
            options.erase(options.begin(), options.begin() + 2);
            info += "\nPara pôr cópias na fila, ligue as duas listas em Configurações › Meus arquivos.";
        }
        int choice = modal("Fila de transferências", info, options,
                           g_singlePane ? std::max(0, level.selection() - 2) : level.selection());
        if (choice < 0)
            return;
        if (g_singlePane) choice += 2;
        level.selection(choice);
        if (choice == 0)
            enqueueTransfer(false);
        else if (choice == 1)
            enqueueTransfer(true);
        else if (choice == 2)
            runTransferQueue();
        else if (choice == 3) {
            if (g_transferQueue.empty()) {
                message("Fila vazia", "Nenhuma tarefa pendente.");
                return;
            }
            std::vector<std::string> labels;
            for (const auto &job : g_transferQueue)
                labels.push_back(std::string(job.move ? "Mover: " : "Copiar: ") +
                                 std::to_string(job.entries.size()) +
                                 " item(ns) | microSD → microSD | Origem: " + job.source +
                                 " | Destino: " + job.destination + " | Pendente");
            modal("Tarefas pendentes", "A fila é temporária e não persiste após fechar o aplicativo.",
                  labels);
        } else if (choice == 4 && !g_transferQueue.empty()) {
            if (modal("Limpar fila", "Descartar tarefas pendentes? Nenhum arquivo será apagado.",
                      {"Cancelar", "Limpar fila"}) == 1) {
                g_transferQueue.clear();
                message("Fila limpa", "Todas as tarefas pendentes foram descartadas.");
            }
        }
    }
}

static void networkDiagnostic() {
    if (gd::preparation::running()) { message("Diagnóstico de rede", wifi::diagnostics() + "\nDrive: preparação em segundo plano."); return; }
    gd::preparation::finish();
    message("Diagnóstico FTP / Drive", wifi::diagnostics() + "\nDrive: " + gd::networkDiagnostics());
}
static void wifiMenu() {
    g_treeIndex.clear();g_index.invalidate(panes[active].path);g_index.invalidate(panes[1-active].path);
    struct IndexAfterFTP { ~IndexAfterFTP(){g_treeIndex.clear();g_index.invalidate(panes[active].path);g_index.invalidate(panes[1-active].path);} } indexAfterFTP;
    nav::MenuScope level(g_menuStack, "Servidor FTP");
    std::unique_ptr<WakeLock> ftpWake;
    if (wifi::running()) ftpWake = std::make_unique<WakeLock>("ftp");
    while (!g_quit && !g_session.menuPending) {
        if (!wifi::running()) {
            int choice =
                modal("Servidor FTP",
                      "Porta 2121. Sem senha: use só no Wi-Fi de casa.\n"
                      "A pasta de destino é a aberta no programa FTP do outro aparelho.",
                      {"Iniciar servidor FTP", "Diagnóstico FTP"}, level.selection());
            if (choice < 0)
                return;
            level.selection(choice);
            if (choice == 1) {
                networkDiagnostic();
                continue;
            }
            if (modal("Autorizar FTP",
                      "Ativar acesso de leitura e gravação ao cartão SD, sem senha?\nUse apenas Wi-Fi "
                      "confiável.",
                      {"Cancelar", "Iniciar FTP"}) != 1)
                continue;
            std::string error;
            if (!wifi::start(error))
                message("FTP indisponível", error);
            else
                ftpWake = std::make_unique<WakeLock>("ftp");
        } else {
            int choice =
                modal("Servidor FTP ativo", "",
                      {"Parar servidor FTP", "Diagnóstico FTP"}, level.selection());
            if (choice < 0)
                return;
            level.selection(choice);
            if (choice == 0) {
                if (modal("Parar servidor FTP",
                          "Clientes conectados: " + std::to_string(wifi::activeClients()) +
                              ". Parar pode interromper transferências desses clientes. O Drive permanece "
                              "separado.",
                          {"Cancelar", "Parar FTP"}, 0) == 1) {
                    wifi::stop(); ftpWake.reset();
                }
            } else if (choice == 1)
                networkDiagnostic();
        }
    }
}
static void downloadsMenu() {
    if (!awaitDrivePreparation()) return;
    nav::MenuScope level(g_menuStack, "Downloads do Drive");
    while (!g_quit && !g_session.menuPending) {
        std::vector<gd::downloads::Job> jobs;
        unsigned invalid = 0;
        std::vector<gd::downloads::Issue> issues;
        if (!gd::pendingDownloads(jobs, invalid, &issues)) {
            message("Downloads do Drive", wrapText(gd::lastError(), 48));
            return;
        }
        std::string details;
        for (const auto &issue : issues)
            details += issue.stage + "; errno=" + std::to_string(issue.code) +
                       "\nCaminho técnico: " + issue.path + "\n" + issue.action + "\n\n";
        if (jobs.empty() && issues.empty()) {
            resultScreen(StateKind::Empty, "Nenhum download pendente", "Os downloads interrompidos desta conta aparecem aqui.", {{"B", "Voltar"}});
            return;
        }
        std::vector<std::string> labels;
        for (const auto &job : jobs)
            labels.push_back(std::string(gd::downloads::label(job.state)) + " — " +
                             baseName(job.destination));
        if (!issues.empty())
            labels.push_back("Diagnóstico dos registros (" + std::to_string(issues.size()) + ")");
        int selected = modal("Downloads do Drive",
                             "Tarefas desta conta: " + std::to_string(jobs.size()) +
                                 "\nRegistros com diagnóstico: " + std::to_string(issues.size()) +
                                 ". Nenhum dado é excluído.",
                             labels, level.selection());
        if (selected < 0)
            return;
        level.selection(selected);
        if (selected == int(jobs.size())) {
            message("Diagnóstico dos downloads", details);
            continue;
        }
        const auto &job = jobs[selected];
        int choice =
            modal("Download do Google Drive",
                  "Direção: Google Drive → microSD\nOrigem: arquivo remoto " + job.id +
                      "\nDestino: " + job.destination + "\nEstado: " + gd::downloads::label(job.state) +
                      "\nProgresso validado: " + fmtSize(job.offset) + " / " + fmtSize(job.remote.size),
                  {"Continuar", "Cancelar tarefa"});
        if (choice == 0) {
            g_cancel = false;
            beginTransferProgress();
            if (!confirmLargeFile(job.remote.size, "download-drive-retomada")) continue;
            g_pTotal = job.remote.size;
            g_pFilesTotal = 1;
            g_pTitle = "Download do Google Drive";
            g_transferContext = "Direção: Google Drive → microSD\nOrigem: arquivo remoto " + job.id +
                                "\nDestino: " + job.destination;
            g_transferContextTitle = g_pTitle;
            g_pName = baseName(job.destination);
            g_dlBase = 0;
            g_dlOtherTotal = 0;
            g_dlActive = true;
            g_dlPaused = false;
            bool ok;
            { WakeLock wakeLock("drive-retomada"); ok = gd::resumeDownload(job, &g_bridge); }
            g_dlActive = false;
            g_dlPaused = false;
            reloadBoth();
            message("Downloads do Drive",
                    ok ? "Download concluido e verificado." : wrapText(gd::lastError(), 48));
        } else if (choice == 1) {
            bool ok = gd::cancelDownload(job);
            message("Downloads do Drive",
                    ok ? "Tarefa cancelada. O parcial foi preservado; nao sera retomado automaticamente."
                       : wrapText(gd::lastError(), 48));
        }
    }
}
static sfm::migration::Result verifyMigration(bool recheck, bool startup = false) {
    uint64_t last = 0;
    const auto migrationBegan=armTicksToNs(armGetSystemTick())/1000000;
    sfm::migration::Phase latest;
    return sfm::migration::run(
        recheck, [](uint64_t) { return appletMainLoop(); },
        [&](const sfm::migration::Phase &phase) {
            const uint64_t now = armTicksToNs(armGetSystemTick()) / 1000000;
            const bool changed = phase.name != latest.name;
            latest = phase;
            if (!changed && !(phase.total && phase.completed >= phase.total) && now - last < 80)
                return;
            last = now;
            if (startup) {
                const auto label = phase.name == "Copiando e conferindo arquivos" ? "Organizando dados do aplicativo" :
                                   phase.name == "Conferindo novamente os originais" ? "Conferindo integridade dos dados" :
                                   phase.name == "Migração concluída" ? "Dados verificados" : "Verificando dados do aplicativo";
                drawSplash(label, phase.completed, phase.total, now / 80,(now-migrationBegan)/1000);
            } else {
                OperationPanel panel("Organização dos dados", phase.name,
                                     phase.name == "Migração concluída" ? "Verificação finalizada. Dados preservados."
                                     : phase.total ? std::to_string(std::min(phase.completed, phase.total)) + " de " +
                                           std::to_string(phase.total) + " arquivos conferidos"
                                     : "Os dados anteriores permanecem preservados.");
                panel.done = phase.completed; panel.total = phase.total;
                panel.active = phase.name != "Migração concluída";
                panel.draw(now / 120);
            }
            present();
        });
}
static std::string migrationSummary(const sfm::migration::Result &state) {
    return state.ready && state.code == 0
               ? "Migração concluída com sucesso. Nenhum erro encontrado."
               : "Não foi possível concluir a migração. Seus dados foram preservados. Consulte Detalhes "
                 "técnicos antes de tentar novamente.";
}
static std::string sessionText() {
    const auto session = sfm_diag::sessionInfo();
    return "Versão: " + session.version + "\nBuild: " + session.build +
           "\nInício (UTC): " + session.startUtc + "\nAgora (UTC): " + session.currentUtc +
           "\nFuso/offset conhecido: " + session.offset + "\nSessão: " + session.id +
           "\nDuração: " + formatDuration(session.elapsedMs / 1000);
}
static void logsMenu() {
    nav::MenuScope level(g_menuStack, "Migração e logs");
    while (!g_quit && !g_session.menuPending) {
        int choice = modal("Migração e logs", "Verifique a organização dos dados ou consulte os detalhes da sessão.",
                           {"Verificar migração", "Detalhes técnicos"}, level.selection());
        if (choice < 0)
            return;
        level.selection(choice);
        if (choice == 1)
            message("Detalhes técnicos",
                    sessionText() + "\nRaiz: " + sfm::paths::kAppRoot + "\nNRO: " + g_executable +
                        "\nLogger errno=" + std::to_string(sfm_diag::lastErrorCode()) +
                        "\nMigração: " + g_migrationState.stage +
                        " errno=" + std::to_string(g_migrationState.code) + "\n" + g_migrationState.detail);
        else if (choice == 0) {
            if (gd::preparation::running()) { message("Verificação adiada", "Aguarde o fim da preparação do Drive antes de verificar a migração."); continue; }
            gd::preparation::finish();
            auto state = verifyMigration(true);
            g_migrationState = state;
            sfm::paths::storageReady = state.ready;
            if (state.ready) {
                if(sfm::paths::storageReady){
        auto begun=std::chrono::steady_clock::now();
        drawSplash("Verificando índice");present();
        const std::string indexDirectory=std::string(sfm::paths::kCacheDir)+"/index";
        mkdir(indexDirectory.c_str(),0700);
        g_index.configure("sdmc:/",indexDirectory);
        while(g_index.running()&&std::chrono::steady_clock::now()-begun<std::chrono::milliseconds(250)){
            g_index.step(8);auto ms=std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-begun).count();
            drawSplash("Localizando itens / atualizando tamanhos e datas: "+std::to_string(g_index.discovered())+" itens",0,0,ms/80,ms/1000);present();
            padUpdate(&pad);if(padGetButtonsDown(&pad)&HidNpadButton_B){g_index.pause();break;}
        }
        drawSplash(g_index.pending()?"Atualização em andamento":g_index.error()?"Pronto para usar":"Índice atualizado",g_index.pending()?0:g_index.discovered(),g_index.pending()?0:g_index.discovered(),0,0);present();
    }
    g_favs = loadLines("favoritos.txt");
                g_hist = loadLines("historico.txt");
                g_updates.initialize(g_executable, SFM_VERSION, SFM_BUILD_ID);
            }
            if (state.ready) { g_initNotice.clear(); startDrivePreparation(); }
            message("Verificação da migração", migrationSummary(state));
        }
    }
}
static void executablePath() { message("Caminho do NRO em execução", g_executable); }
static void buildMenu() {
    nav::MenuScope level(g_menuStack, "Diagnósticos");
    while (!g_quit && !g_session.menuPending) {
        int choice = modal("Versão e diagnósticos",
                           std::string("Versão compilada: ") + SFM_VERSION + "\nBuild: " + SFM_BUILD_ID,
                           {"Caminho do NRO em execução", "Conferir cópias no SD"},
                           level.selection());
        if (choice < 0)
            return;
        level.selection(choice);
        if (choice == 0)
            executablePath();
        else if (choice == 1) {
            showBusy({"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."});
            auto scan = sfm::build::inspect("sdmc:/switch", []() {
                padUpdate(&pad);
                return appletMainLoop() && !(padGetButtonsDown(&pad) & HidNpadButton_B);
            });
            if (scan.copies.empty()) {
                message("Cópias do aplicativo",
                        scan.limited || scan.cancelled
                            ? "Busca incompleta; nenhum NRO identificado na parte examinada."
                            : "Nenhum NRO identificado em sdmc:/switch.");
                return;
            }
            std::vector<std::string> options;
            for (const auto &copy : scan.copies)
                options.push_back(sfm::i18n::literal(copy.version + " — " + copy.path));
            int previousIndex = 0;
            while (!g_quit && !g_session.menuPending) {
                int index =
                    modal("Cópias do aplicativo",
                          scan.limited || scan.cancelled ? "Busca limitada/cancelada; arquivos preservados."
                                                         : "Somente leitura; nenhuma copia e excluida.",
                          options, previousIndex);
                if (index < 0)
                    break;
                previousIndex = index;
                if (index >= 0) {
                    const auto &copy = scan.copies[index];
                    std::string hash, error;
                    uint64_t bytes = 0;
                    const bool hashed = sfm::updates::hashFile(copy.path, hash, bytes, error);
                    message("Metadados da cópia",
                            "Caminho: " + copy.path + "\nNACP: " + copy.version + "\nBuild: " + copy.build +
                                "\nSHA-256 (somente leitura):\n" +
                                (hashed ? hash.substr(0, 32) + "\n" + hash.substr(32) : "Falha: " + error));
                }
            }
        }
    }
}

static std::string g_updateHelper;
static std::string updateMenuText() {
    auto state = g_updates.status();
    auto prefs = g_updates.prefs();
    std::vector<std::string> lines = {
        std::string("Instalada: ") + SFM_VERSION,
        std::string("Canal de busca: ") + (prefs.channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"),
        "Rede: " + state.network,
        state.busy ? "Consulta/tarefa: em andamento"
                   : (state.cached ? "Consulta: resultado anterior guardado"
                                   : "Consulta: não concluída/não iniciada"),
        state.state,
        std::string("Última resposta do servidor: ") + (state.httpStatus ? "recebida" : "nenhuma"),
        state.available.version.empty() ? "Sem versao disponivel"
                                        : "Disponivel: " + state.available.version + " | " +
                                              fmtSize(state.available.app.size + state.available.helper.size),
        "Bytes: " + fmtSize(state.done) + " / " + fmtSize(state.total),
        prefs.automatic ? "Checagem ao abrir: ativada" : "Checagem ao abrir: desativada",
        state.error,
        "",
        "HTTPS + SHA-256; instalacao exige confirmacao"};
    std::string out;
    for (const auto &line : lines)
        out += line + "\n";
    return out;
}
static std::string updateSimple(bool fresh) { return sfm::updates::checkSummary(g_updates.status(), fresh); }
static void performUpdateAction(int choice) {
    const auto status = g_updates.status();
    const auto prefs = g_updates.prefs();
    std::string error;
    if (choice == 0) {
        g_manualAttempt = 0;
        if (status.busy)
            g_manualAttempt = status.attempt;
        else if (!g_updates.check(false, error)) {
            message("Consulta não executada",
                    error + "\n" + sfm::updates::checkSummary(g_updates.status(), false));
            return;
        } else
            g_manualAttempt = g_updates.status().attempt;
        while (!g_quit && !g_session.menuPending) {
            int answer = modal("Verificar atualizações", updateSimple(true),
                               {"Cancelar tarefa"});
            if (answer < 0)
                break;
            if (answer == 0)
                g_updates.cancel();
        }
    }
    if (choice == 1) {
        std::string notes = sfm::updates::releaseNotes(status);
        message("Notas da versão", notes);
    }
    if (choice == 2 && modal("Baixar atualização",
                             "Baixar NRO e auxiliar do canal escolhido?\nO NRO instalado sera preservado.",
                             {"Cancelar", "Baixar"}) == 1) {
        if (!g_updates.download(error))
            message("Atualizações", wrapText(error, 48));
    }
    if (choice == 3 || choice == 4) {
        sfm::updates::Transaction transaction;
        if (!envHasNextLoad() ||
            !sfm::updates::runningTarget(g_executable, SFM_VERSION, SFM_BUILD_ID, error) ||
            !g_updates.pending(transaction, error))
            message("Instalação bloqueada",
                    wrapText(error.empty() ? "Este jeito de abrir o app não permite atualizar por dentro. Abra pelo Homebrew Menu." : error, 48));
        else if (choice == 3 && sfm::updates::compareVersions(transaction.manifest.version, SFM_VERSION) <= 0)
            message("Atualizações", "Essa versão não é mais nova que a instalada. Para voltar a uma versão anterior, use Recuperar versão anterior.");
        else if (choice == 3 && prefs.channel != transaction.manifest.channel)
            message("Canal diferente", "Mude explicitamente para o canal da tarefa antes de instalar.");
        else if (modal(choice == 4 ? "Recuperar versão anterior" : "Instalar atualização",
                       "O aplicativo vai fechar. Um auxiliar confere os arquivos, guarda uma cópia da versão atual "
                       "e abre o app de novo. Se algo der errado, a versão atual continua no cartão.",
                       {"Cancelar", "Confirmar"}) == 1) {
            if (!sfm::updates::validateNro(transaction.directory + "/helper.nro", transaction.manifest, true,
                                           error))
                message("Auxiliar inválido", wrapText(error, 48));
            else if ([&] {
                         std::string request, ignored;
                         bool requested = sfm::updates::readSmall(transaction.directory + "/rollback.request",
                                                                  request, ignored);
                         if (choice == 3 && requested) {
                             error = "A volta para a versão anterior já foi pedida. Baixe a atualização de novo para criar outra tarefa.";
                             return true;
                         }
                         if (choice == 4 && (!requested || request != "SFM_ROLLBACK_1\n"))
                             return !sfm::updates::writeExclusive(transaction.directory + "/rollback.request",
                                                                  "SFM_ROLLBACK_1\n", error);
                         return false;
                     }())
                message("Recuperar versão anterior", wrapText(error, 48));
            else {
                g_updateHelper = transaction.directory + "/helper.nro";
                g_quit = true;
                return;
            }
        }
    }
    if (choice == 5 && !g_updates.configure(prefs.channel, !prefs.automatic, error))
        message("Atualizações", wrapText(error, 48));
    if (choice == 6) {
        int channel = modal("Canal de atualização",
                            "ESTÁVEL: só versões já testadas.\nEXPERIMENTAL: versões de teste, que podem ter falhas.",
                            {"Manter atual", "ESTÁVEL", "EXPERIMENTAL"});
        if (channel > 0 &&
            !g_updates.configure(channel == 1 ? "stable" : "experimental", prefs.automatic, error))
            message("Atualizações", wrapText(error, 48));
    }
    if (choice == 7)
        g_updates.cancel();
}
static void updatesMenu() {
    nav::MenuScope level(g_menuStack, "Atualizações");
    while (!g_quit && !g_session.menuPending) {
        auto prefs = g_updates.prefs();
        int choice =
            modal("Atualizações", updateSimple(),
                  {"Verificar atualizações", "Gerenciar download e instalação", "Histórico e novidades",
                   "Canal de atualização",
                   std::string("Verificação automática: ") + (prefs.automatic ? "ativada" : "desativada"),
                   "Informações técnicas"},
                  level.selection());
        if (choice < 0)
            return;
        level.selection(choice);
        if (choice == 0)
            performUpdateAction(0);
        else if (choice == 3)
            performUpdateAction(6);
        else if (choice == 2)
            performUpdateAction(1);
        else if (choice == 4)
            performUpdateAction(5);
        else if (choice == 5)
            message("Informações técnicas", updateMenuText());
        else if (choice == 1) {
            nav::MenuScope downloads(g_menuStack, "Download e instalação");
            while (!g_quit && !g_session.menuPending) {
                int task = modal("Download e instalação", g_updates.status().state,
                                 {"Baixar versão disponível", "Instalar download verificado",
                                  "Recuperar versão anterior", "Cancelar tarefa"},
                                 downloads.selection());
                if (task < 0)
                    break;
                downloads.selection(task);
                performUpdateAction(task + 2 == 5 ? 7 : task + 2);
            }
        }
    }
}
// ---------------------------------------------------------------- menu contextual v0.10.13
// Não misturar navegação geral com ações destrutivas sobre a seleção.
static void selectAllInActivePane() {
    Pane& p = panes[active];
    for (const auto& item : p.items) p.marks.insert(item.key);
    p.contextFocused = !p.marks.empty();
}
static void clearActiveSelection() {
    Pane& p = panes[active];
    p.marks.clear();
    p.contextFocused = false;
}
// ---------------------------------------------------------------- jogos
// Instalação de NSP/NSZ/XCI/XCZ (motor do Tinfoil/TinWoo isolado em
// src/install). Origens: microSD, Google Drive (painel) e link da internet.
// Um jogo por vez; B cancela.

static bool installSoundEnabled() {
    const auto lines = loadLines("som-instalacao.txt");
    return lines.empty() || lines.front() != "desligado";
}

static bool verifyBeforeInstallEnabled() {
    const auto lines = loadLines("conferir-jogos.txt");
    return !lines.empty() && lines.front() == "ligado";
}
static bool g_verifyOnce = false; // "Conferir e instalar" vale só para a próxima instalação

// Confere um jogo local (NSP/NSZ/XCI/XCZ) com a barra de progresso aberta.
static sfm::games::VerifyResult verifyLocalGame(const std::string& path, const std::string& name, u64 size) {
    g_pTitle = "Conferindo jogo";
    g_pName = name;
    g_pDone = 0;
    g_pTotal = size;
    g_pStartMs = progressNowMs();
    tickProgress(true);
    return sfm::games::verifyPackage(path, [&](std::uint64_t done, std::uint64_t total) {
        g_pDone = done;
        g_pTotal = total;
        tickProgress();
        return !g_cancel && !g_quit;
    });
}

// Instala em sequência. Ordem: jogos, depois atualizações, depois DLCs.
// Devolve, na ordem recebida, quais foram instalados.
static std::vector<bool> installJobs(const std::vector<InstallJob>& received, bool autoSd) {
    std::vector<bool> results(received.size(), false);
    if (received.empty()) return results;
    std::vector<sfm::games::TitleRef> refs;
    for (const auto& job : received)
        refs.push_back(job.kind == InstallJob::Kind::Local ? sfm::games::identifyPackage(job.path, job.name)
                                                           : sfm::games::parseTitleName(job.name));
    const auto order = sfm::games::installOrder(refs);
    std::vector<InstallJob> jobs;
    for (size_t index : order) jobs.push_back(received[index]);
    u64 bytes = 0;
    bool sizeKnown = true;
    for (const auto& job : jobs) { bytes += job.size; if (!job.size) sizeKnown = false; }
    const std::string what = (jobs.size() == 1 ? "\"" + jobs[0].name + "\"" : std::to_string(jobs.size()) + " jogos") +
        (sizeKnown ? " · " + fmtSize(bytes) : std::string());
    const bool remote = jobs[0].kind != InstallJob::Kind::Local;
    const int where = autoSd ? 1 : modal("Instalar jogo", what + "\nEscolha onde instalar." +
        (remote ? "\nO jogo é recebido e instalado direto, sem ocupar espaço extra no microSD."
                : "\nO arquivo original não é apagado."),
        {"Cancelar", "Cartão microSD", "Memória do console"}, 1);
    if (where <= 0 || g_quit || g_session.menuPending) return results;
    const auto destination = where == 2 ? sfm::games::Destination::Console : sfm::games::Destination::SdCard;
    WakeLock wake("instalacao-jogo");
    TransferScope screen(Icon::Install);
    g_cancel = false;
    beginTransferProgress();
    g_pCountFiles = jobs.size() > 1;
    g_pFilesTotal = jobs.size();
    sfm::games::Options options; // mesmos padrões do TinWoo
    options.validateNCAs = true;
    options.fixTicket = true;
    options.ignoreRequiredFirmware = true;
    size_t installed = 0;
    std::vector<std::string> problems;
    bool cancelled = false;
    const bool verify = g_verifyOnce || verifyBeforeInstallEnabled();
    g_verifyOnce = false;
    for (size_t position = 0; position < jobs.size(); ++position) {
        const auto& job = jobs[position];
        const std::string name = job.name;
        if (verify && job.kind == InstallJob::Kind::Local) {
            g_transfer.step = TransferStep::Verify;
            g_transfer.stage = "Verificando";
            g_transfer.note = "Conferindo se o arquivo está inteiro antes de instalar.";
            const auto check = verifyLocalGame(job.path, name, job.size);
            sfm_diag::write("CONFERIR_JOGO", "arquivo=" + name + " resultado=" +
                (check.cancelled ? "cancelado" : check.ok ? "ok" : "erro") + " partes=" + std::to_string(check.checked));
            if (check.cancelled) { cancelled = true; ++g_pFilesDone; break; }
            if (!check.ok) {
                problems.push_back(name + ": não instalado. " + (check.problems.empty() ? "" : check.problems.front()));
                ++g_pFilesDone;
                continue;
            }
        }
        g_pTitle = remote ? "Baixando e instalando jogo" : "Instalando jogo";
        g_transfer.step = TransferStep::Install;
        g_transfer.stage = remote ? "Baixando e instalando" : "Instalando";
        g_transfer.note = where == 2 ? "Destino: memória do console" : "Destino: cartão microSD";
        g_pName = name;
        g_pDone = 0;
        g_pTotal = job.size;
        g_pStartMs = progressNowMs();
        tickProgress(true);
        sfm::games::Callbacks callbacks;
        callbacks.progress = [&](const sfm::games::Progress& progress) {
            g_pDone = progress.done;
            g_pTotal = progress.total;
            g_pName = progress.item.empty() ? name : name + "\n" + progress.item;
            tickProgress();
            return !g_cancel && !g_quit;
        };
        callbacks.confirmInvalidSignature = [&](const std::string&) {
            g_progressVisible = false;
            const int choice = modal("Assinatura não confere",
                "\"" + name + "\" não tem a assinatura oficial da Nintendo.\n"
                "Isso acontece com arquivos modificados ou corrompidos e pode causar problemas no console.",
                {"Cancelar", "Instalar mesmo assim"}, 0);
            g_progressVisible = true;
            g_lastUI = 0;
            return choice == 1;
        };
        callbacks.waiting = [&](const std::string& status) {
            g_pName = name + "\n" + status;
            tickProgress();
            return !g_cancel && !g_quit;
        };
        callbacks.ticketMissing = [&]() {
            problems.push_back(name + ": sem ticket (.tik); o jogo pode não abrir.");
        };
        sfm::games::Outcome outcome;
        if (job.kind == InstallJob::Kind::Local) {
            outcome = sfm::games::install(job.path, destination, options, callbacks);
        } else if (job.kind == InstallJob::Kind::Link) {
            outcome = sfm::games::installRemote(sfm::games::httpSource(job.path), destination, options, callbacks);
        } else if (job.kind == InstallJob::Kind::Usb) {
            outcome = sfm::games::installRemote(sfm::games::usbSource(job.path), destination, options, callbacks);
        } else {
            sfm::games::RemoteSource source;
            source.name = name;
            const gd::Item item = job.item;
            source.size = [item](std::uint64_t& size, std::string& error) {
                if (!item.size) { error = "O Drive não informou o tamanho do arquivo."; return false; }
                size = item.size;
                return true;
            };
            source.read = [item](std::uint64_t first, std::uint64_t last,
                                 const std::function<bool(const std::uint8_t*, std::size_t)>& sink, std::string& error) {
                if (gd::readMediaRange(item, item.size, first, last, sink)) return true;
                error = gd::lastError();
                return false;
            };
            source.retryable = []() { return gd::lastErrorSource() == gd::ErrorSource::Network; };
            outcome = sfm::games::installRemote(source, destination, options, callbacks);
        }
        if (!outcome.ok && !outcome.cancelled && g_cancel) {
            outcome.cancelled = true;
            outcome.error = "Instalação cancelada. O jogo pode ter ficado incompleto; instale de novo para corrigir.";
        }
        const char* origin = job.kind == InstallJob::Kind::Local ? "local" : job.kind == InstallJob::Kind::Drive ? "drive" :
                             job.kind == InstallJob::Kind::Usb ? "usb" : "link";
        sfm_diag::write("INSTALAR_JOGO", "arquivo=" + name + " origem=" + origin + " destino=" +
            (where == 2 ? "console" : "microsd") + " resultado=" +
            (outcome.ok ? "ok" : outcome.cancelled ? "cancelado" : "erro") +
            (outcome.error.empty() ? "" : " detalhe=" + outcome.error));
        ++g_pFilesDone;
        if (outcome.ok) { ++installed; results[order[position]] = true; }
        else problems.push_back(name + ": " + outcome.error);
        if (outcome.cancelled) { cancelled = true; break; }
    }
    wake.release();
    g_progressVisible = false;
    g_cancel = false;
    refreshSpace();
    std::string summary = std::to_string(installed) + " de " + std::to_string(jobs.size()) +
        (jobs.size() == 1 ? " jogo instalado." : " jogos instalados.");
    if (installed) summary += "\nO jogo aparece no menu inicial do Switch.";
    for (const auto& problem : problems) summary += "\n" + problem;
    if (installSoundEnabled()) sfm::sound::playInstallResult(!cancelled && installed == jobs.size());
    if (autoSd && cancelled) g_cancel = true;
    if (autoSd && g_phoneItem < g_phoneTotal && !cancelled && problems.empty()) return results;
    resultScreen(cancelled ? StateKind::Empty : problems.empty() ? StateKind::Done : StateKind::Error,
                 cancelled ? "Instalação cancelada" : problems.empty() ? "Instalação concluída" : "Instalação com avisos", summary);
    return results;
}

static void installGames(const std::vector<std::string>& paths) {
    std::vector<InstallJob> jobs;
    for (const auto& path : paths) {
        InstallJob job;
        job.kind = InstallJob::Kind::Local;
        job.name = baseName(path);
        job.path = path;
        struct stat st {};
        if (stat(path.c_str(), &st) == 0) job.size = u64(st.st_size);
        jobs.push_back(job);
    }
    installJobs(jobs);
}

static InstallJob driveJob(const Entry& entry) {
    InstallJob job;
    job.kind = InstallJob::Kind::Drive;
    job.name = entry.name;
    job.item.id = entry.id;
    job.item.name = entry.name;
    job.item.size = entry.size;
    job.size = entry.size;
    return job;
}

// Baixar um link para o microSD, com retomada: o parcial "<nome>.sfm-part" e o
// registro "<nome>.sfm-link" (link e tamanho) ficam na pasta. Usar o mesmo link
// na mesma pasta continua de onde parou, mesmo depois de fechar o app.
// Acima de 4 GiB o parcial é um arquivo de concatenação (FAT32 aceita).
static std::vector<InstallJob> localJobs(const std::vector<std::string>& paths);
static void openTorrentFile(const std::string& path);
static std::string friendlyFolder(const std::string& path);
static void downloadLinkToCard(const std::string& url, const std::string& folder) {
    auto source = sfm::games::httpSource(url);
    showBusy({"Baixar para o microSD", "Consultando o link...", ""});
    u64 total = 0;
    std::string error;
    if (!source.size(total, error)) { message("Link não aceito", wrapText(error, 52)); return; }
    std::string suggested = source.fileName ? source.fileName() : std::string();
    if (suggested.empty()) suggested = source.name;
    const std::string name = safeName(suggested);
    if (!validName(name)) { message("Downloads", "O servidor enviou um nome inválido."); return; }
    const std::string dest = join(folder, name);
    const std::string part = dest + ".sfm-part", meta = dest + ".sfm-link";
    struct stat st {};
    if (stat(dest.c_str(), &st) == 0) { message("Arquivo já existe", "Já existe \"" + name + "\" nesta pasta. Escolha outro nome."); return; }
    refreshSpace();
    // Retomada: só com o mesmo link e o mesmo tamanho.
    u64 offset = 0;
    bool resume = false;
    if (stat(part.c_str(), &st) == 0) {
        const auto lines = [&]() { std::vector<std::string> out; FILE* f = fopen(meta.c_str(), "r"); char b[2200];
            while (f && fgets(b, sizeof b, f)) { std::string s = b; while (!s.empty() && (s.back() == '\n' || s.back() == '\r')) s.pop_back(); out.push_back(s); }
            if (f) fclose(f); return out; }();
        if (lines.size() < 2 || lines[0] != url || lines[1] != std::to_string(total)) {
            message("Download diferente", "Já existe um download incompleto com esse nome, de outro link.\nApague \"" + name + ".sfm-part\" ou escolha outro nome.");
            return;
        }
        const u64 have = u64(st.st_size);
        const int choice = modal("Continuar download", "\"" + name + "\"\nJá baixado: " + fmtSize(have) + " de " + fmtSize(total),
            {"Cancelar", "Continuar de onde parou"}, 1);
        if (choice != 1) return;
        // Refazer o último 1 MiB: pode não ter sido gravado por inteiro antes da queda.
        offset = have > (1u << 20) ? have - (1u << 20) : 0;
        resume = true;
    } else {
        if (g_total > 0 && total > g_free) {
            message("Espaço insuficiente", "O arquivo tem " + fmtSize(total) + " e há " + fmtSize(g_free) + " livres no microSD.");
            return;
        }
        // Sem parcial, um registro que sobrou de uma tentativa anterior não vale
        // mais: sobrescreve em vez de travar o download para sempre.
        FILE* f = fopen(meta.c_str(), "w");
        if (!f) { message("Erro", "Não foi possível criar o registro do download na pasta."); return; }
        fprintf(f, "%s\n%llu\n", url.c_str(), (unsigned long long)total);
        fclose(f);
    }
    int fd = resume ? open(part.c_str(), O_RDWR)
                    : total > sfm::storage::kSingleFileMax ? sfm::storage::createLargeFile(part.c_str(), O_RDWR)
                                                           : open(part.c_str(), O_RDWR | O_CREAT | O_EXCL, 0600);
    if (fd < 0) {
        const std::string why = strerror(errno);
        if (!resume) remove(meta.c_str()); // não deixa registro órfão
        message("Erro", "Não foi possível abrir o arquivo parcial (" + why + ").");
        return;
    }
    if (resume && (ftruncate(fd, off_t(offset)) != 0 || lseek(fd, off_t(offset), SEEK_SET) < 0)) {
        close(fd); message("Erro", "Não foi possível retomar o arquivo parcial."); return;
    }
    WakeLock wake("download-link");
    TransferScope screen(Icon::Link);
    g_transfer.stage = "Baixando";
    g_transfer.note = "Destino: " + friendlyFolder(folder);
    g_cancel = false;
    beginTransferProgress();
    g_pCountFiles = false;
    g_pTitle = "Baixando para o microSD";
    g_pName = name;
    g_pDone = offset;
    g_pTotal = total;
    tickProgress(true);
    bool writeFailed = false, ok = false;
    u64 sinceSync = 0;
    static const unsigned delays[] = {5, 10, 15, 20, 30, 30, 30, 30};
    for (unsigned attempt = 0;;) {
        const u64 before = g_pDone;
        ok = source.read(g_pDone, total - 1, [&](const std::uint8_t* data, std::size_t length) {
            for (size_t done = 0; done < length;) {
                const ssize_t n = write(fd, data + done, length - done);
                if (n <= 0) { if (errno == EINTR) continue; writeFailed = true; return false; }
                done += size_t(n);
            }
            g_pDone += length;
            sinceSync += length;
            if (sinceSync >= (64u << 20)) { fsync(fd); sinceSync = 0; }
            tickProgress();
            return !g_cancel && !g_quit;
        }, error);
        if (ok || writeFailed || g_cancel || g_quit) break;
        if (g_pDone > before) attempt = 0;
        if (!source.retryable() || ++attempt > sizeof(delays) / sizeof(delays[0])) break;
        // Esperar a rede voltar, mostrando a contagem; B cancela.
        const u64 start = progressNowMs();
        while (!g_cancel && !g_quit && progressNowMs() - start < u64(delays[attempt - 1]) * 1000) {
            const unsigned left = delays[attempt - 1] - unsigned((progressNowMs() - start) / 1000);
            g_pName = name + "\nSem conexão. Tentando de novo em " + std::to_string(left) + " s (tentativa " +
                      std::to_string(attempt) + " de 8). B cancela.";
            g_transfer.step = TransferStep::Connect;
            g_transfer.stage = "Conectando";
            tickProgress();
            svcSleepThread(100000000ULL);
        }
        g_transfer.step = TransferStep::Download;
        g_transfer.stage = "Baixando";
        g_pName = name;
    }
    const bool synced = fsync(fd) == 0;
    close(fd);
    wake.release();
    g_progressVisible = false;
    const bool cancelled = g_cancel || g_quit;
    g_cancel = false;
    sfm_diag::write("BAIXAR_LINK", "arquivo=" + name + " bytes=" + std::to_string(g_pDone) + "/" + std::to_string(total) +
        " resultado=" + (ok && synced ? "ok" : cancelled ? "pausado" : "erro"));
    if (ok && synced && g_pDone == total) {
        if (rename(part.c_str(), dest.c_str()) != 0) {
            message("Erro", "O download terminou, mas não foi possível renomear \"" + name + ".sfm-part\".");
        } else {
            remove(meta.c_str());
            g_treeIndex.clear(); g_index.invalidate(folder);
            reloadBoth();
            focusOn(folder, name);
            if (sfm::games::isInstallable(name)) { installJobs(localJobs({dest}), true); return; }
            if (lower(name).substr(name.size() > 8 ? name.size() - 8 : 0) == ".torrent") {
                openTorrentFile(dest);
                return;
            }
            if (g_phoneItem < g_phoneTotal) return;
            resultScreen(StateKind::Done, "Download concluído", "\"" + name + "\"\n" + fmtSize(total) + " no microSD." +
                    (sfm::games::isInstallable(name) ? "\nAperte A sobre ele para instalar." : ""));
        }
        return;
    }
    reloadBoth();
    const std::string how = "Já baixado: " + fmtSize(g_pDone) + " de " + fmtSize(total) +
        ".\nPara continuar, envie o mesmo link nesta pasta.";
    if (cancelled) resultScreen(StateKind::Empty, "Download pausado", how);
    else resultScreen(StateKind::Error, "Download interrompido", ((writeFailed ? "Falha ao gravar no microSD (" + std::string(strerror(errno)) + ")." : error) + "\n" + how));
}

static void addFromPhone();
static std::string receiveServerAddress();
static void installFromLink() { addFromPhone(); }

// Espera interativa (rede local, cabo USB, HD): mostra o estado e lê o B.
static bool installWait(const std::string& title, const std::string& status) {
    if (!appletMainLoop()) { g_quit = true; return false; }
    padUpdate(&pad);
    const u64 down = padGetButtonsDown(&pad);
    updateTouch();
    operationTouch();
    if (down & HidNpadButton_B) g_cancel = true;
    showBusy({title, status, ""}, true);
    return !g_cancel && !g_quit;
}

// Escolha entre instalar todos ou um dos jogos recebidos.
static std::vector<size_t> pickGames(const std::string& title, const std::vector<std::string>& names) {
    std::vector<std::string> options = {"Instalar todos (" + std::to_string(names.size()) + ")"};
    for (const auto& name : names) options.push_back(sfm::i18n::literal(name));
    const int choice = modal(title, std::to_string(names.size()) + " jogo(s). Escolha um ou instale todos.", options, 0);
    std::vector<size_t> picked;
    if (choice == 0) for (size_t i = 0; i < names.size(); ++i) picked.push_back(i);
    else if (choice > 0) picked.push_back(size_t(choice - 1));
    return picked;
}

static void installFromLocalNetwork() {
    const int how = modal("Instalar pela rede local",
        "O Switch e o celular precisam estar no mesmo Wi-Fi.",
        {"Cancelar", "Receber do NS-USBloader Mobile", "Abrir pasta de um servidor no celular"}, 1);
    if (how <= 0 || g_quit || g_session.menuPending) return;
    std::vector<std::string> urls;
    std::string error;
    if (how == 1) {
        g_cancel = false;
        const bool ok = sfm::games::netWaitUrls(urls, [](const std::string& status) {
            return installWait("Instalar pela rede local", status);
        }, error);
        const bool cancelled = g_cancel;
        g_cancel = false;
        if (!ok) { if (!cancelled) message("Rede local", wrapText(error, 52)); return; }
    } else {
        const std::string url = receiveServerAddress();
        if (url.empty()) return;
        showBusy({"Instalar pela rede local", "Lendo a pasta do servidor...", ""});
        if (!sfm::games::fetchListing(url, urls, error)) { message("Rede local", wrapText(error, 52)); return; }
    }
    std::vector<std::string> names;
    for (const auto& url : urls) names.push_back(sfm::games::linkFileName(url));
    std::vector<InstallJob> jobs;
    for (size_t index : pickGames("Instalar pela rede local", names)) {
        InstallJob job;
        job.kind = InstallJob::Kind::Link;
        job.path = urls[index];
        job.name = names[index];
        jobs.push_back(job);
    }
    installJobs(jobs);
    sfm::games::netFinish();
}

static void installFromUsbCable() {
    std::vector<std::string> names;
    std::string error;
    g_cancel = false;
    const bool ok = sfm::games::usbWaitList(names, [](const std::string& status) {
        return installWait("Instalar pelo cabo USB", status);
    }, error);
    const bool cancelled = g_cancel;
    g_cancel = false;
    if (!ok) { if (!cancelled) message("Cabo USB", wrapText(error, 52)); return; }
    std::vector<std::string> shown;
    for (const auto& name : names) shown.push_back(sfm::games::usbSource(name).name); // pickGames marca como nome
    std::vector<InstallJob> jobs;
    for (size_t index : pickGames("Instalar pelo cabo USB", shown)) {
        InstallJob job;
        job.kind = InstallJob::Kind::Usb;
        job.path = names[index];
        job.name = shown[index];
        jobs.push_back(job);
    }
    installJobs(jobs);
    sfm::games::usbFinish();
}

// ---------------------------------------------------------------- fila de instalação

static std::vector<InstallJob> g_installQueue; // vive até fechar o app

static std::vector<InstallJob> localJobs(const std::vector<std::string>& paths) {
    std::vector<InstallJob> jobs;
    for (const auto& path : paths) {
        InstallJob job;
        job.kind = InstallJob::Kind::Local;
        job.name = baseName(path);
        job.path = path;
        struct stat st {};
        if (stat(path.c_str(), &st) == 0) job.size = u64(st.st_size);
        jobs.push_back(job);
    }
    return jobs;
}

static bool sameJob(const InstallJob& a, const InstallJob& b) {
    if (a.kind != b.kind) return false;
    return a.kind == InstallJob::Kind::Drive ? a.item.id == b.item.id : a.path == b.path;
}

static void queueJobs(const std::vector<InstallJob>& jobs) {
    size_t added = 0;
    for (const auto& job : jobs) {
        bool present = false;
        for (const auto& queued : g_installQueue) if (sameJob(job, queued)) { present = true; break; }
        if (!present) { g_installQueue.push_back(job); ++added; }
    }
    message("Fila de instalação",
            std::to_string(added) + (added == 1 ? " jogo entrou" : " jogos entraram") + " na fila. Total: " +
            std::to_string(g_installQueue.size()) + ".\nPara instalar, abra − → Instalar jogos → Fila de instalação.");
}

static void verifyOnly(const std::vector<InstallJob>& jobs) {
    WakeLock wake("conferir-jogo");
    g_cancel = false;
    beginTransferProgress();
    g_pCountFiles = jobs.size() > 1;
    g_pFilesTotal = jobs.size();
    std::string summary;
    bool cancelled = false;
    for (const auto& job : jobs) {
        const auto check = verifyLocalGame(job.path, job.name, job.size);
        ++g_pFilesDone;
        if (check.cancelled) { cancelled = true; break; }
        if (check.ok) {
            summary += job.name + ": tudo certo (" + std::to_string(check.checked) +
                       (check.checked == 1 ? " parte conferida" : " partes conferidas") + ").";
            if (check.structural)
                summary += " " + std::to_string(check.structural) + " parte(s) comprimida(s) NCZ: só a estrutura foi conferida.";
        } else {
            summary += job.name + ": com problema.";
            for (const auto& problem : check.problems) summary += "\n- " + problem;
        }
        summary += "\n";
    }
    wake.release();
    g_progressVisible = false;
    g_cancel = false;
    message(cancelled ? "Conferência cancelada" : "Conferência do jogo", wrapText(cancelled ? "Nada foi alterado." : summary, 52));
}

static void installOrQueue(const std::vector<InstallJob>& jobs) {
    if (jobs.empty()) return;
    bool local = true;
    for (const auto& job : jobs) if (job.kind != InstallJob::Kind::Local) local = false;
    std::vector<std::string> options = {"Cancelar", "Instalar agora", "Pôr na fila de instalação"};
    if (local) { options.push_back("Conferir e instalar"); options.push_back("Só conferir o arquivo"); }
    const int choice = modal("Instalar jogo", jobs.size() == 1 ? jobs[0].name : std::to_string(jobs.size()) + " jogos",
                             options, 1);
    if (choice == 1) installJobs(jobs);
    else if (choice == 2) queueJobs(jobs);
    else if (choice == 3) { g_verifyOnce = true; installJobs(jobs); g_verifyOnce = false; }
    else if (choice == 4) verifyOnly(jobs);
}

static void runInstallQueue() {
    if (g_installQueue.empty()) return;
    bool needsDrive = false;
    for (const auto& job : g_installQueue)
        if (job.kind == InstallJob::Kind::Local && job.path.rfind("ums", 0) == 0) needsDrive = true;
    if (needsDrive) {
        std::vector<sfm::games::UsbDrive> drives;
        std::string error;
        g_cancel = false;
        const bool ok = sfm::games::usbDrivesOpen(drives, [](const std::string& status) {
            return installWait("Fila de instalação", "Alguns jogos estão no HD ou pendrive.\n" + status);
        }, error);
        g_cancel = false;
        if (!ok) { sfm::games::usbDrivesClose(); return; }
    }
    const auto results = installJobs(g_installQueue);
    std::vector<InstallJob> remaining;
    for (size_t i = 0; i < g_installQueue.size(); ++i)
        if (!results[i]) remaining.push_back(g_installQueue[i]);
    g_installQueue = remaining;
    if (needsDrive) sfm::games::usbDrivesClose();
}

static void installQueueMenu() {
    while (!g_quit && !g_session.menuPending) {
        if (g_installQueue.empty()) {
            resultScreen(StateKind::Empty, "A fila está vazia",
                "Marque jogos e use X → Pôr na fila de instalação, ou escolha a fila ao instalar do HD.", {{"B", "Voltar"}});
            return;
        }
        std::vector<std::string> options = {"Voltar"};
        {
            options.push_back("Instalar a fila agora (" + std::to_string(g_installQueue.size()) + ")");
            options.push_back("Esvaziar a fila");
        }
        for (const auto& job : g_installQueue) options.push_back("Tirar da fila: " + job.name);
        const std::string text =
              "Os jogos são instalados um atrás do outro: primeiro os jogos, depois as atualizações e as DLCs. "
              "Os que falharem continuam na fila.";
        const int choice = modal("Fila de instalação", text, options, 1);
        if (choice <= 0) return;
        if (choice == 1) { runInstallQueue(); continue; }
        if (choice == 2) {
            if (modal("Esvaziar a fila", "Tirar os " + std::to_string(g_installQueue.size()) + " jogos da fila? Nenhum arquivo é apagado.",
                      {"Cancelar", "Esvaziar"}, 0) == 1)
                g_installQueue.clear();
            continue;
        }
        const size_t index = size_t(choice) - 3;
        if (index < g_installQueue.size()) g_installQueue.erase(g_installQueue.begin() + long(index));
    }
}

// ---------------------------------------------------------------- atualizações e DLCs

static void updatesAndDlcScreen(const std::string& folder) {
    namespace games = sfm::games;
    showBusy({"Atualizações e DLCs", "Lendo os jogos da pasta...", folder});
    struct Found { std::string path, name; games::TitleRef ref; };
    std::vector<Found> found;
    std::function<void(const std::string&, int)> scanFolder = [&](const std::string& dir, int depth) {
        for (const auto& name : listNames(dir)) {
            if (name.empty() || name[0] == '.') continue;
            const std::string full = join(dir, name);
            struct stat st {};
            if (stat(full.c_str(), &st) != 0) continue;
            if (S_ISDIR(st.st_mode)) { if (depth < 2) scanFolder(full, depth + 1); continue; }
            if (games::isInstallable(name)) found.push_back({full, name, games::identifyPackage(full, name)});
        }
    };
    scanFolder(folder, 0);
    if (found.empty()) { message("Atualizações e DLCs", "Nenhum jogo NSP, NSZ, XCI ou XCZ nesta pasta."); return; }
    std::map<std::uint64_t, games::InstalledGame> installed;
    std::string error;
    showBusy({"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""});
    if (!games::listInstalledGames(installed, error)) { message("Atualizações e DLCs", wrapText(error, 52)); return; }
    std::vector<std::string> forInstalled, everything;
    std::vector<std::string> lines;
    size_t already = 0, unknown = 0;
    for (const auto& f : found) {
        const auto game = installed.find(f.ref.baseId);
        const bool gameInstalled = f.ref.id && game != installed.end();
        const std::string gameName = gameInstalled && !game->second.name.empty() ? game->second.name : stemOf(f.name);
        std::string state;
        bool missing = false;
        switch (f.ref.kind) {
            case games::TitleKind::Base:
                missing = !gameInstalled;
                state = missing ? "jogo não instalado" : "jogo já instalado";
                break;
            case games::TitleKind::Update:
                if (!gameInstalled) { state = "atualização de jogo não instalado"; missing = true; break; }
                if (game->second.hasUpdate && f.ref.versionKnown && f.ref.version <= game->second.updateVersion) {
                    state = "atualização já instalada";
                } else {
                    missing = true;
                    state = f.ref.versionKnown ? "atualização nova (v" + std::to_string(f.ref.version) + ")"
                                               : "atualização (versão não informada no nome)";
                }
                break;
            case games::TitleKind::Dlc:
                if (!gameInstalled) { state = "DLC de jogo não instalado"; missing = true; break; }
                missing = !game->second.dlcs.count(f.ref.id);
                state = missing ? "DLC nova" : "DLC já instalada";
                break;
            default:
                state = "sem identificação no nome";
                ++unknown;
                break;
        }
        if (f.ref.kind != games::TitleKind::Unknown && !missing) ++already;
        if (missing) {
            everything.push_back(f.path);
            if (gameInstalled && f.ref.kind != games::TitleKind::Base) forInstalled.push_back(f.path);
        }
        lines.push_back(gameName + ": " + state);
    }
    std::string list;
    for (const auto& line : lines) list += "- " + line + "\n";
    while (!g_quit && !g_session.menuPending) {
        std::string text = std::to_string(found.size()) + " arquivos. Para os jogos instalados faltam " +
            std::to_string(forInstalled.size()) + " (atualizações e DLCs). Já instalados: " + std::to_string(already) + ".";
        if (unknown) text += " Sem identificação: " + std::to_string(unknown) + ".";
        std::vector<std::string> options = {"Voltar", "Ver a lista"};
        if (!forInstalled.empty()) options.push_back("Instalar atualizações e DLCs dos jogos instalados (" + std::to_string(forInstalled.size()) + ")");
        if (!everything.empty()) options.push_back("Instalar tudo o que falta (" + std::to_string(everything.size()) + ")");
        if (!everything.empty()) options.push_back("Pôr tudo o que falta na fila");
        const int choice = modal("Atualizações e DLCs", text, options, options.size() > 2 ? 2 : 1);
        if (choice <= 0) return;
        const std::string& picked = options[size_t(choice)];
        if (choice == 1) { message("Atualizações e DLCs", wrapText(list, 60)); continue; }
        if (picked.rfind("Instalar atualizações", 0) == 0) { installJobs(localJobs(forInstalled)); return; }
        if (picked.rfind("Instalar tudo", 0) == 0) { installJobs(localJobs(everything)); return; }
        if (picked.rfind("Pôr tudo", 0) == 0) { queueJobs(localJobs(everything)); return; }
    }
}

// Navegador simples do HD/pendrive: pastas e jogos.
static void installFromUsbDrive() {
    std::vector<sfm::games::UsbDrive> drives;
    std::string error;
    g_cancel = false;
    const bool ok = sfm::games::usbDrivesOpen(drives, [](const std::string& status) {
        return installWait("Instalar de HD ou pendrive", status);
    }, error);
    const bool cancelled = g_cancel;
    g_cancel = false;
    struct Close { ~Close() { sfm::games::usbDrivesClose(); } } close;
    if (!ok) { if (!cancelled) message("HD ou pendrive", wrapText(error, 52)); return; }
    size_t which = 0;
    if (drives.size() > 1) {
        std::vector<std::string> labels;
        for (const auto& drive : drives) labels.push_back(drive.label);
        const int choice = modal("HD ou pendrive", "Escolha a unidade.", labels, 0);
        if (choice < 0) return;
        which = size_t(choice);
    }
    const std::string root = drives[which].mount;
    std::string folder = root;
    while (!g_quit && !g_session.menuPending) {
        std::vector<std::string> dirs, games;
        for (const auto& name : listNames(folder)) {
            if (!name.empty() && name[0] == '.') continue;
            struct stat st {};
            const std::string full = join(folder, name);
            if (stat(full.c_str(), &st) != 0) continue;
            if (S_ISDIR(st.st_mode)) dirs.push_back(name);
            else if (sfm::games::isInstallable(name)) games.push_back(name);
        }
        std::sort(dirs.begin(), dirs.end());
        std::sort(games.begin(), games.end());
        std::vector<std::string> options;
        const bool atRoot = folder == root;
        options.push_back(atRoot ? "Sair do HD" : "Voltar uma pasta");
        if (!games.empty()) options.push_back("Instalar todos os jogos desta pasta (" + std::to_string(games.size()) + ")");
        const bool extras = !games.empty();
        if (extras) options.push_back("Atualizações e DLCs desta pasta");
        for (const auto& dir : dirs) options.push_back("[pasta] " + dir);
        for (const auto& game : games) options.push_back(game);
        const int choice = modal(drives[which].label, folder, options, 0);
        if (choice <= 0) {
            if (choice < 0 || atRoot) return;
            folder = folder.substr(0, folder.find_last_of('/', folder.size() - 2) + 1);
            continue;
        }
        size_t index = size_t(choice) - 1;
        if (!games.empty()) {
            if (index == 0) {
                std::vector<std::string> paths;
                for (const auto& game : games) paths.push_back(join(folder, game));
                installOrQueue(localJobs(paths));
                continue;
            }
            if (index == 1) { updatesAndDlcScreen(folder); continue; }
            index -= 2;
        }
        if (index < dirs.size()) { folder = join(folder, dirs[index]) + "/"; continue; }
        installOrQueue(localJobs({join(folder, games[index - dirs.size()])}));
    }
}

// ---------------------------------------------------------------- pelo navegador do celular

static void installFromPhoneBrowser() {
    const std::string folder = std::string(sfm::paths::kAppRoot) + "/recebidos";
    std::vector<std::string> received;
    std::string error;
    g_cancel = false;
    WakeLock wake("receber-navegador");
    const bool ok = sfm::web::receiveGames(folder, [](const sfm::web::ReceiveStatus& status) {
        std::string text = "No celular (mesmo Wi-Fi), abra o navegador e digite:\n" + status.address +
                           "\nDepois escolha os jogos e toque em Enviar.";
        std::string detail;
        if (!status.current.empty())
            detail = "Recebendo " + status.current + ": " + fmtSize(status.done) + " de " + fmtSize(status.total);
        else if (!status.received.empty())
            detail = std::to_string(status.received.size()) + " jogo(s) recebido(s). Envie mais ou aperte B para instalar.";
        else
            detail = "Aguardando o celular. B para sair.";
        return installWait("Instalar pelo navegador do celular", text + "\n\n" + detail);
    }, received, error);
    wake.release();
    g_cancel = false;
    refreshSpace();
    if (!ok) { message("Navegador do celular", wrapText(error, 52)); return; }
    if (received.empty()) return;
    const auto jobs = localJobs(received);
    const int choice = modal("Jogos recebidos",
        std::to_string(received.size()) + " jogo(s) recebido(s) na pasta switch/SwitchFileManager/recebidos.",
        {"Deixar no cartão", "Instalar agora", "Instalar e apagar os recebidos que instalarem"}, 2);
    if (choice <= 0) return;
    const auto results = installJobs(jobs);
    if (choice == 2) {
        for (size_t i = 0; i < jobs.size(); ++i)
            if (results[i]) unlink(jobs[i].path.c_str());
        refreshSpace();
        reloadBoth();
    }
}

// ---------------------------------------------------------------- jogos instalados

static std::string titleVersionText(std::uint32_t version) {
    return "v" + std::to_string(version);
}

static void savesForGame(std::uint64_t appId, const std::string& name);

static void moveInstalledGame(const sfm::games::InstalledGame& game, const std::string& name, bool toSd,
                              const sfm::games::GamePlacement& where) {
    const u64 size = toSd ? where.sizeConsole : where.sizeSd;
    u64 free = 0;
    const bool knowFree = sfm::games::freeSpace(toSd, free);
    const std::string dest = toSd ? "cartão microSD" : "memória do console";
    if (knowFree && free < size + (64ull << 20)) {
        message("Mover jogo", "Falta espaço: o jogo ocupa " + fmtSize(size) + " e o destino tem " + fmtSize(free) + " livres.");
        return;
    }
    if (modal("Mover jogo", wrapText("Mover \"" + name + "\" (" + fmtSize(size) + ") para o " + dest + "?\n"
              "Cada parte é copiada e conferida; a origem só é apagada depois que tudo conferir. "
              "Não desligue o console durante a cópia.", 52),
              {"Cancelar", "Mover"}, 0) != 1)
        return;
    WakeLock wake("mover-jogo");
    g_cancel = false;
    beginTransferProgress();
    g_pCountFiles = false;
    g_pTitle = "Movendo jogo";
    g_pName = name;
    g_pTotal = size;
    std::string error;
    const bool ok = sfm::games::moveGame(game.appId, toSd, [&](std::uint64_t done, std::uint64_t total) {
        g_pDone = done;
        g_pTotal = total;
        tickProgress();
        return !g_cancel && !g_quit;
    }, error);
    wake.release();
    g_progressVisible = false;
    g_cancel = false;
    refreshSpace();
    sfm_diag::write("MOVER_JOGO", "destino=" + std::string(toSd ? "microsd" : "console") + " resultado=" + (ok ? "ok" : "erro") +
                                  (error.empty() ? "" : " detalhe=" + error));
    message(ok ? "Jogo movido" : "Mover jogo", wrapText(ok ? "\"" + name + "\" agora está no " + dest + "." : error, 52));
}

//installedGamesMenu é definida junto da UI da loja (usa StorePanel/StoreArtwork).

// ---------------------------------------------------------------- saves

static const char* kSaveDevice = "sfmsave";

static std::string savesRoot() { return std::string(sfm::paths::kAppRoot) + "/saves"; }

static bool copySaveTree(const std::string& title, const std::string& src, const std::string& dst, bool toConsole,
                         std::string& error, bool allowCancel = true) {
    g_cancel = false;
    beginTransferProgress();
    g_pCountFiles = false;
    g_pTitle = title;
    const bool ok = sfm::games::copyTree(src, dst, [&](std::uint64_t done, std::uint64_t total, const std::string& file) {
        g_pDone = done;
        g_pTotal = total;
        g_pName = file;
        tickProgress();
        // Restaurando: parar no meio deixaria o save do console pela metade,
        // então o B não interrompe (só sair do app, que já pede confirmação).
        // Na restauração nem o pedido de sair interrompe: termina a cópia antes.
        return !allowCancel || (!g_cancel && !g_quit);
    }, toConsole ? std::function<bool()>([] { return sfm::games::commitSave(kSaveDevice); }) : std::function<bool()>(), error);
    g_progressVisible = false;
    g_cancel = false;
    return ok;
}

static void removeSaveTree(const std::string& dir) {
    std::string ignored;
    sfm::games::clearTree(dir, ignored);
    rmdir(dir.c_str());
}

// Faz backup no cartão; devolve a pasta criada (vazia se falhou).
static std::string backupSaveToCard(const sfm::games::SaveEntry& save, const std::string& gameName, bool quiet) {
    std::string error;
    if (!sfm::games::mountSave(save, false, kSaveDevice, error)) { message("Backup do save", wrapText(error, 52)); return {}; }
    const std::string dst = savesRoot() + "/" + sfm::games::backupGameFolder(gameName, save.appId) + "/" +
                            sfm::games::safeFolderName(save.userName) + "/" + sfm::games::backupStamp(std::time(nullptr));
    WakeLock wake("backup-save");
    const bool ok = copySaveTree("Backup do save", std::string(kSaveDevice) + ":/", dst, false, error);
    sfm::games::unmountSave(kSaveDevice);
    wake.release();
    sfm_diag::write("BACKUP_SAVE", std::string("resultado=") + (ok ? "ok" : "erro"));
    if (!ok) { removeSaveTree(dst); message("Backup do save", wrapText(error, 52)); return {}; }
    if (!quiet) message("Backup do save", wrapText("Backup salvo no cartão em switch/SwitchFileManager/saves.", 52));
    return dst;
}

static bool restoreSaveFrom(const sfm::games::SaveEntry& save, const std::string& gameName, const std::string& src,
                            const std::string& label) {
    if (modal("Restaurar save", wrapText("Trocar o save de \"" + gameName + "\" (" + save.userName + ") pelo backup " + label +
              "?\nO save atual é apagado. Antes disso, o app faz um backup automático dele no cartão. Feche o jogo antes.", 52),
              {"Cancelar", "Restaurar"}, 0) != 1)
        return false;
    const std::string safety = backupSaveToCard(save, gameName, true);
    if (safety.empty()) return false;
    std::string error;
    if (!sfm::games::mountSave(save, true, kSaveDevice, error)) { message("Restaurar save", wrapText(error, 52)); return false; }
    WakeLock wake("restaurar-save");
    const std::string root = std::string(kSaveDevice) + ":/";
    bool ok = sfm::games::clearTree(root, error) && sfm::games::commitSave(kSaveDevice);
    if (!ok && error.empty()) error = "O console recusou apagar o save antigo.";
    if (ok) ok = copySaveTree("Restaurando save", src, root, true, error, false);
    if (ok && !sfm::games::commitSave(kSaveDevice)) { ok = false; error = "O console recusou gravar o save."; }
    bool rolledBack = false;
    if (!ok) {
        // Algo falhou no meio: devolve o save que estava antes (o backup
        // automático feito há pouco), para o jogo não ficar com save pela metade.
        std::string ignored;
        rolledBack = sfm::games::clearTree(root, ignored) &&
                     copySaveTree("Devolvendo o save anterior", safety, root, true, ignored, false) &&
                     sfm::games::commitSave(kSaveDevice);
    }
    sfm::games::unmountSave(kSaveDevice);
    wake.release();
    sfm_diag::write("RESTAURAR_SAVE", std::string("resultado=") + (ok ? "ok" : rolledBack ? "erro_devolvido" : "erro"));
    message(ok ? "Save restaurado" : "Restaurar save",
            wrapText(ok ? "Pronto. Abra o jogo para conferir." :
                     rolledBack ? error + "\nO save que estava antes foi devolvido; nada mudou no jogo." :
                     error + "\nO backup automático do save anterior está em switch/SwitchFileManager/saves.", 52));
    return ok;
}

static bool driveSavesFolder(std::string& folderId) {
    if (!ensureDriveLoginSimple()) return false;
    std::string appFolder;
    if (!gd::ensureAppFolder(appFolder)) { message("Google Drive", wrapText(gd::lastError(), 52)); return false; }
    std::vector<gd::Item> items;
    if (gd::listFolder(appFolder, items))
        for (const auto& item : items)
            if (item.dir && item.name == "Saves do Switch") { folderId = item.id; return true; }
    if (!gd::createFolder(appFolder, "Saves do Switch", folderId)) { message("Google Drive", wrapText(gd::lastError(), 52)); return false; }
    return true;
}

static void uploadSaveBackup(const std::string& folder, const sfm::games::SaveEntry& save, const std::string& gameName) {
    std::string driveFolder;
    if (!driveSavesFolder(driveFolder)) return;
    const std::string zipName = sfm::games::backupGameFolder(gameName, save.appId) + " " +
                                sfm::games::safeFolderName(save.userName) + " " + baseName(folder) + ".zip";
    const std::string temp = savesRoot() + "/.envio";
    mkdir(temp.c_str(), 0777);
    const std::string zipPath = temp + "/" + zipName;
    unlink(zipPath.c_str());
    std::vector<std::string> children;
    for (const auto& name : listNames(folder)) children.push_back(join(folder, name));
    beginTransferProgress();
    g_pTitle = "Enviando save ao Google Drive";
    g_pName = zipName;
    bool ok = !children.empty() && zx::compress(children, zipPath, 6, &g_zbridge);
    std::string error = ok ? "" : children.empty() ? "O save está vazio." : zx::lastError();
    if (ok) {
        struct stat st {};
        stat(zipPath.c_str(), &st);
        g_pDone = 0;
        g_pTotal = u64(st.st_size);
        ok = gd::uploadFile(zipPath, driveFolder, zipName, &g_bridge);
        if (!ok) error = gd::lastError();
    }
    unlink(zipPath.c_str());
    g_progressVisible = false;
    g_cancel = false;
    message(ok ? "Save no Google Drive" : "Google Drive",
            wrapText(ok ? "Enviado para a pasta \"Saves do Switch\" do app no seu Drive." : error, 52));
}

static void restoreFromDrive(const sfm::games::SaveEntry& save, const std::string& gameName) {
    std::string driveFolder;
    if (!driveSavesFolder(driveFolder)) return;
    showBusy({"Saves no Google Drive", "Lendo a pasta...", ""});
    std::vector<gd::Item> items, matches;
    if (!gd::listFolder(driveFolder, items)) { message("Google Drive", wrapText(gd::lastError(), 52)); return; }
    char id[24];
    std::snprintf(id, sizeof id, "[%016llX]", static_cast<unsigned long long>(save.appId));
    for (const auto& item : items)
        if (!item.dir && item.name.find(id) != std::string::npos && endsWithZip(item.name)) matches.push_back(item);
    std::sort(matches.begin(), matches.end(), [](const gd::Item& a, const gd::Item& b) { return a.name > b.name; });
    if (matches.empty()) { message("Saves no Google Drive", "Nenhum backup deste jogo no Drive."); return; }
    std::vector<std::string> names = {"Cancelar"};
    for (const auto& item : matches) names.push_back(sfm::i18n::literal(item.name));
    const int pick = modal("Restaurar do Google Drive", "Escolha o backup.", names, 1);
    if (pick <= 0) return;
    const gd::Item item = matches[size_t(pick - 1)];
    const std::string temp = savesRoot() + "/.baixado";
    removeSaveTree(temp);
    mkdir(savesRoot().c_str(), 0777);
    mkdir(temp.c_str(), 0777);
    const std::string zipPath = temp + "/save.zip", dir = temp + "/conteudo";
    beginTransferProgress();
    g_pTitle = "Baixando save do Google Drive";
    g_pName = item.name;
    g_pTotal = item.size;
    bool ok = gd::downloadFile(item, zipPath, &g_bridge);
    std::string error = ok ? "" : gd::lastError();
    int skipped = 0;
    if (ok) { ok = zx::extract(zipPath, dir, &g_zbridge, skipped); if (!ok) error = zx::lastError(); }
    if (ok && skipped > 0) {
        // Backup incompleto (item protegido, caminho inseguro ou formato não
        // suportado): não troca o save do console por uma cópia faltando partes.
        ok = false;
        error = std::to_string(skipped) + " arquivo(s) do backup não puderam ser lidos. O save do console não foi trocado.";
    }
    g_progressVisible = false;
    g_cancel = false;
    if (ok) restoreSaveFrom(save, gameName, dir, "do Drive " + item.name);
    else message("Google Drive", wrapText(error, 52));
    removeSaveTree(temp);
}

static void saveActions(const sfm::games::SaveEntry& save, const std::string& gameName) {
    const std::string gameFolder = savesRoot() + "/" + sfm::games::backupGameFolder(gameName, save.appId);
    while (!g_quit && !g_session.menuPending) {
        const auto backups = sfm::games::listBackups(gameFolder);
        const int choice = modal("Save: " + gameName, wrapText("Usuário: " + save.userName + " · " + fmtSize(save.size) +
                                 "\nBackups no cartão: " + std::to_string(backups.size()), 52),
                                 {"Voltar", "Fazer backup no cartão", "Fazer backup no cartão e no Google Drive",
                                  "Restaurar um backup do cartão", "Restaurar do Google Drive"}, 1);
        if (choice <= 0) return;
        if (choice == 1) backupSaveToCard(save, gameName, false);
        else if (choice == 2) {
            const std::string folder = backupSaveToCard(save, gameName, true);
            if (!folder.empty()) uploadSaveBackup(folder, save, gameName);
        } else if (choice == 3) {
            if (backups.empty()) { message("Restaurar save", "Nenhum backup deste jogo no cartão."); continue; }
            std::vector<std::string> names = {"Cancelar"};
            for (const auto& b : backups) names.push_back(b);
            const int pick = modal("Restaurar do cartão", "Escolha o backup (usuário/data).", names, 1);
            if (pick > 0) restoreSaveFrom(save, gameName, gameFolder + "/" + backups[size_t(pick - 1)], backups[size_t(pick - 1)]);
        } else if (choice == 4) restoreFromDrive(save, gameName);
    }
}

static void savesMenuFiltered(std::uint64_t onlyApp, const std::string& onlyName) {
    showBusy({"Saves", "Lendo os saves do console...", ""});
    std::vector<sfm::games::SaveEntry> saves;
    std::string error;
    if (!sfm::games::listSaves(saves, error)) { message("Saves", wrapText(error, 52)); return; }
    if (onlyApp) {
        std::vector<sfm::games::SaveEntry> keep;
        for (const auto& s : saves) if (s.appId == onlyApp) keep.push_back(s);
        saves = keep;
    }
    auto gameOf = [&](const sfm::games::SaveEntry& s) {
        if (!s.gameName.empty()) return s.gameName;
        return onlyName.empty() ? sfm::games::formatTitleId(s.appId) : onlyName;
    };
    std::sort(saves.begin(), saves.end(), [&](const auto& a, const auto& b) {
        return lower(gameOf(a) + a.userName) < lower(gameOf(b) + b.userName);
    });
    if (saves.empty()) { message("Saves", "Nenhum save encontrado."); return; }
    if (saves.size() == 1 && onlyApp) { saveActions(saves[0], gameOf(saves[0])); return; }
    int selected = 0;
    while (!g_quit && !g_session.menuPending) {
        std::vector<std::string> options;
        for (const auto& s : saves) options.push_back(gameOf(s) + " · " + s.userName);
        const int choice = modal("Saves (" + std::to_string(saves.size()) + ")",
                                 "Backup e restauração. Feche o jogo antes de restaurar.", options, selected);
        if (choice < 0) return;
        selected = choice;
        saveActions(saves[size_t(choice)], gameOf(saves[size_t(choice)]));
    }
}

static void savesForGame(std::uint64_t appId, const std::string& name) { savesMenuFiltered(appId, name); }

static void installMenu() {
    nav::MenuScope level(g_menuStack, "Instalar jogos");
    while (!g_quit && !g_session.menuPending) {
        const int choice = modal("Instalar jogos",
            "Jogos no microSD ou no Google Drive: aperte A sobre o arquivo.",
            {"Por link da internet", "Pela rede local (celular)", "Pelo cabo USB (celular)", "De HD ou pendrive (USB)",
             "Fila de instalação (" + std::to_string(g_installQueue.size()) + ")", "Atualizações e DLCs da pasta atual",
             "Pelo navegador do celular (sem outro app)", "Jogos instalados", "Saves: backup e restauração"},
            level.selection());
        if (choice < 0) return;
        level.selection(choice);
        if (choice == 0) installFromLink();
        else if (choice == 1) installFromLocalNetwork();
        else if (choice == 2) installFromUsbCable();
        else if (choice == 3) installFromUsbDrive();
        else if (choice == 4) installQueueMenu();
        else if (choice == 5) {
            const Pane& pane = panes[active];
            if (pane.drive) message("Atualizações e DLCs", "Abra uma pasta do microSD com os jogos.");
            else updatesAndDlcScreen(pane.path);
        } else if (choice == 6) installFromPhoneBrowser();
        else if (choice == 7) installedGamesMenu();
        else if (choice == 8) savesMenuFiltered(0, "");
    }
}

static std::vector<InstallJob> selectedGameJobs() {
    Pane& pane = panes[active];
    std::vector<InstallJob> jobs;
    for (const auto& item : selection(pane)) {
        if (item.dir || item.gdoc || !sfm::games::isInstallable(item.name)) return {};
        if (pane.drive) jobs.push_back(driveJob(item));
        else {
            InstallJob job;
            job.name = item.name;
            job.path = join(pane.path, item.name);
            job.size = item.size;
            jobs.push_back(job);
        }
    }
    return jobs;
}

static void queueSelectedGames() {
    const auto jobs = selectedGameJobs();
    if (jobs.empty()) { message("Fila de instalação", "Selecione somente arquivos NSP, NSZ, XCI ou XCZ."); return; }
    queueJobs(jobs);
}

static void installSelectedGames() {
    Pane& pane = panes[active];
    std::vector<InstallJob> jobs;
    for (const auto& item : selection(pane)) {
        if (item.dir || item.gdoc || !sfm::games::isInstallable(item.name)) {
            message("Instalar jogo", "Selecione somente arquivos NSP, NSZ, XCI ou XCZ.");
            return;
        }
        if (pane.drive) jobs.push_back(driveJob(item));
        else {
            InstallJob job;
            job.name = item.name;
            job.path = join(pane.path, item.name);
            job.size = item.size;
            jobs.push_back(job);
        }
    }
    installJobs(jobs);
}

static void extractSelectedZips() {
    Pane& p = panes[active];
    if (p.drive) { message("ZIP", "Baixe os arquivos para o microSD antes de extrair."); return; }
    auto selected = selection(p); // instantâneo, pois a extração atualiza os painéis
    if (selected.empty()) return;
    std::vector<std::string> sources;
    for (const auto& item : selected) {
        if (item.dir || !endsWithZip(item.name)) {
            message("ZIP", "A extração em lote exige somente arquivos .zip.");
            return;
        }
        sources.push_back(join(p.path, item.name));
    }
    const int dest = g_singlePane
        ? modal("Extrair ZIP" + std::string(sources.size() > 1 ? "s" : ""),
                std::to_string(sources.size()) + " arquivo(s). Cada ZIP será extraído em pasta própria, nesta pasta.",
                {"Cancelar", "Extrair aqui"}, 1)
        : modal("Extrair ZIP" + std::string(sources.size() > 1 ? "s" : ""),
        std::to_string(sources.size()) + " arquivo(s). Cada ZIP será extraído em pasta própria.\nEscolha o destino.",
        {"Cancelar", "Na pasta do painel ativo", "Na pasta do outro painel"}, 1);
    if (dest <= 0) return;
    Pane& target = panes[dest == 1 ? active : 1 - active];
    if (target.drive) { message("ZIP", "A pasta de destino precisa estar no microSD."); return; }
    std::string targetPath = target.path;
    for (const auto& source : sources) {
        if (!doExtractZip(source, targetPath)) break;
    }
}
static const char* contextualLabel(sfm::ui::actions::Command action) {
    using C = sfm::ui::actions::Command;
    switch (action) {
        case C::Copy: return "Copiar";
        case C::Move: return "Mover";
        case C::SelectAll: return "Selecionar tudo";
        case C::ClearAll: return "Desmarcar tudo";
        case C::Delete: return "Excluir";
        case C::Rename: return "Renomear";
        case C::CompressZip: return "Compactar em ZIP";
        case C::ExtractZip: return "Extrair ZIP";
        case C::InstallGame: return "Instalar jogo";
        case C::QueueInstall: return "Pôr na fila de instalação";
    }
    return "Desconhecido";
}
// Painel de acesso comum. Ainda preserva filas locais e operações remotas distintas;
// não anuncia indevidamente uma fila unificada que o motor ainda não possui.
static void helpMenu() {
    std::string lastGuide; // por visita: ao reabrir a Ajuda, desenha de novo
    nav::MenuScope level(g_menuStack, "Ajuda e atalhos");
    Guide guide;
    DirectionRepeat repeat;
    while (!g_quit && !g_session.menuPending && appletMainLoop()) {
        padUpdate(&pad); updateTouch(); pump();
        const u64 down = padGetButtonsDown(&pad);
        if (down & HidNpadButton_Plus) { g_session.menu(); return; }
        if (down & HidNpadButton_Minus) { if (!operationActiveNow()) g_session.home(); return; }
        if (down & HidNpadButton_B) { if (guide.back()) return; }
        const auto direction = readDirection(repeat);
        guide.move(direction.x, direction.y);
        if (down & HidNpadButton_ZL) guide.turn(-1);
        if (down & HidNpadButton_ZR) guide.turn(1);
        if (down & HidNpadButton_A) guide.open();
        if (tp.released && !tp.moved) {
            if (inRect(tp.x, tp.y, 80, 616, 260, 58)) { if (guide.back()) return; }
            else guide.touch(tp.x, tp.y);
        }
        const std::string signature = std::to_string(guide.selected) + "/" +
            std::to_string(guide.chapter) + "/" + std::to_string(guide.page) + g_indexNotice;
        if (signature != lastGuide) { lastGuide = signature; guide.draw(); present(); }
        else svcSleepThread(10000000ULL);
    }
}
static void quickMenu(bool operationActive) {
    if (g_quickOpen || g_startupBusy)
        return;
    operationActive = operationActive || g_progressVisible || g_operationDepth > 0;
    g_quickOpen = true;
    struct Reset {
        ~Reset() { g_quickOpen = false; }
    } reset;
    nav::MenuScope level(g_menuStack, "Durante a operação");
    if (!operationActive && gd::preparation::state() == gd::preparation::State::Idle) startDrivePreparation();
    while (!g_quit && !g_session.menuPending) {
        int choice = modal("Durante a operação",
                           operationActive ? "Há uma operação em andamento. Abrir este menu não a cancela."
                                           : "Escolha um serviço. Para sair, use o menu +.",
                           {driveMenuLabel(),
                            "Servidor FTP (" + std::string(wifi::running() ? "ativo" : "desligado") + ")",
                            "Instalar jogos (link, rede, cabo USB, HD)"},
                           level.selection());
        if (choice < 0)
            return;
        level.selection(choice);
        if (choice == 0) {
            if (operationActive)
                message("Operação em andamento",
                        "O acesso ao Drive estará disponível quando a operação atual terminar. Você pode "
                        "voltar sem interrompê-la, ou usar o cancelamento indicado na tela da operação.");
            else
                cloudMenu();
        } else if (choice == 1)
            wifiMenu();
        else if (choice == 2) {
            if (operationActive)
                message("Operação em andamento", "Termine a operação atual antes de instalar um jogo.");
            else
                installMenu();
        }
    }
}
// ---------------------------------------------------------------- liberar espaço

// Devolve true quando abriu a pasta de um item (a tela Início deve fechar e mostrar a lista).
static bool freeSpaceMenu() {
    namespace cleanup = sfm::cleanup;
    g_cancel = false;
    const cleanup::Report report = cleanup::scan("sdmc:/", 15, [](std::uint64_t files) {
        return installWait("Liberar espaço", std::to_string(files) + " arquivos lidos no cartão...\nB cancela.");
    });
    const bool cancelled = report.cancelled || g_cancel;
    g_cancel = false;
    if (cancelled || g_quit || g_session.menuPending) return false;
    std::uint64_t leftoverBytes = 0;
    bool placeholders = false;
    for (const auto& item : report.leftovers) {
        leftoverBytes += item.bytes;
        if (item.kind == cleanup::Leftover::InstallPlaceholder) placeholders = true;
    }
    auto shortPath = [](const std::string& path) { return path.rfind("sdmc:", 0) == 0 ? path.substr(5) : path; };
    while (!g_quit && !g_session.menuPending) {
        const std::string text = std::to_string(report.files) + " arquivos, " + fmtSize(report.bytes) + " no cartão.\n" +
            (report.leftovers.empty() ? std::string("Nenhum resto para apagar.")
                                      : std::to_string(report.leftovers.size()) + " restos que podem ser apagados: " + fmtSize(leftoverBytes) + ".");
        std::vector<std::string> options = {"Voltar", "Ver os maiores arquivos", "Ver as maiores pastas"};
        if (!report.leftovers.empty()) {
            options.push_back("Ver os restos");
            options.push_back("Apagar os restos (" + fmtSize(leftoverBytes) + ")");
        }
        const int choice = modal("Liberar espaço", text, options, report.leftovers.empty() ? 1 : 4);
        if (choice <= 0) return false;
        if (choice == 1 || choice == 2) {
            const auto& list = choice == 1 ? report.largestFiles : report.largestFolders;
            std::vector<std::string> labels = {"Voltar"};
            for (const auto& item : list) labels.push_back(sfm::i18n::literal(fmtSize(item.bytes) + "  " + shortPath(item.path)));
            const int pick = modal(choice == 1 ? "Maiores arquivos" : "Maiores pastas",
                                   "Escolha um item para abrir a pasta dele no painel. Apague pelo menu X, com confirmação.\n"
                                   "Jogos instalados: apague em Início › Jogos instalados.", labels, 0);
            if (pick > 0) {
                const std::string& path = list[size_t(pick) - 1].path;
                const size_t slash = path.find_last_of('/');
                Pane& pane = panes[active];
                // Abre a pasta do item na lista (se a tela mostrava o Drive, volta para o cartão).
                if (pane.drive) {  // guarda onde estava no Drive, como o R3 faz
                    pane.driveView.path = pane.path; pane.driveView.dstack = pane.dstack;
                    pane.driveView.cur = pane.cur; pane.driveView.scroll = pane.scroll;
                    pane.driveView.filter = pane.filter; pane.driveView.visited = true;
                }
                pane.drive = false;
                pane.dstack.clear();
                pane.filter.clear();
                pane.marks.clear();
                pane.path = slash == std::string::npos ? std::string("sdmc:/")
                          : (path.compare(0, slash, "sdmc:") == 0 ? std::string("sdmc:/") : path.substr(0, slash));
                pane.cur = 0; pane.scroll = 0;
                pane.reload(path.substr(slash + 1));
                return true;
            }
            continue;
        }
        if (choice == 3) {
            std::string list;
            for (const auto& item : report.leftovers)
                list += "- " + std::string(cleanup::describe(item.kind)) + ": " + shortPath(item.path) + " (" + fmtSize(item.bytes) + ")\n";
            message("Restos", wrapText(list, 60));
            continue;
        }
        std::map<cleanup::Leftover, std::pair<size_t, std::uint64_t>> kinds;
        for (const auto& item : report.leftovers) { kinds[item.kind].first++; kinds[item.kind].second += item.bytes; }
        std::string detail;
        for (const auto& [kind, info] : kinds)
            detail += "- " + std::string(cleanup::describe(kind)) + ": " + std::to_string(info.first) + " (" + fmtSize(info.second) + ")\n";
        if (placeholders) detail += "Se o Switch estiver baixando algo do eShop, esse download recomeça do zero.\n";
        const int confirm = modal("Apagar os restos?", detail + "Jogos, saves e seus arquivos não são tocados. Não dá para desfazer.",
                                  {"Cancelar", "Apagar " + std::to_string(report.leftovers.size()) + " restos"}, 0);
        if (confirm != 1) continue;
        size_t removed = 0;
        std::uint64_t freed = 0;
        std::vector<std::string> failures;
        for (const auto& item : report.leftovers) {
            showBusy({"Liberar espaço", "Apagando restos...", shortPath(item.path)});
            std::string error;
            if (cleanup::removeLeftover(item, error)) { ++removed; freed += item.bytes; }
            else failures.push_back(error);
        }
        sfm_diag::write("LIBERAR_ESPACO", "apagados=" + std::to_string(removed) + " bytes=" + std::to_string(freed) +
                                          " falhas=" + std::to_string(failures.size()));
        refreshSpace();
        reloadBoth();
        std::string summary = std::to_string(removed) + " restos apagados, " + fmtSize(freed) + " liberados.";
        for (const auto& failure : failures) summary += "\n" + failure;
        message("Liberar espaço", wrapText(summary, 52));
        return false;
    }
    // saía do laço com g_quit/menuPending sem devolver nada (aviso do clang):
    // fecha como "nada a abrir no painel", igual ao choice <= 0.
    return false;
}

static void aboutScreen() {
    bool drawn = false;
    for (;;) {
        if (g_quit || g_session.menuPending) return;
        if (!appletMainLoop()) { g_quit = true; return; }
        padUpdate(&pad);
        updateTouch();
        pump(); // FTP, índice e Drive continuam andando
        const u64 pressed = padGetButtonsDown(&pad);
        if (pressed & HidNpadButton_Plus) { g_session.menu(); return; }
        if (pressed & HidNpadButton_Minus) {
            if (!operationActiveNow()) g_session.home();
            return;
        }
        if (pressed & (HidNpadButton_A | HidNpadButton_B | HidNpadButton_X)) return;
        if (tp.released && !tp.moved && inRect(tp.x, tp.y, 896, 637, 240, 46)) return;
        if (!drawn) {
            drawn = true;
            drawMain();
            drawAbout({SFM_VERSION, SFM_BUILD_ID,
                g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"});
            present();
        } else {
            svcSleepThread(10000000ULL);
        }
    }
}
// "Me pague um cafezinho!": a doação da tela Sobre em tela própria.
static void coffeeScreen() {
    bool drawn = false;
    for (;;) {
        if (g_quit || g_session.menuPending) return;
        if (!appletMainLoop()) { g_quit = true; return; }
        padUpdate(&pad);
        updateTouch();
        pump(); // FTP, índice e Drive continuam andando
        const u64 pressed = padGetButtonsDown(&pad);
        if (pressed & HidNpadButton_Plus) { g_session.menu(); return; }
        if (pressed & HidNpadButton_Minus) return; // − leva ao Início, onde já estamos
        if (pressed & (HidNpadButton_A | HidNpadButton_B)) return;
        if (tp.released && !tp.moved && inRect(tp.x, tp.y, 140 + 1000 - 280, 70 + 580 - 74, 240, 46)) return;
        if (!drawn) {
            drawn = true;
            drawDonation();
            present();
        } else {
            svcSleepThread(10000000ULL);
        }
    }
}
static void systemMenu() {
    nav::MenuScope level(g_menuStack, "Sistema");
    while (!g_quit && !g_session.menuPending) {
        const bool suppressed = largeFileWarningSuppressed();
        const auto themeLines = loadLines("tema.txt");
        const size_t theme = sfm::ui::themeIndex(themeLines.empty() ? "" : themeLines.front());
        const bool sound = installSoundEnabled();
        const bool verify = verifyBeforeInstallEnabled();
        const int choice = modal("Sistema", "",
                                 {"Atualizações", "Versão e diagnósticos", "Migração e logs",
                                  std::string("Aviso de arquivo maior que 4 GiB: ") +
                                      (suppressed ? "desativado" : "ativado"),
                                  std::string("Tema: ") + sfm::ui::kThemes[theme].name,
                                  std::string("Som ao terminar a instalação: ") + (sound ? "ligado" : "desligado"),
                                  std::string("Conferir jogos antes de instalar: ") + (verify ? "ligado" : "desligado")},
                                 level.selection());
        if (choice < 0)
            return;
        level.selection(choice);
        if (choice == 0)
            updatesMenu();
        else if (choice == 1)
            buildMenu();
        else if (choice == 2)
            logsMenu();
        else if (choice == 3)
            setLargeFileWarningSuppressed(!suppressed);
        else if (choice == 4) {
            themePicker();
        } else if (choice == 5) {
            saveLines("som-instalacao.txt", {sound ? "desligado" : "ligado"});
            if (!sound) sfm::sound::playInstallResult(true); // amostra do som
        } else if (choice == 6) {
            saveLines("conferir-jogos.txt", {verify ? "desligado" : "ligado"});
            if (!verify)
                message("Conferir jogos", wrapText("Antes de instalar um arquivo do microSD ou do HD, o app confere cada parte do "
                        "jogo. Arquivos grandes levam alguns minutos a mais.", 52));
        }
    }
}
// ================================================================ telas da repaginada (0.17)

// QR code desenhado com quadrados; o celular lê com a câmera.
static bool drawQr(const std::string& text, int x, int y, int size) {
    static std::string cachedText;
    static std::vector<uint8_t> cached;
    if (text != cachedText) {
        std::vector<uint8_t> temp(qrcodegen_BUFFER_LEN_MAX), qr(qrcodegen_BUFFER_LEN_MAX);
        if (!qrcodegen_encodeText(text.c_str(), temp.data(), qr.data(), qrcodegen_Ecc_MEDIUM, qrcodegen_VERSION_MIN,
                                  qrcodegen_VERSION_MAX, qrcodegen_Mask_AUTO, true))
            return false;
        cached = qr;
        cachedText = text;
    }
    const int n = qrcodegen_getSize(cached.data());
    const int quiet = 2, cell = std::max(1, size / (n + 2 * quiet));
    const int total = cell * (n + 2 * quiet);
    fillRound(x, y, total, total, 12, Col{255, 255, 255, 255});
    for (int j = 0; j < n; ++j)
        for (int i = 0; i < n; ++i)
            if (qrcodegen_getModule(cached.data(), i, j))
                fillRect(x + (i + quiet) * cell, y + (j + quiet) * cell, cell, cell, Col{12, 14, 20, 255});
    return true;
}

struct Tile { Icon icon; std::string title, subtitle; std::string badge; };

// Grade de cartões grandes, usada pela tela Início e pelo assistente Adicionar.
static void drawTiles(const std::vector<Tile>& tiles, int cols, int x0, int y0, int w, int h, int gap, int selected) {
    for (size_t i = 0; i < tiles.size(); ++i) {
        const int tx = x0 + int(i % cols) * (w + gap), ty0 = y0 + int(i / cols) * (h + gap);
        const bool focus = int(i) == selected;
        const int ty = focus ? ty0 - 4 : ty0;
        if (focus) {
            // halo suave atrás do cartão em foco (estilo TorrentShopNX)
            fillRound(tx - 8, ty - 8, w + 16, h + 16, 32, mix(C_BG, C_ACC, 40));
            drawShadow(tx, ty, w, h, 24, 12);
            fillRound(tx - 3, ty - 3, w + 6, h + 6, 27, C_ACC);
        }
        fillRound(tx, ty, w, h, 24, focus ? mix(C_PANEL, C_ACC, 28) : C_PANEL);
        const Col tint = iconColor(tiles[i].icon);
        const bool wide = w > 2 * h;
        const int iconR = wide ? 40 : 38;
        const int icx = tx + 24 + iconR, icy = wide ? ty + h / 2 : ty + 26 + iconR;
        fillCircle(icx, icy, iconR, mix(C_PANEL, tint, 70));
        drawIcon(tiles[i].icon, icx - 32, icy - 32, 64);
        const int textX = wide ? tx + 24 + 2 * iconR + 24 : tx + 24;
        const int textY = wide ? ty + 32 : ty + 26 + 2 * iconR + 16;
        drawText(fM, tiles[i].title, textX, textY, C_TXT, tx + w - 20 - textX);
        // Subtítulo em no máximo duas linhas, sempre dentro do cartão.
        const int subW = tx + w - 24 - textX;
        const auto lines = wrapMeasured(sfm::i18n::tr(tiles[i].subtitle), subW,
                                        [](const std::string& v) { return textWidth(fS, v); });
        for (size_t l = 0; l < lines.size() && l < 2; ++l)
            drawText(fS, l == 1 && lines.size() > 2 ? lines[l] + "…" : lines[l], textX, textY + 38 + int(l) * 25, C_READ, subW);
        // Badge de conta no canto do cartão (estilo DashboardTile.setBadge do
        // TorrentShopNX): pílula compacta com texto curto, sem quebrar o título.
        if (!tiles[i].badge.empty()) {
            const int bw = textWidth(fXS, tiles[i].badge) + 22;
            fillRound(tx + w - bw - 14, ty + 12, bw, 24, 12, C_ACCD);
            drawText(fXS, tiles[i].badge, tx + w - 25, ty + 16, C_TXT, 0, 1);
        }
    }
}

static int tileAt(int px, int py, size_t count, int cols, int x0, int y0, int w, int h, int gap) {
    for (size_t i = 0; i < count; ++i) {
        const int tx = x0 + int(i % cols) * (w + gap), ty = y0 + int(i / cols) * (h + gap);
        if (px >= tx && px < tx + w && py >= ty && py < ty + h) return int(i);
    }
    return -1;
}

static void drawScreenHeader(const std::string& title, const std::string& subtitle) {
    fillGradientV(0, 0, W, H, C_BG, mix(C_BG, Col{0, 0, 0, 255}, 70));
    drawLogo(36, 28, 56);
    drawText(fL, title, 110, 26, C_TXT, 820);
    drawText(fS, sfm::i18n::tr(subtitle), 111, 68, C_READ, 820, 0, false);
    if (g_total > 0) {
        const int bx = 960, bw = W - 36 - bx;
        const std::string t = freeOfTotal();
        if (textWidth(fXS, t) + textWidth(fXS, "microSD") + 12 <= bw)
            drawText(fXS, "microSD", bx, 34, C_DIM);
        drawText(fXS, t, W - 36, 34, C_READ, 0, 1, false);
        fillRound(bx, 60, bw, 10, 5, C_PAN2);
        const int used = (int)(bw * (double)(g_total - g_free) / (double)g_total);
        if (used > 0) fillRound(bx, 60, std::max(10, used), 10, 5, C_ACC);
    }
}

// Painéis de espera e progresso usam o mesmo fundo e cabeçalho das telas.
static void drawOperationBackdrop(bool header) {
    if (header) drawScreenHeader("Switch File Manager", "Operação em andamento");
    else fillGradientV(0, 0, W, H, C_BG, mix(C_BG, Col{0, 0, 0, 255}, 70));
}
[[maybe_unused]] static const bool g_backdropReady = (OperationPanel::backdrop = drawOperationBackdrop, true);

// Rodapé das telas cheias: dicas de tecla e o botão de toque de ajuda.
static const nav::HeaderButton kScreenHelp{1132, 650, 118, 46, "Ajuda", nav::Action::Help};
// Botão discreto do cafezinho, ao lado do Ajuda, no mesmo estilo (só no Início).
static const nav::HeaderButton kCoffee{820, 650, 300, 46, "Me pague um cafezinho!", nav::Action::Help};
static void drawCoffeeButton() {
    fillRound(kCoffee.x, kCoffee.y, kCoffee.w, kCoffee.h, kCoffee.h / 2, C_PANEL);
    drawIcon(Icon::Cat, kCoffee.x + 6, kCoffee.y + 3, 40);
    drawText(fXS, kCoffee.label, kCoffee.x + 50, kCoffee.y + 12, C_READ, kCoffee.w - 92);
    // Tecla Y discreta, para quem usa só o controle.
    fillCircle(kCoffee.x + kCoffee.w - 22, kCoffee.y + kCoffee.h / 2, 13, C_PAN2);
    drawText(fXS, "Y", kCoffee.x + kCoffee.w - 22, kCoffee.y + 12, C_ACC, 0, 2, false);
}
// Sair, pequeno, na mesma fileira (só no Início): um toque fecha o aplicativo
// na hora. No controle, baixo a partir da última linha de cartões e A.
static const nav::HeaderButton kHomeExit{690, 650, 118, 46, "Sair", nav::Action::Exit};
static void drawHomeExitButton(bool focus) {
    if (focus) fillRound(kHomeExit.x - 3, kHomeExit.y - 3, kHomeExit.w + 6, kHomeExit.h + 6, kHomeExit.h / 2 + 3, C_ACC);
    fillRound(kHomeExit.x, kHomeExit.y, kHomeExit.w, kHomeExit.h, kHomeExit.h / 2, focus ? mix(C_PANEL, C_ACC, 28) : C_PANEL);
    drawIcon(Icon::Exit, kHomeExit.x + 12, kHomeExit.y + 9, 28);
    drawText(fXS, kHomeExit.label, kHomeExit.x + 50, kHomeExit.y + 12, C_READ, kHomeExit.w - 60);
}
static void drawScreenFooter(const std::vector<std::pair<std::string, std::string>>& keys, bool coffee = false,
                             bool exitFocus = false) {
    int x = 36;
    for (const auto& k : keys) x += drawKeyHint(k.first, k.second, x, 656, C_TXT) + 22;
    if (coffee) {
        drawHomeExitButton(exitFocus);
        drawCoffeeButton();
    }
    drawHeaderButton(kScreenHelp);
}

// Laço comum das telas de cartões. Devolve o cartão escolhido ou -1 (B).
// `minusCloses`: − fecha a tela (é a mesma tecla que abre o Início).
// `backKey` (opcional): motivo do retorno -1 — 1 = B (ou toque no B do
// rodapé), 2 = − (minusCloses), 3 = botão Sair do rodapé (só com `coffee`,
// a fileira de atalhos do Início). A tela Início usa isso para consumir o B
// (piso da navegação: B no Início não sai do Início).
static int tileScreen(const std::string& title, const std::string& subtitle, const std::vector<Tile>& tiles, int cols,
                      int x0, int y0, int w, int h, int gap, int& selected,
                      const std::vector<std::pair<std::string, std::string>>& keys, bool minusCloses,
                      bool coffee = false, int* backKey = nullptr) {
    DirectionRepeat repeat;
    std::string lastDrawn;
    bool exitFocus = false; // foco no Sair do rodapé, abaixo da última linha
    selected = std::max(0, std::min(selected, int(tiles.size()) - 1));
    for (;;) {
        if (g_quit) return -1;
        if (!appletMainLoop()) { g_quit = true; return -1; }
        padUpdate(&pad);
        updateTouch();
        pump();
        if (g_session.menuPending) {
            if (g_session.homeTarget && minusCloses) { g_session.menuPending = g_session.homeTarget = false; }
            else return -1;
        }
        const u64 d = padGetButtonsDown(&pad);
        if (d & HidNpadButton_B) { if (backKey) *backKey = 1; return -1; }
        if (d & HidNpadButton_Plus) { g_session.menu(); return -1; }
        if (d & HidNpadButton_Minus) {
            if (minusCloses) { if (backKey) *backKey = 2; return -1; }
            g_session.home(); // − em qualquer tela leva ao Início
            return -1;
        }
        const auto dir = readDirection(repeat);
        if (dir.x && !exitFocus) { // anda só dentro da linha, sem pular para a próxima
            const int col = selected % cols + dir.x;
            if (col >= 0 && col < cols && selected + dir.x < int(tiles.size())) selected += dir.x;
        }
        if (dir.y) {
            const int next = selected + dir.y * cols;
            if (exitFocus) exitFocus = dir.y > 0;
            else if (next >= 0 && next < int(tiles.size())) selected = next;
            else if (coffee && dir.y > 0) exitFocus = true;
        }
        const bool exitTouch = coffee && tp.released && !tp.moved &&
                               inRect(tp.x, tp.y, kHomeExit.x, kHomeExit.y, kHomeExit.w, kHomeExit.h);
        if (exitTouch || (exitFocus && (d & HidNpadButton_A))) { if (backKey) *backKey = 3; return -1; }
        if (d & HidNpadButton_A) return selected;
        if (coffee && (d & HidNpadButton_Y)) { coffeeScreen(); lastDrawn.clear(); continue; }
        if (tp.released && !tp.moved) {
            if (inRect(tp.x, tp.y, kScreenHelp.x, kScreenHelp.y, kScreenHelp.w, kScreenHelp.h)) {
                helpMenu();
                lastDrawn.clear();
                continue;
            }
            if (coffee && inRect(tp.x, tp.y, kCoffee.x, kCoffee.y, kCoffee.w, kCoffee.h)) {
                coffeeScreen();
                lastDrawn.clear();
                continue;
            }
            const int hit = tileAt(tp.x, tp.y, tiles.size(), cols, x0, y0, w, h, gap);
            if (hit >= 0) { selected = hit; return hit; }
            // Dicas do rodapé também são botões: A abre o cartão, B volta, + abre o menu.
            int kx = 36;
            for (const auto& k : keys) {
                const int kw = keyHintWidth(k.first, k.second);
                if (inRect(tp.x, tp.y, kx - 6, 648, kw + 12, 46)) {
                    if (k.first == "A") return selected;
                    if (k.first == "B") { if (backKey) *backKey = 1; return -1; }
                    if (k.first == "+") { g_session.menu(); return -1; }
                }
                kx += kw + 22;
            }
        }
        const std::string signature = title + std::to_string(exitFocus ? -1 : selected) + std::to_string(g_free) + g_hint +
                                      std::to_string(wifi::running());
        if (signature != lastDrawn) {
            lastDrawn = signature;
            drawScreenHeader(title, subtitle);
            drawTiles(tiles, cols, x0, y0, w, h, gap, exitFocus ? -1 : selected);
            if (!g_hint.empty()) drawText(fS, g_hint, W / 2, 610, C_YEL, W - 80, 2);
            drawScreenFooter(keys, coffee, exitFocus);
            present();
        } else {
            svcSleepThread(10000000ULL);
        }
    }
}

// Pasta do microSD que recebe os arquivos: a do painel ativo, a do outro
// painel, ou a pasta "recebidos" do app quando os dois estão no Drive.
static bool protectedFolder(const std::string& path) {
    const std::string l = lower(path);
    for (const char* root : {"sdmc:/atmosphere", "sdmc:/bootloader", "sdmc:/nintendo", "sdmc:/emummc", "sdmc:/exosphere"})
        if (l == root || l.rfind(std::string(root) + "/", 0) == 0) return true;
    return false;
}
static std::string receiveFolder() {
    // Só pastas comuns do microSD; pastas do sistema (Atmosphère, bootloader,
    // Nintendo) e HD/pendrive somente leitura ficam de fora.
    for (const Pane* p : {&panes[active], &panes[1 - active]})
        if ((!g_singlePane || p == &panes[active]) && !p->drive && p->path.rfind("sdmc:/", 0) == 0 && !protectedFolder(p->path)) return p->path;
    const std::string fallback = std::string(sfm::paths::kAppRoot) + "/recebidos";
    mkdir("sdmc:/switch", 0777);
    mkdir(sfm::paths::kAppRoot, 0700);
    mkdir(fallback.c_str(), 0777); // pode ainda não existir (download por link)
    return fallback;
}

static std::string friendlyFolder(const std::string& path) {
    Pane p;
    p.path = path;
    return friendlyPath(p, 900, fS);
}

// Tela de envio pelo celular: QR code + endereço + progresso.
static bool phoneWait(const sfm::web::ReceiveStatus& status, const std::string& dest, bool listing = false) {
    if (!appletMainLoop()) { g_quit = true; return false; }
    padUpdate(&pad);
    updateTouch();
    const u64 down = padGetButtonsDown(&pad);
    const int cx = 90, cy = 100, cw = 1100, ch = 520;
    const bool finish = (down & HidNpadButton_B) ||
                        (tp.released && !tp.moved && inRect(tp.x, tp.y, cx + cw - 250, cy + ch - 70, 220, 48));
    if (finish) {
        if (status.current.empty()) g_cancel = true;
        // Arquivo chegando: parar no meio descarta o que já veio, então pergunta.
        else {
            const int stop = modal("Parar o envio?", "\"" + status.current + "\" ainda está chegando. Se parar agora, a parte já "
                                   "recebida é descartada.", {"Continuar recebendo", "Parar e descartar"}, 0);
            // + ou − dentro da pergunta não pode deixar o menu pendente durante o envio.
            g_session.menuPending = false;
            g_session.homeTarget = false;
            if (stop == 1) g_cancel = true;
        }
    }
    static u64 lastDraw = 0;
    static std::string lastSig;
    // Redesenha quando muda o que está na tela; o progresso no máximo 4 vezes
    // por segundo. Sem pausa aqui: quem dá o ritmo é a espera do servidor, e
    // uma pausa a cada bloco recebido limitava a velocidade do envio.
    const std::string sig = status.address + status.current + std::to_string(status.received.size()) +
                            std::to_string(status.links.size());
    const u64 now = progressNowMs();
    if (sig == lastSig && now - lastDraw < (status.current.empty() ? 1000u : 250u)) return !g_cancel && !g_quit;
    lastSig = sig;
    lastDraw = progressNowMs();
    drawScreenHeader("Servidor ligado", "Rede local   /   " + friendlyFolder(dest));
    drawShadow(cx, cy, cw, ch, 26, 14);
    fillRound(cx, cy, cw, ch, 26, C_PANEL);
    drawQr(status.address, cx + 40, cy + 40, 320);
    drawWrapped(fXS, "Só funciona com este código: outra pessoa na rede não consegue enviar.", cx + 40, cy + 376, 320, 24, C_DIM);
    const int tx = cx + 400, tw = cw - 440;
    drawText(fM, "1. Conecte o celular no mesmo Wi-Fi do Switch", tx, cy + 44, C_TXT, tw);
    drawText(fM, "2. Aponte a câmera para o código ao lado", tx, cy + 92, C_TXT, tw);
    drawText(fS, "ou digite no navegador:", tx + 30, cy + 132, C_READ, tw - 30);
    fillRound(tx, cy + 164, tw, 56, 14, C_PAN2);
    drawText(textWidth(fL, status.address) <= tw - 24 ? fL : fM, status.address, tx + tw / 2, cy + 172, C_ACC, tw - 24, 2, false);
    drawText(fM, listing ? "3. Cole o endereço da pasta" : "3. Cole um link ou escolha arquivos", tx, cy + 240, C_TXT, tw);
    drawText(fXS, listing ? "Use o endereço exibido pelo servidor do celular." : "Magnet ou link direto • instalação no microSD", tx, cy + 274, C_READ, tw);
    if (!status.current.empty()) {
        drawText(fS, sfm::i18n::trExact("Recebendo") + " " + status.current, tx, cy + 300, C_TXT, tw, 0, false);
        fillRound(tx, cy + 336, tw, 14, 7, C_PAN2);
        if (status.total > 0)
            fillRound(tx, cy + 336, std::max(14, int(tw * double(status.done) / double(status.total))), 14, 7, C_ACC);
        drawText(fXS, fmtSize(status.done) + " de " + fmtSize(status.total), tx, cy + 358, C_READ);
    } else if (!status.received.empty() || !status.links.empty()) {
        std::string done;
        if (!status.received.empty())
            done = std::to_string(status.received.size()) + (status.received.size() == 1 ? " arquivo" : " arquivos");
        if (!status.links.empty())
            done += (done.empty() ? "" : " e ") + std::to_string(status.links.size()) +
                    (status.links.size() == 1 ? " link" : " links");
        drawText(fS, done + ". Envie mais ou desligue para concluir.", tx, cy + 300, C_GRN, tw, 0, false);
        if (!status.received.empty()) drawText(fXS, "Último: " + status.received.back(), tx, cy + 336, C_READ, tw, 0, false);
    } else {
        drawText(fS, "Esperando o celular...", tx, cy + 300, C_READ, tw);
    }
    fillRound(cx + cw - 250, cy + ch - 70, 220, 48, 16, C_ACCD);
    drawText(fM, "B  Desligar", cx + cw - 140, cy + ch - 62, C_TXT, 0, 2);
    present();
    return !g_cancel && !g_quit;
}

static std::string receiveServerAddress() {
    std::vector<std::string> files, links;
    std::string error;
    const auto folder = receiveFolder();
    g_cancel = false;
    WakeLock wake("receber-endereco");
    const bool ok = sfm::web::receiveGames(folder, [&](const sfm::web::ReceiveStatus& status) {
        return status.links.empty() && phoneWait(status, folder, true);
    }, files, error, false, &links, true);
    g_cancel = false;
    if (!ok) message("Rede local", error);
    if (!ok || links.empty() || g_quit) return {};
    return sfm::games::normalizeServerAddress(links.front());
}

static void addLinkUrl(const std::string& url, const std::string& dest);
static void addFromPhone() {
    const std::string dest = receiveFolder();
    std::vector<std::string> received, links;
    std::string error;
    g_cancel = false;
    bool ok = false;
    {
        WakeLock wake("receber-celular");
        OperationScope operation;
        ok = sfm::web::receiveGames(dest, [&](const sfm::web::ReceiveStatus& status) {
            return status.links.empty() && phoneWait(status, dest);
        }, received, error, false, &links);
        wake.release();
    }
    g_cancel = false;
    refreshSpace();
    reloadBoth();
    if (!ok) { message("Adicionar do celular", error); return; }
    // Links colados no celular: baixa (ou instala, se for jogo) um por um.
    for (const auto& link : links) {
        if (g_quit || g_session.menuPending) break;
        g_phoneTotal = links.size();
        ++g_phoneItem;
        addLinkUrl(link, dest);
        if (g_cancel) { g_cancel = false; break; } // cancelou um: não baixa os outros
    }
    g_phoneTotal = g_phoneItem = 0;
    if (received.empty() || g_quit || g_session.menuPending) return;
    std::vector<std::string> games;
    for (const auto& path : received) {
        if (path.size() >= 8 && lower(path.substr(path.size() - 8)) == ".torrent") {
            openTorrentFile(path);
            if (received.size() == 1) return;
        } else if (sfm::games::isInstallable(path)) games.push_back(path);
    }
    const std::string where = friendlyFolder(dest);
    if (games.empty()) {
        message("Arquivos recebidos", std::to_string(received.size()) +
                (received.size() == 1 ? " arquivo chegou em " : " arquivos chegaram em ") + where + ".");
        return;
    }
    const int choice = modal("Arquivos recebidos",
        std::to_string(received.size()) + (received.size() == 1 ? " arquivo chegou" : " arquivos chegaram") + " em " +
            where + ". Entre eles há " + std::to_string(games.size()) + (games.size() == 1 ? " jogo." : " jogos."),
        {"Deixar no cartão", "Instalar os jogos agora"}, 1);
    if (choice == 1) installJobs(localJobs(games));
}

static void addFromLink() { addFromPhone(); }

// Download por torrente: link magnet, arquivo .torrent do cartão ou Loja de jogos.
// A sessão inteira (trackers, peers, disco) roda numa thread própria; a tela lê
// uma cópia do andamento e continua respondendo. Qualquer falha volta como texto.
struct TorrentWorker : sfm::net::torrent::Observer {
    sfm::net::torrent::MetaInfo meta, resolved;
    sfm::net::torrent::Options options;
    sfm::net::torrent::Failure failure = sfm::net::torrent::Failure::None;
    std::string error;
    bool ok = false; // ler só depois de done
    std::atomic<bool> done{false}, cancel{false};
    bool update(const sfm::net::torrent::Status& status) override {
        std::lock_guard<std::mutex> guard(lock_);
        status_ = status;
        return !cancel;
    }
    sfm::net::torrent::Status status() {
        std::lock_guard<std::mutex> guard(lock_);
        return status_;
    }
    bool start() {
        options.resolved = &resolved;
        options.failure = &failure;
        running_ = sfm::startWorker(thread_, entry, this);
        return running_;
    }
    ~TorrentWorker() override {
        cancel = true;
        join();
    }
    void join() {
        if (running_) pthread_join(thread_, nullptr);
        running_ = false;
    }

  private:
    static void* entry(void* self) {
        sfm::leaveScreenCore();
        auto& worker = *static_cast<TorrentWorker*>(self);
        worker.ok = sfm::net::torrent::download(worker.meta, worker.options, &worker, worker.error);
        worker.done = true;
        return nullptr;
    }
    std::mutex lock_;
    sfm::net::torrent::Status status_;
    pthread_t thread_{};
    bool running_ = false;
};

static void showTorrentStatus(const sfm::net::torrent::Status& s) {
    using sfm::net::torrent::Phase;
    g_pDone = s.doneBytes;
    if (s.totalBytes) g_pTotal = s.totalBytes;
    g_transfer.peers = int(s.peersConnected);
    g_transfer.seeds = s.seedsTracker >= 0 ? std::max(s.seedsTracker, int(s.seedsConnected)) : int(s.seedsConnected);
    g_transfer.speed = s.phase == Phase::Downloading ? s.speedBps : 0;
    g_transfer.eta = s.phase == Phase::Downloading ? s.etaSeconds : -1;
    const std::string found = std::to_string(s.peersSeen) + (s.peersSeen == 1 ? " computador encontrado" : " computadores encontrados");
    const std::string round = s.round > 1 ? " · tentativa " + std::to_string(s.round) + " de " + std::to_string(s.rounds) : std::string();
    g_transfer.step = TransferStep::Connect;
    switch (s.phase) {
        case Phase::Trackers:
            g_transfer.stage = "Conectando";
            g_transfer.note = "Procurando quem tem este arquivo" + round;
            break;
        case Phase::Connecting:
            g_transfer.stage = "Conectando";
            g_transfer.note = found + round;
            break;
        case Phase::Metadata:
            g_transfer.stage = "Conectando";
            g_transfer.note = "Recebendo a lista de arquivos · " + found;
            break;
        case Phase::Verifying:
            g_transfer.step = TransferStep::Verify;
            g_transfer.stage = "Verificando";
            g_transfer.note = "Conferindo o que já está no cartão";
            break;
        case Phase::Downloading:
            g_transfer.step = TransferStep::Download;
            g_transfer.stage = s.peersConnected ? "Baixando" : "Reconectando";
            g_transfer.note = s.peersConnected ? "Cada parte é conferida ao chegar · " + found : found + round;
            break;
        case Phase::Complete:
            g_transfer.step = TransferStep::Verify;
            g_transfer.stage = "Concluído";
            g_transfer.note = "Fechando os arquivos";
            break;
    }
}

// Apaga o que este download criou e não terminou.
static void discardPartial(const std::string& path) {
    std::string error;
    if (sfm::storage::pathExists(path) && !sfm::storage::removeTree(path, nullptr, error))
        sfm_diag::write("TORRENTE", "etapa=limpeza resultado=erro detalhe=" + error);
}

static std::string fileExtension(const std::string& path) {
    const std::string name = baseName(path);
    const size_t dot = name.rfind('.');
    return dot == std::string::npos ? std::string() : lower(name.substr(dot));
}

#ifdef HOST_TEST
static std::function<void(sfm::net::torrent::Options&)> g_torrentTestHook; // peers e prazos dos testes
#endif

// Fila de downloads da loja (torrentes). Os helpers que gravam/lêem o estado
// (storeLoadDlQueue/storeSaveDlQueue) ficam definidos junto dos demais globals
// da loja, mais abaixo; a fila sobrevive a reiniciar o app.
static sfm::store::DownloadQueue g_storeDl;
namespace {
std::string storeDlQueuePath();
void storeLoadDlQueue();
bool storeSaveDlQueue();
} // namespace

// Espaço livre → download em segundo plano → instalação. automatic: jogos vão
// direto para o microSD; na loja a pessoa escolhe o destino.
// source: magnet ou caminho do .torrent (identifica o item na fila);
// queueId: item existente a retomar (vazio = cria um novo na fila).
static bool downloadTorrentMeta(const sfm::net::torrent::MetaInfo& meta,
                                const std::string& suggestedName, bool automatic = false,
                                const std::string& source = std::string(),
                                const std::string& queueId = std::string()) {
    using sfm::net::torrent::Failure;
    std::string name = safeName(suggestedName.empty()
        ? (meta.name.empty() ? std::string("torrent") : meta.name) : suggestedName);
    if (name.empty() || !validName(name)) name = "torrent";
    const std::string dest = receiveFolder();
    // Retomar mantém o mesmo caminho: o parcial que já está no cartão é
    // reaproveitado (o motor confere por hash e continua daí).
    const sfm::store::DlItem* reuse = queueId.empty() ? nullptr : g_storeDl.find(queueId);
    std::string outPath = reuse ? reuse->destination : uniqueName(join(dest, name));
    if (!reuse && sfm::storage::pathExists(outPath)) {
        message("Downloads", "Não há um nome disponível nesta pasta.");
        return false;
    }
    // Entrada na fila de downloads da loja: estado + progresso são gravados em
    // disco, então pausar e retomar sobrevivem a reiniciar o app.
    std::string queueItem = queueId;
    if (!reuse) {
        queueItem = g_storeDl.add(name, source.empty() ? std::string("torrente:") + name : source, outPath);
        if (!queueItem.empty()) {
            sfm_diag::write("TORRENTE", "etapa=fila resultado=adicionado id=" + queueItem + " nome=" + name);
            storeSaveDlQueue();
        }
    } else {
        sfm_diag::write("TORRENTE", "etapa=fila resultado=reaproveitado id=" + queueItem);
    }
    refreshSpace();
    if (g_total > 0 && meta.totalSize > g_free) {
        resultScreen(StateKind::Error, "Espaço insuficiente",
                "O torrente tem " + fmtSize(meta.totalSize) + " e há " + fmtSize(g_free) + " livres no microSD.");
        return false;
    }
    sfm::net::torrent::MetaInfo resolved;
    for (bool finished = false; !finished;) {
        if (!queueItem.empty()) g_storeDl.markRunning(queueItem);
        TorrentWorker worker;
        worker.meta = meta;
        // Single-file: outPath é o arquivo completo; multi-file: pasta base
        // (o motor cria os subdiretórios a partir dos filePaths do torrent).
        worker.options.destination = outPath;
        worker.options.httpsFetch = [&worker](const std::string& url, std::string& body, std::string& error) {
            sfm::store::FetchHooks hooks;
            hooks.progress = [&worker](uint64_t, uint64_t) { return !worker.cancel; };
            return sfm::store::httpFetch(url, body, error, worker.options.trackerTimeoutMs, hooks);
        };
#ifdef HOST_TEST
        if (g_torrentTestHook) g_torrentTestHook(worker.options);
#endif
        {
            WakeLock wake("torrente");
            OperationScope operation;
            TransferScope screen(Icon::Torrent);
            g_transfer.smooth = true;
            g_pTitle = "Torrente";
            g_pName = name;
            g_pTotal = meta.totalSize;
            g_pDone = 0;
            g_pCountFiles = false;
            g_progressVisible = true;
            g_pStartMs = progressNowMs();
            g_transferContext = "Origem: torrente P2P (trackers + peers)";
            g_transferContextTitle = g_pTitle;
            g_cancel = false;
            showTorrentStatus({});
            if (!worker.start()) {
                worker.failure = Failure::Memory;
                worker.error = "Não há memória livre para iniciar o download. Feche outros aplicativos e tente de novo.";
                worker.done = true;
                sfm_diag::write("TORRENTE", std::string("etapa=erro codigo=") +
                    sfm::net::torrent::failureCode(Failure::Memory) + " detalhe=thread");
            }
            bool pausedByUser = false;
            g_torrentActive = true;
            g_torrentPauseRequested = false;
            while (!worker.done) {
                if (!appletMainLoop()) g_quit = true;
                if (g_cancel || g_quit) worker.cancel = true;
                showTorrentStatus(worker.status());
                if (!queueItem.empty())
                    g_storeDl.setProgress(queueItem, worker.status().doneBytes,
                                          worker.status().totalBytes ? worker.status().totalBytes : meta.totalSize);
                if (worker.cancel) {
                    g_transfer.stage = "Encerrando";
                    g_transfer.note = "Fechando as conexões";
                }
                tickProgress();
                // Pausar: X guarda o que já foi baixado; retomar continua daí.
                if (g_torrentPauseRequested && !pausedByUser) {
                    pausedByUser = true;
                    worker.cancel = true;
                    sfm_diag::write("TORRENTE", "etapa=fila resultado=pausando id=" + queueItem);
                }
                svcSleepThread(8000000ULL);
            }
            g_torrentActive = false;
            worker.join();
            g_progressVisible = false;
            if (pausedByUser && !g_cancel && !g_quit) {
                // Pausa preserva o arquivo parcial: retomar continua daí (o motor
                // confere por hash e reaproveita o que já está no cartão).
                if (!queueItem.empty()) {
                    g_storeDl.pause(queueItem);
                    storeSaveDlQueue();
                    sfm_diag::write("TORRENTE", "etapa=fila resultado=pausado id=" + queueItem +
                                                " bytes=" + std::to_string(worker.status().doneBytes));
                }
                message("Downloads", name + " " +
                        sfm::i18n::tr("está pausado. Retome em Loja › Downloads › Fila de downloads."));
                return false;
            }
        }
        refreshSpace();
        if (worker.ok) {
            resolved = worker.resolved;
            if (!queueItem.empty()) {
                g_storeDl.markDone(queueItem, worker.status().doneBytes, worker.status().totalBytes);
                storeSaveDlQueue();
                sfm_diag::write("TORRENTE", "etapa=fila resultado=concluido id=" + queueItem);
            }
            break;
        }
        const u64 kept = worker.status().doneBytes;
        if (g_cancel || g_quit || worker.failure == Failure::Cancelled) {
            discardPartial(outPath);
            if (!queueItem.empty()) {
                g_storeDl.markFailed(queueItem, 0, meta.totalSize, "cancelado");
                storeSaveDlQueue();
            }
            reloadBoth();
            return false;
        }
        // O motivo aparece na tela e a pessoa decide; o app continua aberto.
        const int choice = resultScreen(StateKind::Error, "O download não terminou",
            worker.error + (kept ? "\nJá baixado: " + fmtSize(kept) + ". Tentar de novo continua daí; voltar apaga essa parte." : ""),
            {{"A", "Tentar de novo"}, {"B", "Voltar"}},
            std::string("Código ") + sfm::net::torrent::failureCode(worker.failure));
        if (choice != 0 || g_quit) {
            discardPartial(outPath);
            if (!queueItem.empty()) {
                g_storeDl.markFailed(queueItem, kept, meta.totalSize,
                                     sfm::net::torrent::failureCode(worker.failure));
                storeSaveDlQueue();
            }
            reloadBoth();
            return false;
        }
    }
    // Arquivo único salvo com o título da loja: recupera o nome real, com a extensão.
    if (!resolved.multiFile && !resolved.name.empty() && fileExtension(outPath) != fileExtension(resolved.name)) {
        const std::string real = safeName(resolved.name);
        const std::string target = validName(real) ? uniqueName(join(dest, real)) : std::string();
        if (!target.empty() && !sfm::storage::pathExists(target) && rename(outPath.c_str(), target.c_str()) == 0)
            outPath = target;
        else sfm_diag::write("TORRENTE", "etapa=nome resultado=erro codigo=" + std::to_string(errno));
    }
    reloadBoth();
    std::vector<std::string> packages;
    if (resolved.multiFile) {
        for (const auto& relative : resolved.filePaths)
            if (sfm::games::isInstallable(relative)) packages.push_back(join(outPath, relative));
    } else if (sfm::games::isInstallable(outPath)) packages.push_back(outPath);
    if (!packages.empty()) {
        if (automatic) { installJobs(localJobs(packages), true); return true; }
        // Downloads iniciados na loja mantêm a escolha de destino.
        const int choice = resultScreen(StateKind::Done, "Download concluído",
            "\"" + name + "\"\nSalvo em: " + friendlyFolder(dest),
            {{"A", "Instalar agora"}, {"B", "Deixar no cartão"}});
        if (choice == 0 && !g_quit) installJobs(localJobs(packages));
        return true;
    }
    if (g_phoneItem < g_phoneTotal) return true;
    resultScreen(StateKind::Done, "Download concluído", "Salvo em: " + friendlyFolder(dest));
    return true;
}

static void addLinkUrl(const std::string& link, const std::string& dest) {
    if (lower(link.substr(0, 8)) == "magnet:?") {
        sfm::net::torrent::MetaInfo meta;
        std::string error;
        if (!sfm::net::torrent::parseMagnet(link, meta, error)) { message("Downloads", error); return; }
        downloadTorrentMeta(meta, meta.name.empty() ? meta.infoHashHex : meta.name, true, link);
        return;
    }
    const auto url = sfm::games::normalizeLink(link);
    if (url.empty()) { message("Downloads", "Confira o link no celular e tente novamente."); return; }
    if (sfm::games::isInstallable(sfm::games::httpSource(url).name)) {
        InstallJob job;
        job.kind = InstallJob::Kind::Link;
        job.path = url;
        job.name = sfm::games::httpSource(url).name;
        installJobs({job}, true);
    } else downloadLinkToCard(url, dest);
}

static void openTorrentFile(const std::string& path) {
    std::ifstream f(path, std::ios::binary | std::ios::ate);
    const auto size = f.tellg();
    if (size <= 0 || size > (32 << 20)) {
        message("Downloads", "Escolha um arquivo .torrent válido de até 32 MB.");
        return;
    }
    std::string bytes(static_cast<size_t>(size), ' '), error;
    sfm::net::torrent::MetaInfo meta;
    f.seekg(0);
    if (!f.read(bytes.data(), size) || !sfm::net::torrent::parseTorrentBytes(bytes, meta, error)) {
        message("Downloads", error.empty() ? "Falha ao ler o arquivo." : wrapText(error, 52));
        return;
    }
    downloadTorrentMeta(meta, meta.name, true, path);
}

static void addFromTorrent() {
    const auto folder = receiveFolder();
    std::vector<std::string> names{"Ligar servidor para o celular"};
    if (DIR* dir = opendir(folder.c_str())) {
        while (auto entry = readdir(dir)) {
            std::string name = entry->d_name;
            if (name.size() > 8 && lower(name.substr(name.size()-8)) == ".torrent") names.push_back(name);
        }
        closedir(dir);
    }
    std::sort(names.begin()+1, names.end());
    const int choice = modal("Downloads", "Envie um magnet pelo celular ou escolha um .torrent em " +
                             friendlyFolder(folder) + ". Jogos serão instalados no microSD.", names, 0);
    if (choice == 0) addFromPhone();
    else if (choice > 0) openTorrentFile(join(folder, names[choice]));
}

static bool addFilesWizard() {
    static int selected = 0;
    for (;;) {
        const std::vector<Tile> tiles = {
            {Icon::Phone, "Do celular", "Fotos, vídeos, jogos ou links, pelo navegador do celular."},
            {Icon::Drive, "Do meu Google Drive", "Escolha no celular quais arquivos do Drive vão aparecer aqui."},
            {Icon::Link, "Por link da internet", "Envie pelo celular. Jogos vão para o microSD."},
            {Icon::Torrent, "Por torrente", "Magnet ou .torrent: baixa P2P direto no cartão."},
            {Icon::Wifi, "Pelo computador (FTP)", "Use um programa de FTP no computador, na mesma rede Wi-Fi."},
            {Icon::DriveRemove, "Tirar arquivos do Drive daqui", "Tira só deste app; continua no seu Google Drive."},
            {Icon::Clean, "Apagar do cartão", "Marque com Y e escolha X › Excluir."}};
        // 7 cartões em 2 colunas: 4 linhas de 118 px com gap 14 (cabe acima do rodapé).
        const int choice = tileScreen("Adicionar arquivos", "Os arquivos vão para: " + friendlyFolder(receiveFolder()),
                                      tiles, 2, 60, 124, 570, 118, 14, selected,
                                      {{"A", "Escolher"}, {"B", "Voltar"}}, false);
        if (choice < 0 || g_quit || g_session.menuPending) return false;
        if (choice == 0) addFromPhone();
        else if (choice == 1) {
            if (!awaitDrivePreparation()) continue;
            if (!gd::isLoggedIn() && !ensureDriveLoginSimple()) continue;
            if (addPickedFiles()) {
                // Mostrar o resultado: usa o painel do Drive que já existe ou abre um.
                if (!g_singlePane && !panes[active].drive && panes[1 - active].drive) active = 1 - active;
                if (panes[active].drive) { g_cancel = false; panes[active].reload(); }
                else openFreshDrivePanel();
                if (panes[active].drive) g_hint = "Arquivos liberados: estão neste painel do Google Drive.";
                return true;
            }
        } else if (choice == 2) addFromLink();
        else if (choice == 3) addFromTorrent();
        else if (choice == 4) wifiMenu();
        else if (choice == 5) {
            if (!awaitDrivePreparation()) continue;
            if (!gd::isLoggedIn()) message("Tirar arquivos do Drive daqui", "Conecte o Google Drive primeiro: ainda não há arquivos dele aqui.");
            else removePickedFlow();
        } else if (choice == 6) {
            message("Apagar do cartão", "Em Meus arquivos, aperte Y em cada item para marcar. Depois aperte X e escolha "
                    "Excluir. O aplicativo pergunta antes de apagar qualquer coisa.");
        }
    }
}


// Escolha de tema com prévia ao vivo: o app inteiro muda de cor enquanto
// você passa pelos temas. Só um fica marcado (o que está na tela); A salva e
// confirma com uma mensagem, B volta sem mudar.
static void themeSaved(size_t index) {
    sfm::ui::applyTheme(index);
    const bool stored = saveLines("tema.txt", {sfm::ui::kThemes[index].name});
    const std::string name = sfm::ui::kThemes[index].name;
    g_hint = sfm::i18n::literal(sfm::i18n::trExact("Tema aplicado") + ": " + sfm::i18n::trExact(name));
    if (stored)
        message("Tema aplicado", "Tema: " + name + "\nFica salvo para as próximas vezes.");
    else
        message("Tema aplicado", "Tema: " + name + "\nVale agora, mas não ficou salvo no cartão: a preparação "
                "dos dados ainda não terminou (veja + Menu › Configurações › Sistema).");
}
static void themePicker() {
    const auto saved = loadLines("tema.txt");
    const size_t original = sfm::ui::themeIndex(saved.empty() ? "" : saved.front());
    int sel = int(original);
    DirectionRepeat repeat;
    std::string last;
    const int cx = 36, cy = 60, cw = 440, rowH = 44;
    const int ch = 96 + int(sfm::ui::kThemeCount) * rowH + 64;
    const int hintY = cy + ch - 50, saveX = cx + 28, backX = cx + 220;
    for (;;) {
        if (g_quit) break;
        if (!appletMainLoop()) { g_quit = true; break; }
        padUpdate(&pad);
        updateTouch();
        pump();
        const u64 d = padGetButtonsDown(&pad);
        if (d & (HidNpadButton_Minus | HidNpadButton_Plus)) {
            sfm::ui::applyTheme(original);
            if (d & HidNpadButton_Plus) g_session.menu(); else if (!operationActiveNow()) g_session.home();
            return;
        }
        const auto dir = readDirection(repeat);
        if (dir.y) sel = (sel + dir.y + int(sfm::ui::kThemeCount)) % int(sfm::ui::kThemeCount);
        bool save = (d & HidNpadButton_A) != 0, back = (d & HidNpadButton_B) != 0;
        if (tp.released && !tp.moved) {
            if (inRect(tp.x, tp.y, saveX - 6, hintY - 6, keyHintWidth("A", "Salvar") + 12, 46)) save = true;
            else if (inRect(tp.x, tp.y, backX - 6, hintY - 6, keyHintWidth("B", "Voltar sem mudar") + 12, 46)) back = true;
            else
                for (size_t i = 0; i < sfm::ui::kThemeCount; ++i)
                    if (inRect(tp.x, tp.y, cx + 16, cy + 96 + int(i) * rowH, cw - 32, rowH - 4)) {
                        if (int(i) == sel) save = true; // segundo toque no mesmo tema salva
                        sel = int(i);
                    }
        }
        if (back) { sfm::ui::applyTheme(original); return; }
        if (save) { themeSaved(size_t(sel)); return; }
        sfm::ui::applyTheme(size_t(sel));
        const std::string sig = std::to_string(sel);
        if (sig == last) { svcSleepThread(10000000ULL); continue; }
        last = sig;
        drawMain();
        drawShadow(cx, cy, cw, ch, 24, 14);
        fillRound(cx, cy, cw, ch, 24, C_PANEL);
        drawText(fL, "Tema", cx + 28, cy + 22, C_TXT);
        drawText(fXS, "As cores mudam na hora, antes de salvar.", cx + 28, cy + 62, C_READ, cw - 56);
        for (size_t i = 0; i < sfm::ui::kThemeCount; ++i) {
            const int ry = cy + 96 + int(i) * rowH, mid = ry + (rowH - 4) / 2;
            const auto& p = sfm::ui::kThemes[i].p;
            const bool chosen = int(i) == sel;
            fillRound(cx + 16, ry, cw - 32, rowH - 4, 12, chosen ? C_ACCD : C_PAN2);
            // Bolinha de escolha única: só a do tema escolhido fica marcada.
            fillCircle(cx + 40, mid, 10, chosen ? C_TXT : C_DIM);
            fillCircle(cx + 40, mid, 8, chosen ? C_ACCD : C_PAN2);
            if (chosen) fillCircle(cx + 40, mid, 5, C_TXT);
            // Amostra das cores do tema: fundo, painel e destaque.
            // Amostra das cores do tema numa faixa só (fundo, painel, destaque),
            // para não parecer mais bolinhas marcadas ao lado da escolha.
            fillRound(cx + 62, mid - 9, 54, 18, 9, p.bg);
            fillRect(cx + 80, mid - 9, 18, 18, p.panel);
            fillRound(cx + 98, mid - 9, 18, 18, 9, p.acc);
            fillRect(cx + 98, mid - 9, 9, 18, p.acc);
            drawText(fS, sfm::ui::kThemes[i].name, cx + 128, ry + 9, C_TXT, cw - 220);
            if (int(i) == int(original)) drawText(fXS, "em uso", cx + cw - 32, ry + 13, C_DIM, 0, 1);
        }
        drawKeyHint("A", "Salvar", saveX, hintY, C_TXT);
        drawKeyHint("B", "Voltar sem mudar", backX, hintY, C_TXT);
        present();
    }
}

// Idioma: Automático segue o idioma do console; a escolha fica em idioma.txt.
static void languagePicker() {
    const std::vector<sfm::i18n::Lang> langs = {sfm::i18n::Lang::Auto, sfm::i18n::Lang::Pt, sfm::i18n::Lang::En,
                                                sfm::i18n::Lang::Es};
    std::vector<std::string> names;
    int current = 0;
    for (size_t i = 0; i < langs.size(); ++i) {
        names.push_back(sfm::i18n::languageName(langs[i]));
        if (langs[i] == sfm::i18n::current()) current = int(i);
    }
    const int pick = modal("Idioma", "Escolha o idioma do aplicativo.", names, current);
    if (pick < 0) return;
    sfm::i18n::set(langs[size_t(pick)]);
    saveLines("idioma.txt", {sfm::i18n::languageCode(langs[size_t(pick)])});
}

static void loadLanguage() {
#ifndef HOST_TEST
    if (R_SUCCEEDED(setInitialize())) {
        u64 code = 0;
        SetLanguage language = SetLanguage_ENUS;
        if (R_SUCCEEDED(setGetSystemLanguage(&code)) && R_SUCCEEDED(setMakeLanguage(code, &language))) {
            if (language == SetLanguage_PTBR || language == SetLanguage_PT) sfm::i18n::setSystem(sfm::i18n::Lang::Pt);
            else if (language == SetLanguage_ES || language == SetLanguage_ES419) sfm::i18n::setSystem(sfm::i18n::Lang::Es);
            else sfm::i18n::setSystem(sfm::i18n::Lang::En);
        }
        setExit();
    }
#endif
    const auto lines = loadLines("idioma.txt");
    // Sem escolha salva: português (a tradução ainda é parcial; Automático
    // fica disponível em Configurações › Idioma).
    sfm::i18n::set(lines.empty() ? sfm::i18n::Lang::Pt : sfm::i18n::fromCode(lines.front()));
}

// Luz do botão HOME: ligada, pulsa em toda tela de espera; desligada (padrão),
// só ao sair pelo botão Sair do Início. Durante a saída o gancho não mexe nela.
static bool g_homeLight = false;
static void loadHomeLight() {
    const auto lines = loadLines("luz-home.txt");
    g_homeLight = !lines.empty() && lines.front() == "sim";
    presentHook = [](bool waiting) {
        if (!g_homeLight || g_quit) return;
        if (waiting) home_led::pulse(); else home_led::off();
    };
}

static bool startOnHome() {
    const auto lines = loadLines("abrir-no-inicio.txt");
    return lines.empty() || lines.front() != "nao";
}


// Tour de boas-vindas: quatro cartões na primeira abertura (A avança, B pula).
static void welcomeTour() {
    struct Page { Icon icon; const char* title; const char* text; };
    static const Page pages[] = {
        {Icon::Folder, "Bem-vindo ao Switch File Manager",
         "Tudo para cuidar dos arquivos e dos jogos do seu Switch, sem precisar de computador."},
        {Icon::Home, "Tudo começa na tela Início",
         "Aperte − a qualquer momento para voltar a ela. Lá ficam Meus arquivos, Adicionar arquivos, Instalar jogos e o Google Drive."},
        {Icon::Add, "Trazer arquivos ficou fácil",
         "Em Adicionar arquivos, aponte a câmera do celular para o código da tela e mande fotos, vídeos ou jogos. Também dá para usar o Google Drive ou um link."},
        {Icon::Folder, "Meus arquivos",
         "Uma pasta por vez, como no celular. Y marca, X abre as ações. Para copiar: X › Copiar, abra o destino e X › Colar aqui. Duas listas lado a lado ficam em Configurações."}};
    const int count = int(sizeof(pages) / sizeof(pages[0]));
    int page = 0;
    std::string last;
    DirectionRepeat repeat;
    while (!g_quit) {
        if (!appletMainLoop()) { g_quit = true; break; }
        padUpdate(&pad);
        updateTouch();
        pump();
        const u64 d = padGetButtonsDown(&pad);
        const auto dir = readDirection(repeat);
        const int cx = 190, cy = 90, cw = 900, ch = 520;
        const bool tapNext = tp.released && !tp.moved && inRect(tp.x, tp.y, cx + cw - 260, cy + ch - 80, 230, 52);
        const bool tapSkip = tp.released && !tp.moved && inRect(tp.x, tp.y, cx + 30, cy + ch - 80, 180, 52);
        if ((d & (HidNpadButton_B | HidNpadButton_Minus | HidNpadButton_Plus)) || tapSkip) break; // − e + também pulam o tour
        if ((d & HidNpadButton_A) || tapNext) {
            if (page + 1 >= count) break;
            ++page;
        } else if (dir.x > 0 && page + 1 < count) {
            ++page; // seta não fecha o tour no último cartão
        }
        if (dir.x < 0 && page > 0) --page;
        const std::string sig = std::to_string(page);
        if (sig == last) { svcSleepThread(10000000ULL); continue; }
        last = sig;
        fillGradientV(0, 0, W, H, C_BG, mix(C_BG, Col{0, 0, 0, 255}, 70));
        drawShadow(cx, cy, cw, ch, 30, 16);
        fillRound(cx, cy, cw, ch, 30, C_PANEL);
        if (page == 0) { // boas-vindas com o logotipo oficial
            drawLogo(cx + cw / 2 - 74, cy + 46, 148);
        } else {
            fillCircle(cx + cw / 2, cy + 120, 74, mix(C_PANEL, iconColor(pages[page].icon), 70));
            drawIcon(pages[page].icon, cx + cw / 2 - 48, cy + 72, 96);
        }
        drawText(fL, pages[page].title, cx + cw / 2, cy + 222, C_TXT, cw - 80, 2);
        drawWrapped(fM, pages[page].text, cx + 70, cy + 282, cw - 140, 36, C_READ, 2);
        for (int i = 0; i < count; ++i)
            fillRound(cx + cw / 2 - count * 14 + i * 28, cy + ch - 118, i == page ? 22 : 12, 12, 6, i == page ? C_ACC : C_PAN2);
        fillRound(cx + 30, cy + ch - 80, 180, 52, 18, C_PAN2);
        drawText(fM, "Pular", cx + 120, cy + ch - 70, C_TXT, 0, 2);
        fillRound(cx + cw - 260, cy + ch - 80, 230, 52, 18, C_ACCD);
        drawText(fM, page + 1 >= count ? "Começar" : "Próximo", cx + cw - 145, cy + ch - 70, C_TXT, 0, 2);
        present();
    }
    saveLines("tour-visto.txt", {"visto"});
}

static void settingsMenu() {
    nav::MenuScope level(g_menuStack, "Configurações");
    while (!g_quit && !g_session.menuPending) {
        const auto themeLines = loadLines("tema.txt");
        const size_t theme = sfm::ui::themeIndex(themeLines.empty() ? "" : themeLines.front());
        const bool home = startOnHome();
        const int choice = modal("Configurações", "",
                                 {std::string("Tema: ") + sfm::ui::kThemes[theme].name,
                                  std::string("Idioma: ") + sfm::i18n::languageName(sfm::i18n::current()),
                                  std::string("Começar pela tela Início: ") + (home ? "sim" : "não"),
                                  std::string("Meus arquivos: ") + (g_singlePane ? "uma tela" : "duas listas lado a lado"),
                                  std::string("Luz do botão Home nas telas de espera: ") + (g_homeLight ? "sim" : "não"),
                                  "Ver de novo o tour de boas-vindas", "Sistema, atualizações e diagnósticos"},
                                 level.selection());
        if (choice < 0) return;
        level.selection(choice);
        if (choice == 0) themePicker();
        else if (choice == 1) languagePicker();
        else if (choice == 2) saveLines("abrir-no-inicio.txt", {home ? "nao" : "sim"});
        else if (choice == 3) {
            g_singlePane = !g_singlePane;
            g_clip = Clipboard();
            panes[0].marks.clear(); panes[1].marks.clear();
            if (!g_singlePane) {
                Pane& other = panes[1 - active];
                other = Pane();
                other.path = !panes[active].drive ? panes[active].path
                             : (panes[active].sdView.visited ? panes[active].sdView.path : std::string("sdmc:/"));
                other.reload();
            }
            const bool stored = saveLines("meus-arquivos.txt", {g_singlePane ? "uma" : "duas"});
            g_hint = g_singlePane ? "Meus arquivos em uma tela: copie e cole pelo menu X."
                                  : "Meus arquivos com duas listas: L e R trocam de lado.";
            if (!stored) g_hint += " (vale até fechar o app)";
        }
        else if (choice == 4) {
            g_homeLight = !g_homeLight;
            const bool stored = saveLines("luz-home.txt", {g_homeLight ? "sim" : "nao"});
            sfm_diag::write("LED", std::string("opcao=") + (g_homeLight ? "sim" : "nao") + " gravada=" + (stored ? "1" : "0"));
            // Confere na hora se há luz, com um pulso; o próximo quadro apaga.
            if (g_homeLight && !home_led::pulse())
                message("Luz do botão Home nas telas de espera", "Este aparelho ou controle não oferece a luz do botão Home.");
        }
        else if (choice == 5) welcomeTour();
        else if (choice == 6) systemMenu();
    }
}

// ============================ Loja de jogos ============================
// Ecossistema de conteúdo: catálogo de jogos (schema i3sey/catalog-data, as
// mesmas fontes do TorrentShopNX) + download por torrente + instalação.
// UI: seletor de categoria (Todos/Jogos/Mods/Ports/Homebrew) → grade de capas
// 3×3 (capas sob demanda, cache permanente por topic_id), índice leve em
// cache no SD (lista/filtro/ordenação não reparseiam o catálogo de 22 MB),
// busca por nome via swkbd, filtros refinados e detalhe com capa grande e
// screenshots. Favoritos/registro persistem em cache/store/.
namespace {

sfm::store::LibraryLoader g_library;           // abre e atualiza a biblioteca fora da tela
std::vector<sfm::store::Favorite> g_storeFavs;
sfm::store::InstalledRegistry g_storeRegistry;
sfm::store::StoreIndex g_storeIndex;            // índice leve (listagem)
std::vector<sfm::store::StoreGame> g_storeListGames;               // fonte da lista
std::vector<const sfm::store::StoreIndexEntry*> g_storeListEntries; // paralelo do índice
bool g_storeLoaded = false;
unsigned g_storeGeneration = 0;                // muda quando a lista é trocada
std::string g_storeError;                      // motivo de não haver biblioteca
std::string g_storeNews;                       // resultado da última atualização
std::string g_storeSearch, g_storeGenre, g_storeFormat, g_storeLanguage;
int g_storeYearMin = 0;
uint64_t g_storeSizeMax = 0;
int g_storeSortIdx = 0;
sfm::store::StoreCategory g_storeCategory = sfm::store::StoreCategory::All;
int g_storeCatCounts[5] = {0, 0, 0, 0, 0}; // contagem por categoria (índice do enum)

// Capas já decodificadas (FIFO). Só a thread da UI usa; quem lê o disco e a
// rede é StoreArtwork.
std::vector<CoverCell> g_storeCovers;
constexpr size_t kStoreCoverCells = 60; // seis páginas, ~5 MB

using Shelf = sfm::store::images::Shelf;
constexpr int kGridCols = Shelf::columns, kGridGap = Shelf::gap;
constexpr int kGridX0 = Shelf::left, kGridY0 = Shelf::top;
constexpr int kCellW = Shelf::width, kCellH = Shelf::height, kPerPage = Shelf::columns * Shelf::rows;

struct StoreTimer {
    const char* stage;
    u64 start = progressNowMs();
    ~StoreTimer() {
        sfm_diag::write("LOJA", std::string("etapa=") + stage + " ms=" +
                        std::to_string(progressNowMs() - start));
    }
};

const std::string& storeDir() {
    static const std::string dir = std::string(sfm::paths::kCacheDir) + "/store";
    return dir;
}

// Idioma do SFM (pt/en/es) → arquivo do catálogo (PT_BR/EN/ES_catalog.json).
std::string storeLang() {
    using L = sfm::i18n::Lang;
    switch (sfm::i18n::effective()) {
        case L::Es: return "es";
        case L::En: return "en";
        default: return "pt";
    }
}

// Chave de cache da capa = topic_id do jogo (capa única por jogo no catálogo:
// covers/switch/<topic_id>.jpg). Sem topic_id, cai no basename da URL.
std::string storeCoverKey(const sfm::store::StoreGame& g) {
    return sfm::store::coverCacheKey(g.topicId, g.cover);
}

// Caminho da capa em cache permanente: cache/store/covers/<topic_id>.jpg.
std::string storeCoverPath(const std::string& key) {
    return storeDir() + "/covers/" + key + ".jpg";
}

// Caminho em cache para imagem remota avulsa (screenshots): <dir>/<basename>.
std::string storeCachedImage(const std::string& url, const std::string& fallbackId,
                             const std::string& subdir) {
    std::string name;
    const size_t slash = url.find_last_of('/');
    if (slash != std::string::npos && slash + 1 < url.size()) name = url.substr(slash + 1);
    if (name.empty()) name = fallbackId.empty() ? std::string("image") : fallbackId;
    std::string safe;
    for (char c : name)
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
            c == '.' || c == '_' || c == '-')
            safe += c;
    if (safe.empty()) safe = "image";
    return storeDir() + "/" + subdir + "/" + safe;
}

// Fila de downloads da loja (torrentes): pausa, retomada e a fila sobrevivem a
// reiniciar o app — o estado é gravado em cache/store/downloads.txt.
std::string storeDlQueuePath() { return storeDir() + "/downloads.txt"; }

void storeLoadDlQueue() {
    std::string err;
    if (!g_storeDl.load(storeDlQueuePath(), err))
        sfm_diag::write("TORRENTE", "etapa=fila resultado=aviso detalhe=" + err);
    else
        sfm_diag::write("TORRENTE", "etapa=fila resultado=carregado itens=" + std::to_string(g_storeDl.size()));
}

bool storeSaveDlQueue() {
    std::string err;
    if (!g_storeDl.save(storeDlQueuePath(), err)) {
        sfm_diag::write("TORRENTE", "etapa=fila resultado=erro detalhe=" + err);
        return false;
    }
    return true;
}

void storeEnsureLoaded() {
    if (g_storeLoaded) return;
    g_storeLoaded = true;
    // Cada prefixo da pasta da loja: no cartão o cache ainda pode não existir,
    // e a fila de downloads (downloads.txt) precisa de um lugar pra ficar.
    for (size_t pos = 0; pos < storeDir().size();) {
        const size_t slash = storeDir().find('/', pos);
        const std::string level = storeDir().substr(0, slash);
        if (!level.empty()) ::mkdir(level.c_str(), 0777);
        pos = slash == std::string::npos ? storeDir().size() : slash + 1;
    }
    ::mkdir((storeDir() + "/covers").c_str(), 0777);
    ::mkdir((storeDir() + "/screenshots").c_str(), 0777);
    std::string err;
    sfm::store::favoritesLoad(storeDir() + "/favorites.json", g_storeFavs, err);
    sfm::store::registryLoad(storeDir() + "/installed.json", g_storeRegistry, err);
    storeLoadDlQueue();
}

bool storeIsFav(const std::string& id) {
    for (const auto& f : g_storeFavs)
        if (f.id == id) return true;
    return false;
}

bool storeToggleFav(const std::string& id, const std::string& title) {
    sfm::store::favoriteToggle(g_storeFavs, id, title);
    std::string err;
    return sfm::store::favoritesSave(storeDir() + "/favorites.json", g_storeFavs, err);
}

// Contagem por categoria (para o seletor, o subtítulo e o sfm_diag).
void storeRecomputeCategoryCounts() {
    for (int& count : g_storeCatCounts) count = 0;
    for (sfm::store::StoreIndexEntry& e : g_storeIndex.entries) {
        int c = e.category;
        if (c < 1 || c > 4) { // índice antigo/sem campo: classifica na hora
            c = int(sfm::store::classifyGame(e.title, e.genre, e.format));
            e.category = c;
        }
        ++g_storeCatCounts[c];
    }
    g_storeCatCounts[0] = int(g_storeIndex.entries.size());
    sfm_diag::write("LOJA", "categorias todos=" + std::to_string(g_storeCatCounts[0]) +
                                " jogos=" + std::to_string(g_storeCatCounts[1]) +
                                " mods=" + std::to_string(g_storeCatCounts[2]) +
                                " ports=" + std::to_string(g_storeCatCounts[3]) +
                                " homebrew=" + std::to_string(g_storeCatCounts[4]));
}

// Fonte da listagem: uma cópia leve de cada registro do índice.
void storeRebuildListSource() {
    g_storeListGames.clear();
    g_storeListEntries.clear();
    g_storeListGames.reserve(g_storeIndex.entries.size());
    g_storeListEntries.reserve(g_storeIndex.entries.size());
    for (const sfm::store::StoreIndexEntry& e : g_storeIndex.entries) {
        sfm::store::StoreGame g;
        g.title = e.title;
        g.genre = e.genre;
        g.year = e.year;
        g.size = e.size;
        g.topicId = e.topicId;
        g.cover = e.cover;
        g.interfaceLang = e.interfaceLang;
        g.imageFormat = e.format;
        g.id = e.id;
        g.sizeBytes = e.sizeBytes;
        g.yearValue = e.yearValue;
        g_storeListGames.push_back(std::move(g));
        g_storeListEntries.push_back(&e);
    }
    ++g_storeGeneration;
    storeRecomputeCategoryCounts();
}

// Registro completo do detalhe: lê só ele no offset (não reparsa o catálogo).
// Sem índice, usa o jogo leve da listagem.
bool storeDetailGame(const sfm::store::StoreIndexEntry* entry,
                     const sfm::store::StoreGame& light, sfm::store::StoreGame& out) {
    std::string err;
    if (entry && entry->offset) {
        const std::string file = sfm::store::catalogFileForLanguage(storeLang());
        if (sfm::store::readGameRecord(storeDir() + "/" + file, entry->offset, out, err) &&
            out.id == light.id && out.topicId == light.topicId)
            return true;
    }
    out = light;
    return !out.title.empty();
}

// Recebe o que o carregador terminou. Chamar só na thread da UI.
void storePoll() {
    using sfm::store::Update;
    sfm::store::LibraryLoader::Event event;
    while (g_library.take(event)) {
        if (event.hasIndex) {
            StoreTimer timer{"lista"};
            g_storeIndex = std::move(event.index);
            storeRebuildListSource();
            g_storeError.clear();
        }
        if (!event.finished || !event.online) continue;
        if (event.update == Update::Changed) g_storeNews = "Catálogo atualizado";
        else if (event.update == Update::Unchanged) g_storeNews = "Nenhuma novidade";
        else if (event.update == Update::Failed) {
            g_storeNews = "Sem resposta da internet";
            g_storeError = event.error;
        }
    }
}

// Garante a biblioteca do idioma atual, sem bloquear. refresh consulta a internet.
void storeStart(bool refresh) {
    storeEnsureLoaded();
    const std::string file = sfm::store::catalogFileForLanguage(storeLang());
    static std::string loading; // arquivo pedido na execução em andamento
    if (g_library.snapshot().running) {
        if (loading == file) return;
        g_library.stop(); // trocou o idioma no meio
    }
    storePoll();
    if (!refresh && g_storeIndex.catalogFile == file && !g_storeListGames.empty()) return;
    if (g_storeIndex.catalogFile != file) {
        g_storeIndex = {};
        storeRebuildListSource();
    }
    loading = file;
    g_storeError.clear();
    g_storeNews.clear();
    sfm::store::LibraryOptions options;
    options.language = storeLang();
    options.cacheDir = storeDir();
    g_library.start(std::move(options), refresh);
}

// Badge do tile da home.
std::string storeBadgeCount() {
    storePoll();
    return g_storeIndex.entries.empty() ? std::string() : std::to_string(g_storeIndex.entries.size());
}

// O que o carregador está fazendo, em palavras.
std::string storeStageText(const sfm::store::LibraryLoader::Snapshot& now) {
    using sfm::store::Stage;
    switch (now.stage) {
        case Stage::Opening: return "Lendo a biblioteca salva no cartão";
        case Stage::Checking: return "Verificando se há novidades";
        case Stage::Downloading: return "Baixando o catálogo de jogos";
        case Stage::Indexing: return "Organizando os títulos";
        case Stage::Saving: return "Salvando no cartão";
    }
    return {};
}

// Busca por nome via swkbd do Switch (entrada vazia é válida: limpa a busca).
bool storeSearchPrompt(const std::string& init, std::string& out) {
    SwkbdConfig k;
    if (R_FAILED(swkbdCreate(&k, 0))) return false;
    swkbdConfigMakePresetDefault(&k);
    swkbdConfigSetGuideText(&k, "Buscar jogo na loja");
    swkbdConfigSetInitialText(&k, init.c_str());
    swkbdConfigSetStringLenMax(&k, 100);
    char buf[128] = {0};
    const Result rc = swkbdShow(&k, buf, sizeof buf);
    swkbdClose(&k);
    if (R_FAILED(rc)) return false;
    out = buf;
    return true;
}

// Opções de ordenação (as 5 pedidas no escopo).
struct StoreSortOpt {
    const char* label;
    sfm::store::SortKey key;
    bool ascending;
};
const StoreSortOpt kStoreSorts[] = {
    {"Nome A-Z", sfm::store::SortKey::Name, true},
    {"Nome Z-A", sfm::store::SortKey::Name, false},
    {"Mais recentes (ano)", sfm::store::SortKey::Year, false},
    {"Menor tamanho", sfm::store::SortKey::Size, true},
    {"Maior tamanho", sfm::store::SortKey::Size, false},
};
constexpr int kStoreSortCount = int(sizeof(kStoreSorts) / sizeof(kStoreSorts[0]));


const CoverCell* storeCell(const std::string& key, int w, int h) {
    for (const CoverCell& c : g_storeCovers)
        if (c.key == key && c.w == w && c.h == h) return &c;
    return nullptr;
}

} // namespace

// Download do detalhe do catálogo: magnet → motor torrente → registro de
// instalado (estado de atualização) — fluxo de download/intalação intacto.
static void storeDownload(const sfm::store::StoreGame& game) {
    sfm::net::torrent::MetaInfo meta;
    std::string err;
    if (!sfm::net::torrent::parseMagnet(game.magnet, meta, err)) {
        sfm_diag::write("TORRENTE", "etapa=erro origem=loja topic_id=" + game.topicId + " detalhe=" + err);
        resultScreen(StateKind::Error, "Este jogo não pode ser baixado", err, {{"B", "Voltar"}});
        return;
    }
    sfm_diag::write("TORRENTE", "etapa=pedido origem=loja topic_id=" + game.topicId);
    const auto* art = storeCell(storeCoverKey(game), Shelf::detailWidth, Shelf::detailHeight);
    if (art) g_transferArt = *art;
    const bool downloaded = downloadTorrentMeta(meta, game.title, false, game.magnet);
    g_transferArt = {};
    g_cancel = false; // cancelar um jogo não cancela a próxima operação
    if (downloaded) {
        std::string serr;
        sfm::store::InstalledGame inst;
        inst.id = game.id;
        inst.title = game.title;
        inst.updateVersion = sfm::store::bestUpdateVersion(game);
        inst.version = sfm::store::latestVersion(game);
        if (sfm::store::registryRecord(g_storeRegistry, inst))
            sfm::store::registrySave(storeDir() + "/installed.json", g_storeRegistry, serr);
    }
}

// Ritmo dos pedidos por espelho. Vale enquanto o app estiver aberto: sair e
// voltar à loja não zera a espera pedida por um espelho.
static sfm::store::CoverQueue g_coverQueue;

// Imagens da loja fora da tela. Uma thread lê e decodifica o que já está no
// cartão; duas fazem a rede, no ritmo do CoverQueue. Página já vista nunca
// espera a internet, e a tela nunca espera nenhuma das duas.
class StoreArtwork {
  public:
    struct Want {
        std::string key, url, path, topic; // topic vazio = captura de tela (sem log CAPA)
        int w = 0, h = 0;
    };
    StoreArtwork() {
        for (pthread_t& thread : threads_) {
            if (!sfm::startWorker(thread, count_ == 0 ? disk : network, this)) break;
            ++count_;
        }
    }
    ~StoreArtwork() {
        stop_ = true;
        for (int i = 0; i < count_; ++i) pthread_join(threads_[i], nullptr);
    }
    // O que está na tela e ainda não tem célula, em ordem.
    void want(std::vector<Want> images) {
        std::lock_guard<std::mutex> guard(lock_);
        wants_ = std::move(images);
        refreshQueue();
    }
    // Passa as imagens prontas para g_storeCovers; true = redesenhar.
    bool collect() {
        std::lock_guard<std::mutex> guard(lock_);
        const bool changed = changed_;
        changed_ = false;
        for (CoverCell& cell : ready_) {
            if (g_storeCovers.size() >= kStoreCoverCells) g_storeCovers.erase(g_storeCovers.begin());
            g_storeCovers.push_back(std::move(cell));
        }
        ready_.clear();
        return changed;
    }
    bool missing(const std::string& key) {
        std::lock_guard<std::mutex> guard(lock_);
        return g_coverQueue.unavailable(key);
    }

  private:
    static constexpr int kThreads = 3;
    void refreshQueue() { // com lock_: só o que não está no cartão vai para a rede
        std::vector<sfm::store::ImageWant> remote;
        for (const Want& want : wants_)
            if (absent_.count(want.path)) remote.push_back({want.key, want.url});
        g_coverQueue.want(std::move(remote));
    }
    void decodeNext() {
        Want job;
        {
            std::lock_guard<std::mutex> guard(lock_);
            for (const Want& want : wants_)
                if (!absent_.count(want.path) && !g_coverQueue.unavailable(want.key)) { job = want; break; }
        }
        if (job.key.empty()) { usleep(15000); return; }
        struct stat st{};
        const bool exists = stat(job.path.c_str(), &st) == 0;
        CoverCell cell;
        cell.key = job.key; cell.w = job.w; cell.h = job.h;
        std::string error;
        const bool ok = exists && sfm::store::images::decodeFileToRgba(job.path, job.w, job.h, 0, sfm::store::images::Fit::Contain,
                                                                       cell.rgba, error, job.w > 200 ? 16 : 10);
        bool first = false;
        if (ok && !job.topic.empty()) {
            std::lock_guard<std::mutex> guard(lock_);
            first = logged_.insert(job.key).second; // uma linha por capa
        }
        if (first) sfm_diag::write("CAPA", "origem=disco topic_id=" + job.topic + " status=0 bytes=" + std::to_string(st.st_size));
        std::lock_guard<std::mutex> guard(lock_);
        if (ok) {
            ready_.push_back(std::move(cell));
            wants_.erase(std::remove_if(wants_.begin(), wants_.end(), [&](const Want& want) {
                return want.key == job.key && want.w == job.w && want.h == job.h; }), wants_.end());
            changed_ = true;
            return;
        }
        if (exists) { // arquivo estragado no cartão: baixa de novo uma vez
            remove(job.path.c_str());
            if (!broken_.insert(job.key).second) { g_coverQueue.markUnavailable(job.key); changed_ = true; }
        }
        absent_.insert(job.path);
        refreshQueue();
    }
    void fetchNext() {
        sfm::store::ImageFetch job;
        Want image;
        {
            std::lock_guard<std::mutex> guard(lock_);
            if (g_coverQueue.next(progressNowMs(), job))
                for (const Want& want : wants_) if (want.key == job.key) image = want;
        }
        if (job.key.empty()) { usleep(30000); return; }
        using sfm::store::FetchOutcome;
        int status = 0, retryAfter = 0;
        sfm::store::FetchHooks hooks;
        hooks.status = &status;
        hooks.retryAfter = &retryAfter;
        hooks.progress = [this](uint64_t, uint64_t) { return !stop_; };
        std::string body, error;
        const bool received = !image.path.empty() && sfm::store::httpFetch(job.url, body, error, 8000, hooks) && !body.empty();
        const bool saved = received && sfm::store::writeFileAtomic(image.path, body, error);
        const FetchOutcome outcome = image.path.empty() || (stop_ && !received) ? FetchOutcome::Cancelled
            : received ? FetchOutcome::Ok : status == 429 ? FetchOutcome::Limited
            : status == 404 || status == 410 ? FetchOutcome::Missing : FetchOutcome::Failed;
        uint64_t wait = 0;
        {
            std::lock_guard<std::mutex> guard(lock_);
            g_coverQueue.finish(job, outcome, retryAfter, progressNowMs());
            wait = g_coverQueue.waitFor(job.host, progressNowMs());
            if (saved) {
                absent_.erase(image.path); // a thread do disco decodifica
                logged_.insert(image.key);
            } else if (received) g_coverQueue.markUnavailable(job.key); // cartão cheio ou protegido: não insiste
            if (!saved) changed_ = true;
        }
        if (!image.topic.empty() && outcome != FetchOutcome::Cancelled)
            sfm_diag::write("CAPA", std::string("origem=") + (received ? "rede" : "rede-falha") + " topic_id=" + image.topic +
                " status=" + std::to_string(status) + " bytes=" + std::to_string(body.size()) +
                (received ? "" : " espera_ms=" + std::to_string(wait)) + " url=" + job.url);
    }
    static void* disk(void* self) {
        sfm::leaveScreenCore();
        auto& art = *static_cast<StoreArtwork*>(self);
        while (!art.stop_) art.decodeNext();
        return nullptr;
    }
    static void* network(void* self) {
        sfm::leaveScreenCore();
        auto& art = *static_cast<StoreArtwork*>(self);
        while (!art.stop_) art.fetchNext();
        return nullptr;
    }
    std::mutex lock_;
    std::atomic<bool> stop_{false};
    bool changed_ = false;
    std::vector<Want> wants_;
    std::vector<CoverCell> ready_;
    std::set<std::string> absent_, broken_, logged_; // logged_: threads de disco e rede, com lock_
    pthread_t threads_[kThreads]{};
    int count_ = 0;
};

// Painel da loja em duas colunas: seções à esquerda; à direita, a faixa de
// destaque da seção e, embaixo, a prévia dos jogos ou os cartões explicativos.
struct StorePanel {
    std::string title, subtitle, open = "Abrir";
    std::vector<Tile> rows;
    std::vector<std::pair<int, std::string>> groups; // primeira linha de cada grupo e o nome dele
    bool values = false, search = false;             // values: a linha mostra o valor atual (filtros)
    std::function<void(std::vector<Tile>&)> live;    // atualiza as linhas; a tela redesenha quando mudam
    std::function<std::string(int)> pill;            // texto curto na faixa (contagem)
    std::function<const std::vector<const sfm::store::StoreGame*>*(int)> games; // nulo = a seção não lista jogos
    std::function<std::vector<Tile>(int)> cards;
    std::function<std::pair<std::string, std::string>(int)> empty; // título e dica quando games vem vazio
    std::string gamesTitle = "Mais recentes";
    std::function<std::string(int)> cardsTitle; // título acima dos cartões
};
struct StorePick {
    int row = -1;
    const sfm::store::StoreGame* game = nullptr; // capa escolhida na prévia
    bool search = false;
};

constexpr const char* kEmptyCard = "vazio"; // cartão único que vira a tela de "nada aqui"
constexpr int kPaneX = 448, kPaneW = 796, kPaneTop = 108;

static void drawPaneHeading(const std::string& text, int x, int y) {
    fillRound(x, y + 2, 5, 20, 2, C_ACC);
    drawText(fS, text, x + 16, y, C_TXT, 700);
}
// Capa (ou o lugar dela). Devolve true enquanto a imagem está a caminho.
static bool drawStoreCover(StoreArtwork& artwork, const sfm::store::StoreGame& game, int x, int y, int w, int h, u64 frame) {
    const auto key = storeCoverKey(game);
    if (const CoverCell* cover = storeCell(key, w, h)) {
        blitRgba(x, y, w, h, w * 4, cover->rgba.data());
        return false;
    }
    fillRound(x, y, w, h, w > 200 ? 16 : 10, mix(C_PANEL, C_ACC, 22));
    const bool large = w > 200;
    if (game.cover.empty() || artwork.missing(key)) {
        const int icon = large ? 80 : 44;
        drawIcon(Icon::Game, x + (w - icon) / 2, y + h / 2 - icon * 3 / 4, icon);
        drawText(large ? fS : fXS, "Sem capa", x + w / 2, y + h / 2 + icon / 2, C_READ, w - 8, 2);
        return false;
    }
    drawSpinner(x + w / 2, y + h / 2 - (large ? 16 : 0), large ? 26 : 16, frame, C_ACC);
    if (large) drawText(fS, "Carregando a capa", x + w / 2, y + h / 2 + 30, C_READ, w - 20, 2);
    return true;
}
static void storeWantCovers(StoreArtwork& artwork, const std::vector<const sfm::store::StoreGame*>& games, int w, int h) {
    std::vector<StoreArtwork::Want> wants;
    for (const auto* game : games) {
        const auto key = storeCoverKey(*game);
        if (!game->cover.empty() && !key.empty() && !storeCell(key, w, h))
            wants.push_back({key, game->cover, storeCoverPath(key), game->topicId, w, h});
    }
    artwork.want(std::move(wants));
}

static StorePick storePanel(StorePanel panel, int& selected, StoreArtwork& artwork) {
    DirectionRepeat repeat;
    auto& rows = panel.rows;
    const int n = int(rows.size());
    const int rowH = std::min(64, (498 - 34 * int(panel.groups.size())) / n);
    auto rowY = [&](int i) {
        int y = 116 + i * rowH;
        for (const auto& group : panel.groups) if (group.first <= i) y += 34;
        return y;
    };
    constexpr int pw = Shelf::previewWidth, ph = Shelf::previewHeight, coverY = 346;
    constexpr int coverStep = (kPaneW - pw) / (Shelf::previewColumns - 1);
    int cover = -1; // -1 = foco na lista
    std::string drawn, wanted;
    unsigned version = 0;
    bool waiting = false;
    for (;;) {
        if (g_quit || g_session.menuPending) return {};
        if (!appletMainLoop()) { g_quit = true; return {}; }
        padUpdate(&pad);
        updateTouch();
        pump();
        if (panel.live) panel.live(rows);
        if (artwork.collect()) ++version;
        const u64 d = padGetButtonsDown(&pad);
        if (d & HidNpadButton_B) return {};
        if (d & HidNpadButton_Minus) { g_session.home(); return {}; }
        if (d & HidNpadButton_Plus) { g_session.menu(); return {}; }
        if (panel.search && (d & HidNpadButton_X)) return {selected, nullptr, true};
        const auto dir = readDirection(repeat);
        if (dir.y) { selected = (selected + dir.y + n) % n; cover = -1; }
        const auto* games = panel.games ? panel.games(selected) : nullptr;
        const int covers = games ? std::min(int(games->size()), int(Shelf::previewColumns)) : 0;
        if (dir.x) cover = std::clamp(cover + dir.x, -1, covers - 1);
        if (cover >= covers) cover = -1;
        if (d & HidNpadButton_A) return {selected, cover >= 0 ? (*games)[size_t(cover)] : nullptr, false};
        if (tp.released && !tp.moved) {
            if (inRect(tp.x, tp.y, kScreenHelp.x, kScreenHelp.y, kScreenHelp.w, kScreenHelp.h)) {
                helpMenu();
                drawn.clear();
                continue;
            }
            int kx = 30;
            const int openW = keyHintWidth("A", panel.open) + 22;
            if (inRect(tp.x, tp.y, kx, 648, openW - 10, 46)) return {selected, cover >= 0 ? (*games)[size_t(cover)] : nullptr, false};
            kx += openW;
            if (panel.search) {
                const int searchW = keyHintWidth("X", "Buscar") + 22;
                if (inRect(tp.x, tp.y, kx, 648, searchW - 10, 46)) return {selected, nullptr, true};
                kx += searchW;
            }
            if (inRect(tp.x, tp.y, kx, 648, keyHintWidth("B", "Voltar") + 12, 46)) return {};
            if (inRect(tp.x, tp.y, kPaneX, kPaneTop, kPaneW, 176)) return {selected, nullptr, false};
            for (int i = 0; i < covers; ++i)
                if (inRect(tp.x, tp.y, kPaneX + i * coverStep, coverY, pw, ph + 48)) return {selected, (*games)[size_t(i)], false};
            for (int i = 0; i < n; ++i)
                if (inRect(tp.x, tp.y, 36, rowY(i), 392, rowH)) return {selected = i, nullptr, false};
        }
        const std::string need = std::to_string(selected) + ":" + std::to_string(g_storeGeneration) + ":" +
                                 (covers ? games->front()->id + std::to_string(covers) : std::string());
        if (need != wanted) {
            wanted = need;
            storeWantCovers(artwork, covers ? std::vector<const sfm::store::StoreGame*>(games->begin(), games->begin() + covers)
                                            : std::vector<const sfm::store::StoreGame*>(), pw, ph);
        }
        const u64 frame = progressNowMs() / 150;
        std::string sig = need + ":" + std::to_string(cover) + ":" + std::to_string(version) + (waiting ? ":" + std::to_string(frame) : "");
        for (const Tile& row : rows) sig += "|" + row.subtitle + "|" + row.badge;
        if (sig == drawn) { svcSleepThread(10000000LL); continue; }
        drawn = sig;
        waiting = false;

        drawScreenHeader(panel.title, panel.subtitle);
        // ---- seções
        fillRound(36, kPaneTop, 392, 514, 22, C_PANEL);
        for (const auto& group : panel.groups) {
            const int y = rowY(group.first) - 30;
            fillRound(54, y + 2, 4, 18, 2, C_ACC);
            drawText(fXS, group.second, 68, y, C_ACC, 330);
        }
        for (int i = 0; i < n; ++i) {
            const int y = rowY(i), tile = std::min(40, rowH - 10);
            const bool focus = i == selected;
            const Col tone = iconColor(rows[size_t(i)].icon);
            if (focus) {
                fillRound(46, y, 372, rowH - 2, 13, cover < 0 ? C_ACC : mix(C_PANEL, C_ACC, 110));
                fillRound(48, y + 2, 368, rowH - 6, 11, mix(C_PANEL, C_ACC, 44));
            }
            fillRound(58, y + (rowH - 2 - tile) / 2, tile, tile, 10, mix(C_PANEL, tone, 62));
            drawIcon(rows[size_t(i)].icon, 58 + (tile - 24) / 2, y + (rowH - 2 - 24) / 2, 24);
            const int tx = 58 + tile + 14;
            if (panel.values) {
                drawText(fXS, rows[size_t(i)].title, tx, y + 7, C_READ, 406 - tx);
                drawText(fS, rows[size_t(i)].subtitle, tx, y + rowH / 2 - 2, C_TXT, 406 - tx);
            } else {
                const int badge = rows[size_t(i)].badge.empty() ? 0 : std::min(170, textWidth(fXS, sfm::i18n::tr(rows[size_t(i)].badge)));
                drawText(fS, rows[size_t(i)].title, tx, y + (rowH - 2 - 26) / 2, C_TXT, 396 - badge - tx);
                drawText(fXS, rows[size_t(i)].badge, 406, y + (rowH - 2 - 20) / 2, C_READ, 170, 1);
            }
        }
        // ---- faixa de destaque
        const Tile& row = rows[size_t(selected)];
        const Col tone = iconColor(row.icon), black{0, 0, 0, 255}, white{255, 255, 255, 255};
        drawShadow(kPaneX, kPaneTop, kPaneW, 176, 20, 8);
        fillRoundGradientH(kPaneX, kPaneTop, kPaneW, 176, 20, mix(tone, black, 130), mix(tone, black, 215));
        fillCircle(kPaneX + kPaneW - 300, kPaneTop + 88, 66, mix(mix(tone, black, 180), white, 18));
        drawIcon(row.icon, kPaneX + kPaneW - 300 - 42, kPaneTop + 88 - 42, 84);
        const std::string pill = panel.pill ? panel.pill(selected) : std::string();
        int ty = kPaneTop + 34;
        if (!pill.empty()) {
            ty = kPaneTop + 54;
            fillRound(kPaneX + 26, kPaneTop + 18, textWidth(fXS, sfm::i18n::tr(pill)) + 24, 28, 8, mix(mix(tone, black, 130), white, 40));
            drawText(fXS, pill, kPaneX + 38, kPaneTop + 21, white, 400);
        }
        drawText(fL, row.title, kPaneX + 26, ty, white, 400);
        drawWrapped(fXS, row.subtitle, kPaneX + 26, ty + 48, 400, 23, Col{232, 236, 242, 255});
        const int bw = textWidth(fS, sfm::i18n::tr(panel.open)) + 74, bx = kPaneX + kPaneW - 26 - bw, by = kPaneTop + 64;
        fillRound(bx, by, bw, 48, 14, Col{244, 246, 250, 255});
        fillCircle(bx + 26, by + 24, 14, mix(tone, black, 130));
        drawText(fXS, "A", bx + 26, by + 14, white, 0, 2, false);
        drawText(fS, panel.open, bx + 50, by + 12, Col{22, 28, 40, 255});
        // ---- jogos da seção ou cartões
        auto emptyNote = [](Icon icon, const std::pair<std::string, std::string>& text) {
            constexpr int cx = kPaneX + kPaneW / 2;
            fillCircle(cx, 410, 54, mix(C_BG, C_ACC, 36));
            drawIcon(icon, cx - 34, 376, 68);
            drawText(fM, text.first, cx, 484, C_TXT, kPaneW - 40, 2);
            drawWrapped(fS, text.second, kPaneX + 90, 526, kPaneW - 180, 28, C_READ, 2);
        };
        if (games) {
            drawPaneHeading(panel.gamesTitle, kPaneX, 304);
            if (!covers) emptyNote(row.icon, panel.empty ? panel.empty(selected) : std::make_pair(std::string("Nenhum jogo encontrado"), std::string()));
            for (int i = 0; i < covers; ++i) {
                const auto& game = *(*games)[size_t(i)];
                const int x = kPaneX + i * coverStep;
                if (i == cover) fillRound(x - 5, coverY - 5, pw + 10, ph + 10, 14, C_ACC);
                if (drawStoreCover(artwork, game, x, coverY, pw, ph, frame)) waiting = true;
                drawText(fXS, game.title, x, coverY + ph + 8, i == cover ? C_ACC : C_TXT, pw + 8, 0, false);
                drawText(fXS, game.size, x, coverY + ph + 30, C_READ, pw, 0, false);
            }
        } else if (panel.cards) {
            const auto cards = panel.cards(selected);
            const bool none = cards.size() == 1 && cards[0].badge == kEmptyCard;
            if (!none && panel.cardsTitle) drawPaneHeading(panel.cardsTitle(selected), kPaneX, 304);
            if (none) emptyNote(cards[0].icon, {cards[0].title, cards[0].subtitle});
            else {
                const int columns = cards.size() % 2 ? 3 : 2, count = int(cards.size());
                const int cw = (kPaneW - (columns - 1) * 16) / columns, ch = count > columns ? 130 : 190;
                for (int i = 0; i < count; ++i) {
                    const int x = kPaneX + i % columns * (cw + 16), y = 342 + i / columns * (ch + 16);
                    const Col cardTone = iconColor(cards[size_t(i)].icon);
                    fillRound(x, y, cw, ch, 16, C_PANEL);
                    fillRound(x + 18, y + 16, 44, 44, 11, mix(C_PANEL, cardTone, 62));
                    drawIcon(cards[size_t(i)].icon, x + 27, y + 25, 26);
                    if (!cards[size_t(i)].badge.empty()) {
                        const std::string badge = fitText(fXS, sfm::i18n::tr(cards[size_t(i)].badge), cw - 110);
                        const int width = textWidth(fXS, badge) + 20;
                        fillRound(x + cw - 16 - width, y + 24, width, 28, 8, mix(C_PANEL, C_ACC, 50));
                        drawText(fXS, badge, x + cw - 6 - width, y + 27, C_TXT, 0, 0, false);
                    }
                    const int textY = ch > 150 ? y + 80 : y + 68;
                    drawText(ch > 150 ? fM : fS, cards[size_t(i)].title, x + 18, textY, C_TXT, cw - 36);
                    drawWrapped(fXS, cards[size_t(i)].subtitle, x + 18, textY + (ch > 150 ? 38 : 30), cw - 36, 22, C_READ);
                }
            }
        }
        if (panel.search) drawScreenFooter({{"A", panel.open}, {"X", "Buscar"}, {"B", "Voltar"}}, false);
        else drawScreenFooter({{"A", panel.open}, {"B", "Voltar"}}, false);
        present();
    }
}

// Fila de downloads da loja: pausar, retomar e remover. A fila fica salva no
// cartão (cache/store/downloads.txt), então itens pausados sobrevivem a
// reiniciar o app; retomar continua do que já foi baixado.
static void storeQueuePanel() {
    using sfm::store::DlState;
    while (!g_quit && !g_session.menuPending) {
        if (g_storeDl.empty()) {
            resultScreen(StateKind::Empty, "A fila de downloads está vazia",
                "Inicie um download por torrente (magnet ou .torrent) e ele aparece aqui — com pausa, "
                "retomada e progresso salvos no cartão.", {{"B", "Voltar"}});
            return;
        }
        std::vector<std::string> options = {"Voltar", "Pausar tudo", "Retomar tudo"};
        for (const auto& item : g_storeDl.items()) {
            std::string line = item.name + " — " + sfm::i18n::tr(sfm::store::dlStateName(item.state));
            if (item.totalBytes && item.state != DlState::Done)
                line += " · " + std::to_string(item.doneBytes * 100 / item.totalBytes) + "%";
            if (!item.note.empty()) line += " · " + item.note;
            options.push_back(line);
            options.push_back(sfm::i18n::tr("Remover da fila: ") + item.name);
        }
        const int choice = modal("Fila de downloads",
            "Torrentes baixando, pausados ou aguardando. Durante um download, X pausa sem perder o que já foi baixado.",
            options, 1);
        if (choice <= 0) return;
        if (choice == 1) {
            g_storeDl.pauseAll();
            storeSaveDlQueue();
            sfm_diag::write("TORRENTE", "etapa=fila resultado=pausou-tudo itens=" + std::to_string(g_storeDl.size()));
            continue;
        }
        if (choice == 2) {
            g_storeDl.resumeAll();
            storeSaveDlQueue();
            sfm_diag::write("TORRENTE", "etapa=fila resultado=retomou-tudo itens=" + std::to_string(g_storeDl.size()));
            continue;
        }
        const size_t slot = size_t(choice) - 3;
        const size_t index = slot / 2;
        if (index >= g_storeDl.items().size()) continue;
        const sfm::store::DlItem item = g_storeDl.items()[index]; // cópia: a fila muda durante a ação
        if (slot % 2 == 1) {
            g_storeDl.remove(item.id);
            storeSaveDlQueue();
            sfm_diag::write("TORRENTE", "etapa=fila resultado=removido id=" + item.id);
            continue;
        }
        // Ação do item: retomar/iniciar o download. A origem guardada decide
        // como reler: magnet direto ou arquivo .torrent do cartão.
        sfm::net::torrent::MetaInfo meta;
        std::string err;
        bool parsed = false;
        if (item.source.compare(0, 8, "magnet:?") == 0) {
            parsed = sfm::net::torrent::parseMagnet(item.source, meta, err);
        } else if (!item.source.empty() && item.source.rfind("torrente:", 0) != 0) {
            std::ifstream f(item.source, std::ios::binary | std::ios::ate);
            const auto size = f.tellg();
            if (size > 0 && size <= (32 << 20)) {
                std::string bytes(size_t(size), ' ');
                f.seekg(0);
                parsed = f.read(bytes.data(), size) && sfm::net::torrent::parseTorrentBytes(bytes, meta, err);
            }
        }
        if (!parsed) {
            message("Fila de downloads", sfm::i18n::tr("A origem de ") + item.name + " " +
                    sfm::i18n::tr("não pôde ser lida") + " (" +
                    (err.empty() ? sfm::i18n::tr("arquivo indisponível") : wrapText(err, 48)) + "). " +
                    sfm::i18n::tr("Abra o torrente de novo para baixá-lo."));
            continue;
        }
        sfm_diag::write("TORRENTE", "etapa=fila resultado=retomando id=" + item.id + " nome=" + item.name);
        downloadTorrentMeta(meta, item.name, false, item.source, item.id);
        g_cancel = false; // retomar um item não cancela a próxima operação
    }
}

static void storeDownloadsPanel(StoreArtwork& artwork) {
    StorePanel panel;
    panel.title = "Loja  /  Downloads";
    panel.subtitle = "Receber, abrir, acompanhar e retomar";
    panel.groups = {{0, "Receber"}, {2, "Acompanhar"}};
    panel.rows = {
        {Icon::Phone, "Ligar servidor", "Envie um magnet ou link pelo celular. Jogos serão instalados no microSD.", ""},
        {Icon::Torrent, "Abrir torrente", "Escolha um arquivo no cartão ou envie pelo celular.", ""},
        {Icon::Install, "Fila de instalação", "Veja os jogos aguardando instalação.", std::to_string(g_installQueue.size())},
        {Icon::Drive, "Google Drive", "Retome downloads interrompidos.", ""},
        {Icon::Torrent, "Fila de downloads", "Pausar, retomar e remover torrentes. A fila fica salva no cartão.", std::to_string(g_storeDl.size())}};
    panel.cardsTitle = [](int row) { return std::string(row < 2 ? "Como funciona" : row == 2 ? "Próximos da fila" : row == 4 ? "Pausar e retomar" : "Resumo"); };
    panel.cards = [](int row) -> std::vector<Tile> {
        if (row == 0) return {{Icon::Wifi, "Ligue", "O Switch mostra um código QR.", "1"},
                              {Icon::Phone, "Abra no celular", "Aponte a câmera para o código.", "2"},
                              {Icon::Link, "Envie o link", "O download começa aqui no Switch.", "3"}};
        if (row == 1) return {{Icon::File, "Escolha", "Um arquivo .torrent do cartão.", "1"},
                              {Icon::Torrent, "Acompanhe", "Velocidade, peers e tempo restante.", "2"},
                              {Icon::Install, "Instale", "Jogos são instalados no fim.", "3"}};
        if (row == 2) {
            if (g_installQueue.empty())
                return {{Icon::Install, "A fila está vazia", "Marque jogos e use X → Pôr na fila de instalação.", kEmptyCard}};
            std::vector<Tile> queued;
            for (size_t i = 0; i < g_installQueue.size() && i < 4; ++i)
                queued.push_back({Icon::Game, sfm::i18n::literal(g_installQueue[i].name), "Aguardando instalação", std::to_string(i + 1)});
            return queued;
        }
        if (row == 4) return {{Icon::Torrent, "Pausar", "X durante o download, ou Pausar tudo aqui.", "1"},
                              {Icon::Install, "Retomar", "Continua do que já foi baixado.", "2"},
                              {Icon::Cloud, "Persiste", "A fila fica salva no cartão e volta ao reiniciar o app.", "3"}};
        return {{Icon::Drive, "Downloads interrompidos", "Escolha um para continuar.", ""},
                {Icon::File, "Arquivos", "São salvos no microSD.", ""}};
    };
    int selected = 0;
    const int action = storePanel(panel, selected, artwork).row;
    if (action == 0) addFromPhone();
    if (action == 1) addFromTorrent();
    if (action == 2) installQueueMenu();
    if (action == 3) downloadsMenu();
    if (action == 4) storeQueuePanel();
}

// Espera a primeira biblioteca com a tela viva. false = voltou ou não há biblioteca.
static bool storeWaitLibrary() {
    storeStart(false);
    for (;;) {
        storePoll();
        if (!g_storeListGames.empty()) return true;
        if (!appletMainLoop()) { g_quit = true; return false; }
        if (g_quit || g_session.menuPending) return false;
        padUpdate(&pad);
        updateTouch();
        pump();
        const u64 down = padGetButtonsDown(&pad);
        if (down & HidNpadButton_Minus) { g_session.home(); return false; }
        if (down & HidNpadButton_Plus) { g_session.menu(); return false; }
        const auto now = g_library.snapshot();
        StateView view;
        view.header = "Loja de jogos";
        view.place = "Biblioteca";
        if (now.running) {
            view.title = now.stage == sfm::store::Stage::Opening ? "Abrindo a loja" : "Preparando a loja";
            view.text = now.stage == sfm::store::Stage::Opening
                ? "Só um instante."
                : "Na primeira vez o catálogo é baixado e organizado. Depois ele abre direto do cartão.";
            view.detail = storeStageText(now);
            view.done = now.done;
            view.total = now.total;
            view.keys = {{"B", "Voltar"}};
        } else {
            view.kind = StateKind::Error;
            view.title = "Não foi possível abrir a loja";
            view.text = "Confira o Wi-Fi do Switch e tente de novo.";
            view.detail = g_storeError;
            view.keys = {{"A", "Tentar de novo"}, {"B", "Voltar"}};
        }
        const int key = stateKey(view, down);
        if (key == 0 && !now.running) { storeStart(true); continue; }
        if (key >= 0) return false; // B: a preparação continua em segundo plano
        drawStateScreen(view);
        present();
        for (int i = 0; i < 6 && !(padGetButtons(&pad) & ~down); ++i) svcSleepThread(16000000ULL);
    }
}

static void storeScreen() {
    if (!storeWaitLibrary()) return;
    StoreArtwork artwork;

    enum class View { Category, Grid, Detail, Filters };
    View view = View::Category; // seletor antes da grade (mantém "Todos")
    int sel = 0, filterSel = 0, catSel = 0;
    DirectionRepeat repeat;
    std::string lastDrawn, drawnScreen;
    std::string querySig, cachedQuerySig, wantSig;
    unsigned artVersion = 0; // muda quando chega imagem
    std::vector<const sfm::store::StoreGame*> list;
    std::string detailKey;
    bool detailLoaded = false, onlyFavorites = false;
    sfm::store::StoreGame detailFull;
    std::string openId;      // jogo escolhido na prévia: abre direto no detalhe
    std::string favoriteSig; // congelado no detalhe: desmarcar não troca o jogo aberto
    int detailScroll = 0, detailMax = 0;

    for (;;) {
        if (g_quit || g_session.menuPending) return;
        if (!appletMainLoop()) { g_quit = true; return; }
        padUpdate(&pad);
        updateTouch();
        pump();
        const u64 d = padGetButtonsDown(&pad);
        const auto dir = readDirection(repeat);
        constexpr int perPage = kPerPage;
        storePoll();
        if (artwork.collect()) ++artVersion;
        if ((view == View::Grid || view == View::Detail) && tp.released && !tp.moved &&
            inRect(tp.x, tp.y, kScreenHelp.x, kScreenHelp.y, kScreenHelp.w, kScreenHelp.h)) {
            helpMenu();
            lastDrawn.clear();
            continue;
        }

        // ---- seletor de categoria (antes da grade)
        if (view == View::Category) {
            // Linhas dinâmicas: categoria sem item legítimo não aparece no
            // painel (contagem 0 fica fora). Após a categoria vem o submenu
            // de exibição (tudo ou gênero) antes da listagem.
            const std::vector<sfm::store::StoreCategory> cats = sfm::store::panelCategories(
                {sfm::store::StoreCategory::Game, sfm::store::StoreCategory::Mod,
                 sfm::store::StoreCategory::Port, sfm::store::StoreCategory::Homebrew},
                std::vector<int>(g_storeCatCounts, g_storeCatCounts + 5));
            const int kFavorites = 1 + int(cats.size());
            const bool searchActive = !g_storeSearch.empty();
            const int kClearSearch = kFavorites + (searchActive ? 1 : 0);
            const int kDownloads = kClearSearch + 1;
            const int kUpdate = kDownloads + 1;
            // Linha → categoria (0 = Todos; linhas de categoria; Favoritos =
            // Todos com filtro de favoritos).
            auto categoryForRow = [&](int row) -> sfm::store::StoreCategory {
                if (row > 0 && row <= kFavorites)
                    return row == kFavorites ? sfm::store::StoreCategory::All : cats[size_t(row - 1)];
                return sfm::store::StoreCategory::All;
            };
            // Prévia de cada seção, calculada uma vez por versão do catálogo.
            std::map<int, std::vector<const sfm::store::StoreGame*>> previews;
            unsigned previewGeneration = g_storeGeneration;
            StorePanel panel;
            panel.title = "Loja de jogos";
            panel.subtitle = "Biblioteca   /   Downloads   /   Configurações";
            panel.search = true;
            panel.groups = {{0, "Biblioteca"}, {kDownloads, "Gerenciar"}};
            panel.cardsTitle = [&](int row) {
                if (row == kDownloads) return std::string("Receber e acompanhar");
                if (row == kUpdate) return std::string("Resumo");
                if (searchActive && row == kClearSearch) return std::string("Limpar busca");
                return std::string("O que dá para mudar");
            };
            panel.rows = {
                {Icon::Store, "Todos", "Explore a biblioteca completa ou busque um título com X.", ""}};
            for (const sfm::store::StoreCategory category : cats) {
                if (category == sfm::store::StoreCategory::Game)
                    panel.rows.push_back({Icon::Game, "Jogos", "Jogos para Nintendo Switch", ""});
                else if (category == sfm::store::StoreCategory::Mod)
                    panel.rows.push_back({Icon::Image, "Mods", "Modificações para seus jogos", ""});
                else if (category == sfm::store::StoreCategory::Port)
                    panel.rows.push_back({Icon::Archive, "Ports", "Adaptações para o Switch", ""});
                else
                    panel.rows.push_back({Icon::App, "Homebrew", "Aplicativos e projetos da comunidade", ""});
            }
            panel.rows.push_back({Icon::Star, "Favoritos", "Os títulos que você guardou com X.", ""});
            if (searchActive) // busca ativa visível: opção de limpar na tela inicial da loja
                panel.rows.push_back({Icon::Clean, "Limpar busca", "Busca ativa — apaga o termo e mostra o catálogo completo.", ""});
            panel.rows.push_back({Icon::Torrent, "Downloads", "Receba links, abra arquivos .torrent ou acompanhe a fila de instalação.", ""});
            panel.rows.push_back({Icon::Cloud, "Atualizar catálogo", "Verifique se há novos títulos na internet.", ""});
            panel.rows.push_back({Icon::Settings, "Configurações", "Personalize o tema e o idioma do aplicativo.", ""});
            panel.games = [&](int row) -> const std::vector<const sfm::store::StoreGame*>* {
                if (row > kFavorites) return nullptr;
                if (previewGeneration != g_storeGeneration) { previews.clear(); previewGeneration = g_storeGeneration; }
                const auto known = previews.find(row);
                if (known != previews.end()) return &known->second;
                StoreTimer timer{"previa"};
                sfm::store::StoreQuery q;
                q.category = categoryForRow(row);
                q.sort = sfm::store::SortKey::Year;
                q.ascending = false;
                auto found = sfm::store::applyQuery(g_storeListGames, q);
                if (row == kFavorites)
                    found.erase(std::remove_if(found.begin(), found.end(), [](const auto* g) { return !storeIsFav(g->id); }), found.end());
                if (found.size() > size_t(Shelf::previewColumns)) found.resize(size_t(Shelf::previewColumns));
                return &(previews[row] = std::move(found));
            };
            panel.empty = [&](int row) -> std::pair<std::string, std::string> {
                if (row == kFavorites) return {"Nenhum favorito ainda", "Abra um jogo e aperte X para guardar aqui."};
                return {"Nenhum jogo nesta seção", "Atualize o catálogo para conferir novos títulos."};
            };
            panel.pill = [&](int row) -> std::string {
                if (row == 0) return std::to_string(g_storeCatCounts[0]) + " títulos";
                if (row > 0 && row < kFavorites)
                    return std::to_string(g_storeCatCounts[int(categoryForRow(row))]) + " títulos";
                if (row == kFavorites) return std::to_string(g_storeFavs.size()) + " títulos";
                if (searchActive && row == kClearSearch) return g_storeSearch; // o termo ativo na faixa
                return row == kUpdate ? panel.rows[size_t(kUpdate)].badge : std::string();
            };
            panel.cards = [&](int row) -> std::vector<Tile> {
                if (row == kDownloads) return {
                    {Icon::Phone, "Ligar servidor", "Envie links pelo celular.", ""},
                    {Icon::Torrent, "Abrir torrente", "Use um arquivo do cartão.", ""},
                    {Icon::Install, "Fila de instalação", "Jogos aguardando.", std::to_string(g_installQueue.size())},
                    {Icon::Drive, "Google Drive", "Retome o que parou.", ""}};
                if (row == kUpdate) return {
                    {Icon::Store, std::to_string(g_storeCatCounts[0]) + " títulos", "Salvos no cartão, abrem sem internet.", ""},
                    {Icon::Cloud, g_library.snapshot().running ? "Verificando" : g_storeNews.empty() ? "Pronto" : g_storeNews,
                     "A loja continua funcionando durante a atualização.", ""}};
                if (searchActive && row == kClearSearch) return {
                    {Icon::Clean, "Limpar busca", "Zera o termo e mostra o catálogo completo.", ""}};
                return {{Icon::Settings, "Tema", "Cores claras ou escuras.", ""},
                        {Icon::Text, "Idioma", "Português, inglês ou espanhol.", ""}};
            };
            panel.live = [&](std::vector<Tile>& rows) {
                storePoll();
                for (int i = 0; i <= kFavorites && i < int(rows.size()); ++i) {
                    if (i == 0) rows[size_t(i)].badge = std::to_string(g_storeCatCounts[0]);
                    else if (i == kFavorites) rows[size_t(i)].badge = std::to_string(g_storeFavs.size());
                    else rows[size_t(i)].badge = std::to_string(g_storeCatCounts[int(categoryForRow(i))]);
                }
                const auto now = g_library.snapshot();
                rows[size_t(kUpdate)].badge = !now.running ? g_storeNews
                    : now.total ? std::to_string(now.done * 100 / now.total) + "%" : "Verificando…";
                rows[size_t(kUpdate)].subtitle = now.running ? storeStageText(now) + ". Pode continuar usando a loja."
                    : !g_storeError.empty() ? "A biblioteca salva no cartão continua valendo. " + g_storeError
                    : "Verifique se há novos títulos na internet.";
            };
            const StorePick pick = storePanel(panel, catSel, artwork);
            wantSig.clear(); // a fila de capas passou a ser da prévia
            lastDrawn.clear();
            if (pick.row < 0) return; // volta ao Início
            if (pick.search) {
                std::string text = g_storeSearch;
                if (!storeSearchPrompt(text, text)) continue;
                g_storeSearch = text;
                sfm_diag::write("LOJA", "etapa=busca resultado=definida termo=" + g_storeSearch);
            } else if (searchActive && pick.row == kClearSearch) {
                // Opção visível de limpar busca: zera o termo e o catálogo
                // completo volta a aparecer (a busca não fica "travada").
                sfm_diag::write("LOJA", "etapa=busca resultado=limpa termo=" + g_storeSearch);
                g_storeSearch.clear();
                continue;
            } else if (pick.row == kDownloads) { storeDownloadsPanel(artwork); continue; }
            else if (pick.row == kUpdate) { storeStart(true); continue; } // em segundo plano: a linha mostra o andamento
            else if (pick.row > kUpdate) {
                settingsMenu();
                if (g_quit || g_session.menuPending || !storeWaitLibrary()) return; // o idioma pode ter mudado
                continue;
            }
            // Submenu de exibição antes da listagem: "Exibir tudo" ou um
            // gênero dos dados do catálogo (não se inventa gênero).
            const sfm::store::StoreCategory cat = categoryForRow(pick.row);
            sfm::store::StoreQuery poolQuery;
            poolQuery.category = cat;
            const auto pool = sfm::store::applyQuery(g_storeListGames, poolQuery);
            std::vector<std::string> options = {"Exibir tudo"};
            for (const std::string& token : sfm::store::genreTokens(pool)) options.push_back(token);
            const int display = modal("Exibição", "Como quer ver a listagem?", options, 0);
            if (display < 0) continue; // B volta ao painel de categorias
            g_storeGenre = display == 0 ? std::string() : options[size_t(display)];
            sfm_diag::write("LOJA", std::string("etapa=exibicao categoria=") + storeCategoryName(cat) +
                                    " genero=" + (g_storeGenre.empty() ? std::string("tudo") : g_storeGenre));
            g_storeCategory = cat;
            onlyFavorites = pick.row == kFavorites;
            sel = 0;
            view = View::Grid;
            openId = pick.game ? pick.game->id : std::string();
            continue;
        }

        // ---- consulta: list = catálogo filtrado/categorizado/ordenado.
        // Recalculada só quando algo muda (ordenar 7.385 itens a cada quadro
        // de 10 ms queimava CPU à toa).
        if (view != View::Detail) favoriteSig = onlyFavorites ? "f" + std::to_string(g_storeFavs.size()) : std::string();
        querySig = std::to_string(int(g_storeCategory)) + favoriteSig + "|" + g_storeSearch + "|" +
                   g_storeGenre + "|" + g_storeFormat + "|" + g_storeLanguage + "|" +
                   std::to_string(g_storeYearMin) + "|" + std::to_string(g_storeSizeMax) + "|" +
                   std::to_string(g_storeSortIdx) + "|" + std::to_string(g_storeGeneration);
        if (querySig != cachedQuerySig) {
            StoreTimer timer{"consulta"};
            cachedQuerySig = querySig;
            sfm::store::StoreQuery q;
            q.category = g_storeCategory;
            q.search = g_storeSearch;
            q.genre = g_storeGenre;
            q.language = g_storeLanguage;
            q.format = g_storeFormat;
            q.yearMin = g_storeYearMin;
            q.sizeMax = g_storeSizeMax;
            q.sort = kStoreSorts[g_storeSortIdx].key;
            q.ascending = kStoreSorts[g_storeSortIdx].ascending;
            list = sfm::store::applyQuery(g_storeListGames, q);
            if (onlyFavorites)
                list.erase(std::remove_if(list.begin(), list.end(), [](const auto* g) { return !storeIsFav(g->id); }), list.end());
            detailKey.clear(); // lista mudou: detalhe será relido
        }
        if (!openId.empty()) {
            const auto found = std::find_if(list.begin(), list.end(), [&](const auto* g) { return g->id == openId; });
            const bool filtered = g_storeYearMin || g_storeSizeMax || !(g_storeSearch + g_storeGenre + g_storeFormat + g_storeLanguage).empty();
            if (found == list.end() && filtered) {
                // Um filtro anterior escondia o jogo escolhido: a escolha vale mais.
                g_storeSearch.clear(); g_storeGenre.clear(); g_storeFormat.clear(); g_storeLanguage.clear();
                g_storeYearMin = 0; g_storeSizeMax = 0;
                continue;
            }
            openId.clear();
            if (found != list.end()) { sel = int(found - list.begin()); view = View::Detail; }
        }
        if (sel >= int(list.size())) sel = list.empty() ? 0 : int(list.size()) - 1;
        int first = sel / perPage * perPage;
        const auto pageStart = progressNowMs();
        bool haveDetail = false;

        // ---- entrada por visão
        if (view == View::Grid) {
            if (d & HidNpadButton_B) { view = View::Category; lastDrawn.clear(); continue; }
            if (d & HidNpadButton_Minus) { g_session.home(); return; }
            if (dir.x < 0 && sel > 0) --sel;
            if (dir.x > 0 && sel + 1 < int(list.size())) ++sel;
            // Cima/baixo andam uma linha; L/R trocam a página mantendo a posição.
            const int lastRow = (int(list.size()) - 1) / kGridCols;
            if (dir.y < 0 && sel >= kGridCols) sel -= kGridCols;
            if (dir.y > 0 && sel / kGridCols < lastRow) sel = std::min(int(list.size()) - 1, sel + kGridCols);
            if ((d & HidNpadButton_L) && first > 0) sel -= perPage;
            if ((d & HidNpadButton_R) && first + perPage < int(list.size()))
                sel = std::min(int(list.size()) - 1, sel + perPage);
            first = sel / perPage * perPage;
            if ((d & HidNpadButton_A) && sel < int(list.size())) view = View::Detail;
            if (d & HidNpadButton_X) {
                std::string s = g_storeSearch;
                if (storeSearchPrompt(s, s)) {
                    g_storeSearch = s; // vazio limpa
                    sel = 0;
                }
                lastDrawn.clear();
                continue;
            }
            if (d & HidNpadButton_Y) { g_storeSortIdx = (g_storeSortIdx + 1) % kStoreSortCount; continue; }
            if (d & HidNpadButton_Plus) { view = View::Filters; filterSel = 0; }
            if (tp.released && !tp.moved && !list.empty()) { // toque na célula
                for (int i = 0; i < perPage && first + i < int(list.size()); ++i) {
                    const int x = kGridX0 + (i % kGridCols) * (kCellW + kGridGap);
                    const int y = kGridY0 + (i / kGridCols) * (kCellH + kGridGap);
                    if (inRect(tp.x, tp.y, x, y, kCellW, kCellH)) {
                        sel = first + i;
                        view = View::Detail;
                        break;
                    }
                }
            }
            if (view != View::Grid) { lastDrawn.clear(); continue; }
        } else if (view == View::Detail) {
            if (list.empty()) { view = View::Grid; continue; }
            const int idx = std::min(sel, int(list.size()) - 1);
            const std::string dk = cachedQuerySig + ":" + std::to_string(idx);
            if (dk != detailKey) { // lê o registro completo só quando a seleção muda
                detailKey = dk;
                const sfm::store::StoreIndexEntry* entry =
                    g_storeListEntries.empty() ? nullptr :
                    g_storeListEntries[size_t(list[idx] - g_storeListGames.data())];
                detailLoaded = storeDetailGame(entry, *list[idx], detailFull);
                detailScroll = detailMax = 0;
            }
            detailScroll = std::clamp(detailScroll + dir.y * 60, 0, detailMax);
            haveDetail = detailLoaded;
            if (!haveDetail) { view = View::Grid; continue; }
            if (d & HidNpadButton_B) { view = View::Grid; lastDrawn.clear(); continue; }
            else if ((d & HidNpadButton_A) || (tp.released && !tp.moved &&
                     inRect(tp.x, tp.y, 36, 112 + Shelf::detailHeight + 14, Shelf::detailWidth, 50))) {
                if (detailFull.magnet.empty())
                    message("Detalhe indisponível", "Não deu para ler o registro deste jogo no catálogo.");
                else {
                    artwork.want({}); // as capas não disputam a rede com o download
                    wantSig.clear();
                    storeDownload(detailFull);
                }
                lastDrawn.clear();
            } else if (d & HidNpadButton_X) {
                storeToggleFav(detailFull.id, detailFull.title);
                lastDrawn.clear();
            } else if (d & HidNpadButton_Y) {
                std::string serr;
                sfm::store::InstalledGame inst;
                inst.id = detailFull.id;
                inst.title = detailFull.title;
                inst.updateVersion = sfm::store::bestUpdateVersion(detailFull);
                inst.version = sfm::store::latestVersion(detailFull);
                if (sfm::store::registryRecord(g_storeRegistry, inst))
                    sfm::store::registrySave(storeDir() + "/installed.json", g_storeRegistry, serr);
                lastDrawn.clear();
            }
        } else { // Filtros
            const std::vector<Tile> tiles = {
                {Icon::Game, "Gênero", g_storeGenre.empty() ? "Todos os gêneros" : g_storeGenre},
                {Icon::File, "Formato", g_storeFormat.empty() ? "Qualquer formato" : g_storeFormat},
                {Icon::Text, "Idioma", g_storeLanguage.empty() ? "Qualquer idioma" : g_storeLanguage},
                {Icon::Installed, "Ano mínimo", g_storeYearMin == 0 ? "Qualquer ano" : std::to_string(g_storeYearMin)},
                {Icon::Archive, "Tamanho máx.", g_storeSizeMax == 0 ? "Qualquer tamanho" : fmtSizeShort(g_storeSizeMax)},
                {Icon::Settings, "Ordenar por", kStoreSorts[g_storeSortIdx].label},
                {Icon::Clean, "Limpar filtros", "Incluir todos os títulos"},
                {Icon::Store, "Ver resultados", "Voltar ao catálogo"},
            };
            StorePanel panel;
            panel.title = "Loja  /  Filtros";
            panel.subtitle = "Refine os resultados do catálogo";
            panel.open = "Alterar";
            panel.values = true;
            panel.rows = tiles;
            panel.gamesTitle = "Resultados com estes filtros";
            panel.games = [&](int) { return &list; };
            panel.pill = [&](int) { return std::to_string(list.size()) + " títulos"; };
            panel.empty = [](int) -> std::pair<std::string, std::string> {
                return {"Nenhum jogo encontrado", "Mude um filtro ou escolha Limpar filtros."};
            };
            const StorePick pick = storePanel(panel, filterSel, artwork);
            wantSig.clear();
            const int choice = pick.game ? 7 : pick.row;
            if (pick.game) openId = pick.game->id;
            if (choice == 0) {
                std::vector<std::string> cyc;
                cyc.push_back(std::string());
                for (const std::string& gname : sfm::store::genreList(g_storeListGames)) cyc.push_back(gname);
                const auto it = std::find(cyc.begin(), cyc.end(), g_storeGenre);
                g_storeGenre = cyc[(it - cyc.begin() + 1) % cyc.size()];
            } else if (choice == 1) {
                std::vector<std::string> fmts;
                for (const auto& g : g_storeListGames)
                    if (!g.imageFormat.empty() &&
                        std::find(fmts.begin(), fmts.end(), g.imageFormat) == fmts.end())
                        fmts.push_back(g.imageFormat);
                std::sort(fmts.begin(), fmts.end());
                std::vector<std::string> cyc;
                cyc.push_back(std::string());
                for (const std::string& f : fmts) cyc.push_back(f);
                const auto it = std::find(cyc.begin(), cyc.end(), g_storeFormat);
                g_storeFormat = cyc[(it - cyc.begin() + 1) % cyc.size()];
            } else if (choice == 2) {
                static const char* kLangs[] = {"", "Inglês", "Espanhol", "Português", "Francês",
                                               "Alemão", "Italiano", "Russo", "Chinês", "Japonês"};
                int li = 0;
                for (int i = 0; i < 10; ++i)
                    if (g_storeLanguage == kLangs[i]) { li = i; break; }
                g_storeLanguage = kLangs[(li + 1) % 10];
            } else if (choice == 3) {
                static const int kYears[] = {0, 2015, 2018, 2020, 2022, 2024};
                int yi = 0;
                for (int i = 0; i < 6; ++i)
                    if (g_storeYearMin == kYears[i]) { yi = i; break; }
                g_storeYearMin = kYears[(yi + 1) % 6];
            } else if (choice == 4) {
                static const uint64_t kSizes[] = {0, 500000000ull, 1000000000ull,
                                                  3000000000ull, 8000000000ull};
                int si = 0;
                for (int i = 0; i < 5; ++i)
                    if (g_storeSizeMax == kSizes[i]) { si = i; break; }
                g_storeSizeMax = kSizes[(si + 1) % 5];
            } else if (choice == 5) g_storeSortIdx = (g_storeSortIdx + 1) % kStoreSortCount;
            else if (choice == 6) {
                g_storeSearch.clear(); g_storeGenre.clear(); g_storeFormat.clear(); g_storeLanguage.clear();
                g_storeYearMin = 0; g_storeSizeMax = 0; sel = 0; view = View::Grid;
            }
            else if (choice < 0 && g_quit) return;
            else view = View::Grid;
            lastDrawn.clear(); // filtros desenharam a própria tela
            continue;
        }

        // ---- imagens da tela: pedidas uma vez por página, na ordem de leitura
        const std::string screen = std::to_string(int(view)) + ":" + cachedQuerySig + ":" +
                                   std::to_string(view == View::Grid ? first : sel);
        if (screen != wantSig) {
            wantSig = screen;
            std::vector<StoreArtwork::Want> wants;
            auto need = [&](StoreArtwork::Want image) {
                if (!image.url.empty() && !image.key.empty() && !storeCell(image.key, image.w, image.h))
                    wants.push_back(std::move(image));
            };
            if (view == View::Detail) {
                const auto key = storeCoverKey(detailFull);
                need({key, detailFull.cover, storeCoverPath(key), detailFull.topicId, Shelf::detailWidth, Shelf::detailHeight});
                for (size_t i = 0; i < detailFull.screenshots.size() && i < 3; ++i) {
                    const auto& url = detailFull.screenshots[i];
                    const auto path = storeCachedImage(url, "shot" + std::to_string(i), "screenshots");
                    need({path, url, path, "", Shelf::shotWidth, Shelf::shotHeight});
                }
            } else for (int i = first; i < first + perPage && i < int(list.size()); ++i) {
                const auto key = storeCoverKey(*list[size_t(i)]);
                need({key, list[size_t(i)]->cover, storeCoverPath(key), list[size_t(i)]->topicId, Shelf::artWidth, Shelf::artHeight});
            }
            artwork.want(std::move(wants));
        }
        // ---- desenho (cache por assinatura, como nas outras telas)
        static bool loadingArt = false; // há capa a caminho: anima o indicador
        const u64 frame = progressNowMs() / 150;
        const std::string sig = screen + ":" + std::to_string(sel) + ":" + std::to_string(artVersion) + ":" + std::to_string(detailScroll) +
                                (loadingArt ? ":" + std::to_string(frame) : std::string());
        if (sig == lastDrawn) { svcSleepThread(10000000LL); continue; }
        lastDrawn = sig;
        const bool pageChanged = drawnScreen != screen;
        drawnScreen = screen;
        loadingArt = false;

        if (view == View::Grid) {
            std::string sub = sfm::i18n::tr(onlyFavorites ? "Favoritos" : sfm::store::storeCategoryName(g_storeCategory)) +
                              ": " + sfm::i18n::trExact(std::to_string(list.size()) + " de " + std::to_string(g_storeCatCounts[0]));
            if (!list.empty())
                sub += " · " + sfm::i18n::trExact("Página " + std::to_string(sel / perPage + 1) + "/" +
                       std::to_string((int(list.size()) + perPage - 1) / perPage)) + " · " +
                       sfm::i18n::trExact(kStoreSorts[g_storeSortIdx].label);
            if (!g_storeSearch.empty()) sub += " · " + sfm::i18n::trExact("busca") + ": " + g_storeSearch;
            if (!g_storeGenre.empty()) sub += " · " + g_storeGenre;
            if (!g_storeFormat.empty()) sub += " · " + g_storeFormat;
            if (!g_storeLanguage.empty()) sub += " · " + g_storeLanguage;
            if (g_storeYearMin > 0) sub += " · ≥ " + std::to_string(g_storeYearMin);
            if (g_storeSizeMax > 0) sub += " · ≤ " + fmtSizeShort(g_storeSizeMax);
            const char* title = g_storeSearch.empty() ? "Loja  /  Catálogo" : "Loja  /  Busca";
            if (list.empty()) {
                StateView empty;
                empty.kind = StateKind::Empty;
                empty.header = title;
                empty.place = sub;
                const bool noFavorites = onlyFavorites && g_storeFavs.empty();
                empty.icon = noFavorites ? Icon::Star : Icon::Store;
                empty.title = noFavorites ? "Nenhum favorito ainda" : "Nenhum jogo encontrado";
                empty.text = noFavorites ? "Abra um jogo e aperte X para guardar aqui." : g_storeSearch.empty() ? "Nenhum título combina com esses filtros. Aperte + para ajustar."
                                                   : "Nenhum título combina com a busca. Aperte X para buscar de novo ou + para rever os filtros.";
                drawStateScreen(empty);
            } else {
                drawScreenHeader(title, sub);
                for (int i = 0; i < perPage && first + i < int(list.size()); ++i) {
                    const sfm::store::StoreGame& g = *list[size_t(first + i)];
                    const int x = kGridX0 + (i % kGridCols) * (kCellW + kGridGap);
                    const int y = kGridY0 + (i / kGridCols) * (kCellH + kGridGap);
                    const bool focus = first + i == sel;
                    if (focus) fillRound(x - 3, y - 3, kCellW + 6, kCellH + 6, 21, C_ACC);
                    fillRound(x, y, kCellW, kCellH, 18, focus ? mix(C_PANEL, C_ACC, 40) : C_PANEL);
                    // Capa inteira à esquerda, dados à direita.
                    constexpr int aw = Shelf::artWidth, ah = Shelf::artHeight;
                    const int ax = x + 6, ay = y + 6;
                    if (drawStoreCover(artwork, g, ax, ay, aw, ah, frame)) loadingArt = true;
                    const int tx = ax + aw + 14, tw = x + kCellW - 12 - tx;
                    const auto lines = wrapMeasured(g.title, tw, [](const std::string& v) { return textWidth(fS, v); });
                    for (size_t l = 0; l < lines.size() && l < 3; ++l)
                        drawText(fS, l == 2 && lines.size() > 3 ? lines[l] + "…" : lines[l], tx, y + 10 + int(l) * 26, C_TXT, tw, 0, false);
                    drawText(fXS, g.genre, tx, y + 94, C_READ, tw);
                    int fx = tx;
                    if (!g.imageFormat.empty()) { // formato em selo, tamanho ao lado
                        const int chip = textWidth(fXS, g.imageFormat) + 16;
                        fillRound(fx, y + 116, chip, 24, 7, mix(C_PANEL, C_ACC, 60));
                        drawText(fXS, g.imageFormat, fx + 8, y + 117, C_ACC, 0, 0, false);
                        fx += chip + 10;
                    }
                    drawText(fXS, g.size, fx, y + 117, C_TXT, x + kCellW - 12 - fx, 0, false);
                    drawText(fXS, g.year, tx, y + 143, C_READ, tw - 24);
                    if (storeIsFav(g.id)) drawStar(x + kCellW - 22, y + kCellH - 20, 11, iconColor(Icon::Star));
                }
            }
            if (list.empty()) drawScreenFooter({{"X", "Buscar"}, {"+", "Filtros"}, {"B", "Voltar"}}, false);
            else drawScreenFooter({{"A", "Abrir"}, {"X", "Buscar"}, {"Y", "Ordenar"}, {"L/R", "Página"},
                                   {"+", "Filtros"}, {"B", "Voltar"}}, false);
        } else if (view == View::Detail && haveDetail) {
            drawScreenHeader("Loja  /  Detalhes", detailFull.title);
            const int covW = Shelf::detailWidth, covH = Shelf::detailHeight;
            if (drawStoreCover(artwork, detailFull, 36, 112, covW, covH, frame)) loadingArt = true;
            // Ação principal e situação, embaixo da capa.
            const int by = 112 + covH + 14;
            fillRound(36, by, covW, 50, 15, C_ACC);
            drawText(fS, "Baixar torrente", 36 + covW / 2, by + 13, C_BG, covW - 20, 2);
            const auto state = sfm::store::updateStatus(g_storeRegistry, detailFull.id, detailFull);
            using sfm::store::UpdateStatus;
            const Col stateTone = state == UpdateStatus::UpToDate ? C_GRN : state == UpdateStatus::UpdateAvailable ? C_YEL : C_READ;
            fillRound(36, by + 60, covW, 36, 12, C_PANEL);
            fillCircle(58, by + 78, 6, stateTone);
            drawText(fXS, state == UpdateStatus::UpToDate ? "ATUALIZADO" : state == UpdateStatus::UpdateAvailable ? "ATUALIZAR"
                         : state == UpdateStatus::NoVersion ? "SEM VERSÃO" : "Não instalado", 74, by + 68, C_TXT, covW - 50);
            // Dados à direita, em blocos; o conteúdo rola com cima e baixo.
            const int px = 36 + covW + 20, pw = W - 36 - px, tx = px + 28, tw = pw - 56;
            fillRound(px, 112, pw, 508, 22, C_PANEL);
            setClip(px, 120, pw, 492);
            int y = 130 - detailScroll;
            const auto measureL = [](const std::string& v) { return textWidth(fL, v); };
            const auto measureS = [](const std::string& v) { return textWidth(fS, v); };
            for (const auto& line : wrapMeasured(detailFull.title, tw - 40, measureL)) {
                drawText(fL, line, tx, y, C_TXT, 0, 0, false);
                y += 42;
            }
            if (storeIsFav(detailFull.id)) drawStar(px + pw - 40, 148 - detailScroll, 15, iconColor(Icon::Star));
            y += 6;
            // Selos: categoria, formato e cada gênero.
            int chipX = tx;
            auto chip = [&](const std::string& text, Col tone) {
                const int width = textWidth(fXS, text) + 24;
                if (text.empty() || width > tw) return;
                if (chipX + width > tx + tw) { chipX = tx; y += 38; }
                fillRound(chipX, y, width, 30, 9, mix(C_PANEL, tone, 62));
                drawText(fXS, text, chipX + 12, y + 5, C_TXT, 0, 0, false);
                chipX += width + 10;
            };
            chip(sfm::i18n::tr(sfm::store::storeCategoryName(sfm::store::classifyGame(detailFull.title, detailFull.genre, detailFull.imageFormat))), C_GRN);
            chip(detailFull.imageFormat, C_ACC);
            for (size_t at = 0; at < detailFull.genre.size();) {
                size_t end = detailFull.genre.find(',', at);
                if (end == std::string::npos) end = detailFull.genre.size();
                while (at < end && detailFull.genre[at] == ' ') ++at;
                chip(detailFull.genre.substr(at, end - at), C_READ);
                at = end + 1;
            }
            y += 46;
            // Ficha em duas colunas; campo vazio ou desconhecido não aparece.
            std::vector<std::pair<std::string, std::string>> facts;
            auto fact = [&](const char* name, const std::string& value) {
                if (!value.empty() && value != "-" && value != "N/A" && value != "Unknown") facts.emplace_back(name, value);
            };
            fact("Tamanho", detailFull.size);
            fact("Ano", detailFull.year);
            fact("Desenvolvedora", detailFull.developer);
            fact("Publisher", detailFull.publisher);
            fact("Multijogador", detailFull.multiplayer);
            fact("Desempenho", detailFull.performance);
            fact("Idiomas", detailFull.interfaceLang.empty() ? detailFull.languages : detailFull.interfaceLang);
            if (!facts.empty()) {
                const int colW = (tw - 40 - 24) / 2, boxH = int(facts.size() + 1) / 2 * 54 + 16;
                fillRound(tx, y, tw, boxH, 14, C_PAN2);
                for (size_t i = 0; i < facts.size(); ++i) {
                    const int fx = tx + 20 + int(i % 2) * (colW + 24), fy = y + 12 + int(i / 2) * 54;
                    const int width = i + 1 == facts.size() && i % 2 == 0 ? tw - 40 : colW; // o último ocupa a linha
                    drawText(fXS, facts[i].first, fx, fy, C_READ, width);
                    drawText(fS, facts[i].second, fx, fy + 21, C_TXT, width, 0, false);
                }
                y += boxH + 20;
            }
            bool shots = false;
            for (size_t i = 0; i < detailFull.screenshots.size() && i < 3; ++i) {
                const auto path = storeCachedImage(detailFull.screenshots[i], "shot" + std::to_string(i), "screenshots");
                const CoverCell* shot = storeCell(path, Shelf::shotWidth, Shelf::shotHeight);
                if (!shot && artwork.missing(path)) continue;
                if (!shots) { drawPaneHeading("Capturas de tela", tx, y); y += 36; }
                shots = true;
                const int sx = tx + int(i) * (Shelf::shotWidth + 16);
                if (shot) blitRgba(sx, y, Shelf::shotWidth, Shelf::shotHeight, Shelf::shotWidth * 4, shot->rgba.data());
                else {
                    fillRound(sx, y, Shelf::shotWidth, Shelf::shotHeight, 12, C_PAN2);
                    drawSpinner(sx + Shelf::shotWidth / 2, y + Shelf::shotHeight / 2, 16, frame, C_ACC);
                    loadingArt = true;
                }
            }
            if (shots) y += Shelf::shotHeight + 20;
            if (!detailFull.description.empty()) {
                drawPaneHeading("Descrição", tx, y);
                y += 34;
                for (const auto& line : wrapMeasured(detailFull.description, tw, measureS)) {
                    if (y > 90 && y < 620) drawText(fS, line, tx, y, C_READ, 0, 0, false);
                    y += 27;
                }
                y += 16;
            }
            if (!detailFull.titles.empty()) {
                drawPaneHeading("Conteúdo do pacote", tx, y);
                y += 34;
                for (const auto& title : detailFull.titles) {
                    drawText(fXS, title.titleId + (title.version.empty() ? "" : "  ·  v" + title.version), tx, y, C_READ, tw, 0, false);
                    y += 25;
                }
                y += 12;
            }
            resetClip();
            detailMax = std::max(0, y + detailScroll - 612);
            if (detailScroll > detailMax) lastDrawn.clear(); // o conteúdo encolheu
            if (detailMax) { // posição na página
                const int track = 460, thumb = std::max(40, track * 492 / (492 + detailMax));
                fillRound(px + pw - 12, 136, 5, track, 2, C_PAN2);
                fillRound(px + pw - 12, 136 + (track - thumb) * detailScroll / detailMax, 5, thumb, 2, C_ACC);
            }
            drawScreenFooter({{"A", sfm::i18n::tr("Baixar torrente")}, {"X", sfm::i18n::tr("Favoritar")},
                              {"Y", sfm::i18n::tr("Marcar instalado")}, {"B", "Voltar"}}, false);
        }
        present();
        if (pageChanged && view == View::Grid) sfm_diag::write("LOJA", "etapa=pagina ms=" +
            std::to_string(progressNowMs()-pageStart) + " inicio=" + std::to_string(first));
    }
}

// "Jogos instalados" no estilo da Loja: linhas com nome e versão, prévia com
// capa quando o título casa com o catálogo, cartões com os dados organizados
// e desinstalação completa ou granular (tudo, uma DLC, a atualização) — cada
// uma com confirmação mostrando o que será removido. Erro vira tela de aviso;
// o app continua aberto.
static void installedGamesMenu() {
    nav::MenuScope level(g_menuStack, "Jogos instalados");
    while (!g_quit && !g_session.menuPending) {
        showBusy({"Jogos instalados", "Lendo os jogos do console...", ""});
        std::map<std::uint64_t, sfm::games::InstalledGame> installed;
        std::string error;
        if (!sfm::games::listInstalledGames(installed, error)) { message("Jogos instalados", wrapText(error, 52)); return; }
        std::vector<const sfm::games::InstalledGame*> games;
        for (const auto& item : installed) games.push_back(&item.second);
        auto shown = [](const sfm::games::InstalledGame& g) {
            return g.name.empty() ? sfm::games::formatTitleId(g.appId) : g.name;
        };
        std::sort(games.begin(), games.end(), [&](auto* a, auto* b) { return lower(shown(*a)) < lower(shown(*b)); });
        if (games.empty()) {
            resultScreen(StateKind::Empty, "Nenhum jogo instalado",
                "Instale um jogo (cartão, Drive, celular, link ou HD) e ele aparece aqui, igual à Loja.", {{"B", "Voltar"}});
            return;
        }
        // Capa igual à Loja quando o título casa com o catálogo (jogos
        // instalados pelo SFM levam o nome do catálogo); sem casamento, ícone
        // e cartões com os dados.
        StoreArtwork artwork;
        std::map<int, std::vector<const sfm::store::StoreGame*>> coverCache;
        std::map<std::uint64_t, sfm::games::GamePlacement> placementCache;
        std::set<std::uint64_t> placementTried;
        auto placementFor = [&](std::uint64_t appId) -> const sfm::games::GamePlacement* {
            if (placementTried.count(appId)) {
                const auto hit = placementCache.find(appId);
                return hit == placementCache.end() ? nullptr : &hit->second;
            }
            placementTried.insert(appId);
            sfm::games::GamePlacement where;
            std::string perr;
            if (!sfm::games::gamePlacement(appId, where, perr)) return nullptr;
            return &(placementCache[appId] = std::move(where));
        };
        StorePanel panel;
        panel.title = "Jogos instalados";
        panel.subtitle = "Ver, desinstalar, mover e salvar progresso";
        panel.gamesTitle = "Do catálogo";
        for (auto* g : games) {
            std::string data = "Jogo " + titleVersionText(g->baseVersion);
            data += g->hasUpdate ? " · atualização " + titleVersionText(g->updateVersion) : " · sem atualização";
            if (!g->dlcs.empty()) data += " · " + std::to_string(g->dlcs.size()) + " DLCs";
            panel.rows.push_back({Icon::Game, sfm::i18n::literal(shown(*g)), data, ""});
        }
        panel.games = [&](int row) -> const std::vector<const sfm::store::StoreGame*>* {
            const auto known = coverCache.find(row);
            if (known != coverCache.end()) return known->second.empty() ? nullptr : &known->second;
            std::vector<const sfm::store::StoreGame*> found;
            const std::string want = lower(shown(*games[size_t(row)]));
            for (const auto& candidate : g_storeListGames)
                if (lower(candidate.title) == want) { found.push_back(&candidate); break; }
            if (!found.empty()) storeWantCovers(artwork, found, Shelf::previewWidth, Shelf::previewHeight);
            coverCache[row] = std::move(found);
            return coverCache[row].empty() ? nullptr : &coverCache[row];
        };
        panel.cards = [&](int row) -> std::vector<Tile> {
            const auto& game = *games[size_t(row)];
            std::vector<Tile> cards = {
                {Icon::Game, shown(game), "Jogo " + titleVersionText(game.baseVersion) +
                    (game.hasUpdate ? " · atualização " + titleVersionText(game.updateVersion) : " · sem atualização"), ""},
                {Icon::Text, "ID " + sfm::games::formatTitleId(game.appId), "Registro no console.", ""},
                {Icon::Archive, std::to_string(game.dlcs.size()) + (game.dlcs.size() == 1 ? " DLC instalada" : " DLCs instaladas"),
                 game.dlcs.empty() ? "Sem DLCs: desinstale o jogo inteiro ou só a atualização."
                                   : "Cada DLC pode ser desinstalada separadamente.", ""},
            };
            if (const auto* where = placementFor(game.appId))
                cards.push_back({Icon::Drive, "No cartão: " + fmtSize(where->sizeSd) + " · na memória: " + fmtSize(where->sizeConsole),
                                 "Onde os arquivos estão agora.", ""});
            else
                cards.push_back({Icon::Drive, "Tamanho indisponível", "O console não informou o tamanho.", ""});
            return cards;
        };
        int sel = 0;
        const StorePick pick = storePanel(panel, sel, artwork);
        if (pick.row < 0) return; // B: volta ao Início
        level.selection(pick.row);
        const auto& game = *games[size_t(pick.row)];
        const std::string name = shown(game);
        showBusy({"Jogos instalados", "Calculando o tamanho...", name});
        sfm::games::GamePlacement where;
        std::string perr;
        const bool known = sfm::games::gamePlacement(game.appId, where, perr);
        std::string text = name + "\nID " + sfm::games::formatTitleId(game.appId) + " · jogo " + titleVersionText(game.baseVersion);
        if (game.hasUpdate) text += " · atualização " + titleVersionText(game.updateVersion);
        text += "\nDLCs instaladas: " + std::to_string(game.dlcs.size());
        if (known) {
            text += "\nNo cartão: " + (where.partsSd ? fmtSize(where.sizeSd) : std::string("nada"));
            text += "\nNa memória do console: " + (where.partsConsole ? fmtSize(where.sizeConsole) : std::string("nada"));
        } else {
            text += "\nTamanho indisponível: " + perr;
        }
        std::vector<std::string> actions = {"Voltar", "Desinstalar tudo", "Desinstalar uma DLC",
                                            "Desinstalar atualização", "Backup e restauração dos saves"};
        const bool canToSd = known && where.partsConsole, canToConsole = known && where.partsSd;
        if (canToSd) actions.push_back("Mover para o cartão microSD");
        if (canToConsole) actions.push_back("Mover para a memória do console");
        const int action = modal("Jogo instalado", wrapText(text, 52), actions, 0);
        if (action == 1) { // Desinstalar tudo: jogo + atualização + todas as DLCs.
            const std::string removes = std::string("o jogo") + (game.hasUpdate ? " e a atualização" : "") +
                (game.dlcs.empty() ? std::string() : " e todas as " + std::to_string(game.dlcs.size()) + " DLCs");
            if (modal("Desinstalar tudo", wrapText("Desinstalar \"" + name + "\"? Remove " + removes +
                      ". Os saves não são apagados — faça backup por segurança.", 52),
                      {"Cancelar", "Desinstalar"}, 0) == 1) {
                showBusy({"Desinstalar jogo", name, ""});
                const bool ok = sfm::games::uninstallGame(game.appId, perr);
                sfm_diag::write("DESINSTALAR_JOGO", "parte=tudo resultado=" + std::string(ok ? "ok" : "erro"));
                refreshSpace();
                message(ok ? "Jogo desinstalado" : "Desinstalar jogo",
                        wrapText(ok ? "\"" + name + "\" foi desinstalado." : perr, 52));
            }
        } else if (action == 2) { // Desinstalar uma DLC específica.
            if (game.dlcs.empty()) {
                message("Desinstalar uma DLC", "\"" + name + "\" não tem DLCs instaladas.");
            } else {
                std::vector<std::string> dlcOptions = {"Voltar"};
                for (const std::uint64_t id : game.dlcs) dlcOptions.push_back("DLC " + sfm::games::formatTitleId(id));
                const int dlc = modal("Desinstalar uma DLC", wrapText("Qual DLC desinstalar de \"" + name + "\"?", 52),
                                      dlcOptions, 0);
                if (dlc > 0 && dlc < int(dlcOptions.size())) {
                    std::uint64_t id = 0;
                    int index = dlc - 1;
                    for (const std::uint64_t candidate : game.dlcs)
                        if (index-- == 0) { id = candidate; break; }
                    if (modal("Desinstalar DLC", wrapText("Desinstalar a DLC " + sfm::games::formatTitleId(id) +
                              " de \"" + name + "\"? O jogo, a atualização e as outras DLCs continuam instalados.", 52),
                              {"Cancelar", "Desinstalar"}, 0) == 1) {
                        showBusy({"Desinstalar DLC", name, ""});
                        const bool ok = sfm::games::uninstallDlc(game.appId, id, perr);
                        sfm_diag::write("DESINSTALAR_JOGO", "parte=dlc id=" + sfm::games::formatTitleId(id) +
                                                            " resultado=" + std::string(ok ? "ok" : "erro"));
                        refreshSpace();
                        message(ok ? "DLC desinstalada" : "Desinstalar DLC",
                                wrapText(ok ? "A DLC " + sfm::games::formatTitleId(id) + " de \"" + name + "\" foi desinstalada." : perr, 52));
                    }
                }
            }
        } else if (action == 3) { // Desinstalar a atualização específica.
            if (!game.hasUpdate) {
                message("Desinstalar atualização", "\"" + name + "\" não tem atualização instalada.");
            } else if (modal("Desinstalar atualização", wrapText("Desinstalar a atualização " + titleVersionText(game.updateVersion) +
                      " de \"" + name + "\"? O jogo base e as DLCs continuam instalados.", 52),
                      {"Cancelar", "Desinstalar"}, 0) == 1) {
                showBusy({"Desinstalar atualização", name, ""});
                const bool ok = sfm::games::uninstallUpdate(game.appId, perr);
                sfm_diag::write("DESINSTALAR_JOGO", "parte=atualizacao resultado=" + std::string(ok ? "ok" : "erro"));
                refreshSpace();
                message(ok ? "Atualização desinstalada" : "Desinstalar atualização",
                        wrapText(ok ? "A atualização " + titleVersionText(game.updateVersion) + " de \"" + name + "\" foi desinstalada." : perr, 52));
            }
        } else if (action == 4) savesForGame(game.appId, name);
        else if (action >= 5) {
            const bool toSd = actions[size_t(action)] == "Mover para o cartão microSD";
            moveInstalledGame(game, name, toSd, where);
        }
    }
}

static void homeScreen() {
    if (g_startupBusy) return;
    static int selected = 0;
    g_hint.clear();
    for (;;) {
        // Badges de conta (estilo DashboardTile.setBadge do TorrentShopNX):
        // fila de transferências em "Meus arquivos", clientes FTP ligados e a
        // contagem do catálogo na Loja de jogos.
        const std::vector<Tile> tiles = {
            {Icon::Folder, "Meus arquivos", "Navegar, copiar, mover e apagar.",
             g_transferQueue.empty() ? std::string() : std::to_string(g_transferQueue.size())},
            {Icon::Add, "Adicionar arquivos", "Do celular, Drive, link ou torrente."},
            {Icon::Store, "Loja de jogos", "Catálogo para baixar e instalar no cartão.",
             storeBadgeCount()},
            {Icon::Install, "Instalar jogos", "Do cartão, Drive, celular, link ou HD."},
            {Icon::Installed, "Jogos instalados", "Ver, desinstalar, mover e salvar progresso."},
            {Icon::Drive, "Google Drive", gd::isLoggedIn() ? "Conectado. Abrir seus arquivos." : "Conectar sua conta."},
            {Icon::Wifi, "Computador (FTP)", wifi::running() ? "Ligado. Ver o endereço." : "Transferir pela rede Wi-Fi.",
             wifi::running() ? std::to_string(wifi::activeClients()) : std::string()},
            {Icon::Clean, "Liberar espaço", "Achar o que ocupa o cartão."},
            {Icon::Settings, "Configurações", "Tema, idioma, atualizações e mais."}};
        // 9 cartões em 3 colunas (layout wide: ícone à esquerda, texto à
        // direita). O Sair fica no rodapé, junto do cafezinho e da Ajuda.
        int backKey = 0; // 1 = B, 2 = −, 3 = Sair (ver tileScreen)
        const int choice = tileScreen("Switch File Manager", "O que você quer fazer?", tiles, 3, 60, 118, 360, 164, 14,
                                      selected, {{"A", "Abrir"}, {"+", "Menu"}}, true, true,
                                      &backKey);
        if (g_quit) return;
        if (choice < 0) {
            if (backKey == 3) {
                // Fecha na hora, sem pergunta (o laço principal faz a saída
                // limpa: wake lock, biblioteca, índice, rede e diagnóstico).
                sfm_diag::write("APP", "acao=sair origem=tela-inicial-rodape");
                home_led::pulse(); // pulsa durante o fechamento; main() apaga
                g_quit = true;
                return;
            }
            if (g_session.menuPending) {
                // '+' abriu o menu principal: fechá-lo (B) volta para o Início,
                // não cai na lista de arquivos. Antes o menu era aberto pelo
                // laço principal e o retorno passava por baixo do Início.
                g_session.menuPending = false;
                g_session.homeTarget = false;
                globalMenu();
                continue;
            }
            // Piso da navegação: B na tela Início não sai dela (consome o
            // botão e redesenha o Início). Antes o B "desempilhava" para a
            // lista de arquivos.
            if (backKey == 1) continue;
            return; // − : mantém o retorno à tela de arquivos
        }
        if (choice == 0) return; // "Meus arquivos" desce para a lista de arquivos
        const bool busy = g_progressVisible || g_operationDepth > 0;
        if (choice == 1) { if (addFilesWizard()) return; } // Drive liberado: mostra o painel
        else if (choice == 2) storeScreen();
        else if (choice == 3) {
            if (busy) message("Operação em andamento", "Termine a operação atual antes de instalar um jogo.");
            else installMenu();
        } else if (choice == 4) installedGamesMenu();
        else if (choice == 5) {
            if (busy) message("Operação em andamento", "O Drive fica disponível quando a operação atual terminar.");
            else cloudMenu();
        } else if (choice == 6) wifiMenu();
        else if (choice == 7) { if (freeSpaceMenu()) return; }
        else if (choice == 8) settingsMenu();
        if (g_session.menuPending && g_session.homeTarget) g_session.menuPending = g_session.homeTarget = false;
        if (g_session.menuPending) return;
    }
}


static void globalMenu() {
    g_session.menuPending = false;
    g_hint.clear();
    nav::MenuScope level(g_menuStack, "Menu principal");
    const std::vector<std::string> sections(nav::sections.begin(), nav::sections.end());
    while (!g_quit) {
        // Uma linha de situação no topo: o que está acontecendo em segundo plano.
        std::vector<gd::downloads::Job> jobs;
        unsigned invalid = 0;
        const bool known = !gd::preparation::running() && sfm::paths::storageReady && gd::pendingDownloads(jobs, invalid);
        std::string status = "Fila: " + std::to_string(g_transferQueue.size()) +
                             "  ·  Drive: " + (known ? std::to_string(jobs.size()) + " download(s)" : std::string("—")) +
                             "  ·  FTP: " + (wifi::running() ? std::string("ligado") : std::string("desligado"));
        int choice = modal("Menu — v" SFM_VERSION, status, sections, level.selection());
        if (g_session.menuPending && g_session.homeTarget) return;
        if (g_session.menuPending) {
            g_session.menuPending = false;
            level.selection(0);
            continue;
        }
        if (choice < 0)
            return;
        level.selection(choice);
        sfm_diag::write("MENU", sections[choice]);
        if (choice == 0)
            transferQueueMenu();
        else if (choice == 1)
            downloadsMenu();
        else if (choice == 2)
            favMenu();
        else if (choice == 3)
            selectionMenu();
        else if (choice == 4)
            settingsMenu();
        else if (choice == 5)
            aboutScreen();
        else if (choice == 6)
            requestExit();
        if (g_session.menuPending && g_session.homeTarget) return;
        if (g_session.menuPending) {
            g_session.menuPending = false;
            level.selection(0);
        }
    }
}
// ---------------------------------------------------------------- tela única: copiar e colar
static void clipCopy(bool move) {
    Pane& source = panes[active];
    const auto chosen = selection(source);
    if (chosen.empty()) return;
    if (move && source.drive) {
        message("Movimentação protegida", "Mover a partir do Google Drive está temporariamente bloqueado.\nUse Copiar e confira os arquivos antes de excluir a origem.");
        return;
    }
    // A origem fica guardada no próprio g_clip (mesma pasta, mesma lista, só os
    // itens escolhidos marcados). Recarregar qualquer painel não muda o que será colado.
    g_clip.source = source;
    g_clip.source.marks.clear();
    for (const auto& e : chosen) g_clip.source.marks.insert(e.key);
    g_clip.source.contextFocused = true;
    g_clip.active = true;
    g_clip.move = move;
    g_clip.count = chosen.size();
    g_clip.label = chosen.size() == 1 ? chosen[0].name : std::to_string(chosen.size()) + " " + sfm::i18n::trExact("itens");
    source.marks.clear();
    source.contextFocused = false;
    g_hint.clear();  // a faixa verde já diz o que fazer
}

static void clipPaste() {
    if (!g_clip.active) return;
    if (selection(g_clip.source).size() != g_clip.count) {  // nunca colar outra coisa
        g_clip = Clipboard();
        message("Colar", "Não foi possível conferir os itens guardados. Nada foi copiado; escolha Copiar de novo.");
        return;
    }
    const int destination = active, source = 1 - active;
    panes[source] = g_clip.source;
    g_viewPane = destination;  // a tela continua mostrando o destino durante a cópia
    active = source;
    doCopyMove(g_clip.move);
    active = destination;
    g_viewPane = -1;
    // Recusado antes de começar (mesma pasta, arquivo grande, Drive): o que foi copiado continua guardado.
    if (g_copyMoveStarted) g_clip = Clipboard();
    panes[source].marks.clear();
}

// Menu X único: ações do item/seleção (quando há foco ou marcas) seguidas
// das ações da pasta, sempre presentes. Sem modo oculto: Nova pasta, Ordenar,
// Atualizar e Selecionar tudo não somem depois de mover o cursor.
static void actionsMenu() {
    const int originalActive=active;
    Pane& pane = panes[active];
    auto selected = selection(pane);
    bool allZip = !selected.empty();
    for (const auto& item : selected)
        if (item.dir || !endsWithZip(item.name)) { allZip = false; break; }
    sfm::ui::actions::Context state;
    state.focused = pane.contextFocused;
    state.selected = (state.focused || !pane.marks.empty()) ? selected.size() : 0;
    state.marked = pane.marks.size();
    state.allZip = allZip;
    state.cloud = pane.drive;
    state.allGames = !selected.empty();
    for (const auto& item : selected)
        if (item.dir || !sfm::games::isInstallable(item.name)) { state.allGames = false; break; }
    auto commands = sfm::ui::actions::contextualCommands(state);
    using Cmd=sfm::ui::actions::Command;
    // Selecionar tudo vive nas ações da pasta; Desmarcar tudo fica junto da
    // seleção, sempre na mesma posição (antes de Excluir, que é o último).
    commands.erase(std::remove(commands.begin(),commands.end(),Cmd::SelectAll),commands.end());
    if(state.marked && std::find(commands.begin(),commands.end(),Cmd::ClearAll)==commands.end())
        commands.insert(commands.end()-1, Cmd::ClearAll);

    const std::string originalPath = pane.path;
    const auto originalMarks = pane.marks;
    const int originalCursor = pane.cur;
    const std::string originalKey=pane.items.empty()?"":pane.items[pane.cur].key;
    const bool selectedMenu = state.selected > 0;
    std::vector<std::string> labels;
    // Propriedades entra antes de Desmarcar/Excluir, sem empurrar as ações
    // frequentes (Copiar/Mover/Renomear) para baixo.
    const size_t propsChoice = selectedMenu ? commands.size() - (state.marked ? 2 : 1) : 0;
    for (size_t i = 0; i < commands.size(); ++i) {
        if (selectedMenu && i == propsChoice)
            labels.push_back("Propriedades do item / itens marcados");
        labels.push_back(commands[i] == Cmd::ExtractZip && state.selected > 1 ? "Extrair ZIPs"
            : commands[i] == Cmd::InstallGame && state.selected > 1 ? "Instalar jogos"
            : contextualLabel(commands[i]));
    }
    const size_t folderBase = labels.size();
    labels.insert(labels.end(), {"Nova pasta", "Ordenar e buscar", "Propriedades da pasta atual",
        "Ver o que ocupa espaço", "Atualizar lista e tamanhos"});
    if(!pane.items.empty()) labels.push_back("Selecionar tudo");
    const int indexChoice=g_index.configured()?int(labels.size()):-1;
    if(indexChoice>=0)labels.push_back("Estado do índice: pausar / retomar");
    const std::string where = friendlyPath(pane, 760, fS);
    const std::string subtitle = sfm::i18n::literal(selectedMenu
        ? sfm::i18n::trExact(std::to_string(state.selected) + " item(ns) selecionado(s)") + " · " + where
        : where);
    // Tela única com algo copiado: Colar aqui vem primeiro.
    const bool pasteMenu = g_singlePane && g_clip.active;
    if (pasteMenu)
        labels.insert(labels.begin(), {sfm::i18n::literal(sfm::i18n::trExact("Colar aqui:") + " " + g_clip.label),
                                       "Desistir de copiar ou mover"});
    int choice = modal("Ações", subtitle, labels);
    if (choice < 0) return;
    if (pasteMenu) {
        if (choice == 0) { clipPaste(); return; }
        if (choice == 1) { g_clip = Clipboard(); panes[1 - active].marks.clear(); g_hint = "Nada será copiado nem movido."; return; }
        choice -= 2;
        labels.erase(labels.begin(), labels.begin() + 2);
    }
    if(active!=originalActive || pane.path!=originalPath || pane.drive!=state.cloud)return;
    if(choice==indexChoice){int action=modal("Índice do microSD","Itens conferidos: "+std::to_string(g_index.discovered())+"\nTempo decorrido: "+std::to_string(g_index.elapsed())+"s\n"+(g_index.pending()?"Atualização em andamento":g_index.error()?"Conferência incompleta; tamanhos podem estar desatualizados. Detalhes no log.":"Reconciliação terminada"),{"Pausar","Continuar / tentar novamente","Reconferir todo o microSD"});if(action==0)g_index.pause();if(action==1)g_index.resume();if(action==2)g_index.start();return;}
    if(size_t(choice)>=folderBase){
        const size_t folderChoice = size_t(choice) - folderBase;
        if(folderChoice==0)doMkdir();
        else if(folderChoice==1)sortMenu();
        else if(folderChoice==2)doProperties(true);
        else if(folderChoice==3)doSpaceAnalyzer();
        else if(folderChoice==4){g_treeIndex.clear();g_index.invalidate(panes[active].path);g_index.invalidate(panes[1-active].path);pane.reload(originalKey);if(!pane.drive && pane.sortMode!=1)pane.refreshSizes();pane.resort();}
        else if(folderChoice==5)selectAllInActivePane();
        return;
    }
    // Um reload remoto durante o diálogo pode invalidar a seleção. Nunca aplicar
    // operações ao item que tomou a posição do cursor por acidente.
    if ((!pane.contextFocused && pane.marks.empty()) || pane.drive != state.cloud ||
        pane.path != originalPath || pane.marks != originalMarks || pane.cur != originalCursor ||
        pane.items.empty() || pane.items[pane.cur].key!=originalKey) {
        message("Seleção alterada", "A lista mudou. Selecione novamente antes de executar.");
        return;
    }
    if(size_t(choice)==propsChoice){doProperties();return;}
    const size_t commandChoice = size_t(choice) - (size_t(choice) > propsChoice ? 1 : 0);
    sfm_diag::write("ACAO", labels[choice]);
    using C = sfm::ui::actions::Command;
    switch (commands[commandChoice]) {
        case C::Copy: if (g_singlePane) clipCopy(false); else doCopyMove(false); break;
        case C::Move: if (g_singlePane) clipCopy(true); else doCopyMove(true); break;
        case C::SelectAll: selectAllInActivePane(); break;
        case C::ClearAll: clearActiveSelection(); break;
        case C::Delete: doDelete(); break;
        case C::Rename: doRename(); break;
        case C::CompressZip: {
            if (pane.drive) break;
            int compression = modal("Compactar em ZIP", "Escolha o modo de compactação",
                {"Cancelar", "Rápida", "Sem compressão"}, 1);
            if (compression > 0) doCompressZip(compression == 1 ? 1 : 0);
            break;
        }
        case C::ExtractZip: extractSelectedZips(); break;
        case C::InstallGame: installSelectedGames(); break;
        case C::QueueInstall: queueSelectedGames(); break;
    }
}

static void dispatch(nav::Action action) {
    switch (action) {
        case nav::Action::Open: openCur(); break;
        case nav::Action::Up: goUp(); break;
        case nav::Action::Mark: toggleMark(); break;
        case nav::Action::Context: actionsMenu(); break;
        case nav::Action::Pane:
            if (g_singlePane) g_hint = "Tela única: copie com X › Copiar e cole com X › Colar aqui. Duas listas: Configurações.";
            else active = 1 - active;
            break;
        case nav::Action::Menu: globalMenu(); break;
        case nav::Action::Exit: requestExit(); break;
        case nav::Action::QuickMenu:
            homeScreen();
            break;
        case nav::Action::Help:
            helpMenu();
            break;
        case nav::Action::Selection:
            sfm_diag::write("ENTRADA", "acao=selecao-avancada ZL+Y");
            selectionMenu();
            break;
        case nav::Action::Properties: doProperties(); break;
        case nav::Action::Add: addFilesWizard(); break;
        case nav::Action::None: break;
    }
}

static void movePane(Pane& p, int delta) {
    if (p.items.empty()) return;
    p.cur = std::max(0, std::min((int)p.items.size() - 1, p.cur + delta));
    p.contextFocused = true;
    p.ensureVisible();
}

static void handleInput() {
    g_cancel = false;
    g_progressVisible = false;
    static int dragPane = -1, accum = 0;
    static DirectionRepeat repeat;
    u64 d = padGetButtonsDown(&pad);
    u64 h = padGetButtons(&pad);

    if (d & HidNpadButton_StickR) { g_hint.clear(); toggleDrive(true); return; }
    const nav::Buttons keys{HidNpadButton_A, HidNpadButton_B, HidNpadButton_X, HidNpadButton_Y,
        HidNpadButton_L, HidNpadButton_R, HidNpadButton_ZL, HidNpadButton_Plus, HidNpadButton_Minus};
    const auto action = nav::buttons(d, h, keys);
    if (d & HidNpadButton_Y)
        g_lastShortcut = "ZL observado=" + std::to_string(bool(h & HidNpadButton_ZL)) +
                         " Y acionado=1 ação=" + std::to_string(static_cast<int>(action));
    if (action != nav::Action::None) { g_hint.clear(); dispatch(action); return; }
    const auto direction = readDirection(repeat);
    if (!g_singlePane && direction.x < 0)
        active = 0;
    if (!g_singlePane && direction.x > 0)
        active = 1;
    if (d & HidNpadButton_ZL) movePane(panes[active], -panes[active].visibleRows());
    if (d & HidNpadButton_ZR) movePane(panes[active], panes[active].visibleRows());

    if (direction.y)
        movePane(panes[active], direction.y);

    // toque
    if (tp.pressed) {
        dragPane = (tp.y >= PANE_Y && tp.y < PANE_Y + PANE_H) ? (g_singlePane ? active : (tp.x < 640 ? 0 : 1)) : -1;
        accum = 0;
    }
    if (tp.down && tp.moved && dragPane >= 0) {
        accum += tp.ly - tp.y;
        tp.ly = tp.y;
        Pane& p = panes[dragPane];
        while (accum >= ROW_H) { p.scroll++; accum -= ROW_H; }
        while (accum <= -ROW_H) { p.scroll--; accum += ROW_H; }
        p.clamp();
    }
    if (tp.released && !tp.moved) {
        const auto action = nav::touch(tp.x, tp.y);
        if (action != nav::Action::None) { g_hint.clear(); dispatch(action); return; }
        if (tp.y >= PANE_Y && tp.y < PANE_Y + PANE_H) {
            int pi = g_singlePane ? active : (tp.x < 640 ? 0 : 1);
            Pane& p = panes[pi];
            const int listTop = p.listTop();
            // Só linhas visíveis: abaixo da lista (faixa até a borda) não escolhe nada.
            if (tp.y >= listTop && (tp.y - listTop) / ROW_H < p.visibleRows()) {
                int idx = p.scroll + (tp.y - listTop) / ROW_H;
                if (idx >= 0 && idx < (int)p.items.size()) {
                    if (active == pi && p.cur == idx) { openCur(); return; }
                    active = pi;
                    p.cur = idx;
                    p.contextFocused = true;
                    p.ensureVisible();
                } else active = pi;
            } else active = pi;
        }
    }
}

// ---------------------------------------------------------------- main

static void initializeLocalUi() {
    g_startupBusy = true;
    drawSplash("Preparando o aplicativo"); present();
    auto migration = verifyMigration(false, true);
    g_migrationState = migration;
    sfm::paths::storageReady = migration.ready;
    std::string warning;
    if (migration.ready) {
        if (!sfm::migration::retireLegacyExecutables(warning)) {
            sfm_diag::event(sfm_diag::Level::Warning, "INSTALACAO", "copia-nao-desativada", 0, warning);
            g_initNotice = "Instalação precisa de atenção; detalhes em + Menu › Configurações › Sistema.";
        }
        sfm_diag::write("INICIO", "etapa=migracao-verificada pronta=1");
    } else {
        g_initNotice = "Configurações protegidas: conclua a migração em + Menu › Configurações › Sistema.";
        int choice = modal("Preparação dos dados não concluída", migrationSummary(migration),
                           {"Continuar no aplicativo", "Detalhes técnicos"});
        if (choice == 1) message("Detalhes técnicos", "Etapa: " + migration.stage + "\nerrno=" +
                                  std::to_string(migration.code) + "\n" + migration.detail);
    }
    if (g_quit) { g_startupBusy = false; return; }
    gd::setNetworkPump(driveNetworkPump);
    loadHomeLight();
    drawSplash("Carregando pastas locais"); present();
    if (sfm::paths::storageReady) {
        g_updates.initialize(g_executable,SFM_VERSION,SFM_BUILD_ID);
        std::string error;
        if (g_updates.check(true,error)) g_autoAttempt = g_updates.status().attempt;
        else g_updateNotice = updateSimple();
    }
    if(sfm::paths::storageReady){
        auto begun=std::chrono::steady_clock::now();
        drawSplash("Verificando índice");present();
        const std::string indexDirectory=std::string(sfm::paths::kCacheDir)+"/index";
        mkdir(indexDirectory.c_str(),0700);
        g_index.configure("sdmc:/",indexDirectory);
        while(g_index.running()&&std::chrono::steady_clock::now()-begun<std::chrono::milliseconds(250)){
            g_index.step(8);auto ms=std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-begun).count();
            drawSplash("Localizando itens / atualizando tamanhos e datas: "+std::to_string(g_index.discovered())+" itens",0,0,ms/80,ms/1000);present();
            padUpdate(&pad);if(padGetButtonsDown(&pad)&HidNpadButton_B){g_index.pause();break;}
        }
        drawSplash(g_index.pending()?"Atualização em andamento":g_index.error()?"Pronto para usar":"Índice atualizado",g_index.pending()?0:g_index.discovered(),g_index.pending()?0:g_index.discovered(),0,0);present();
    }
    g_favs = loadLines("favoritos.txt"); g_hist = loadLines("historico.txt");
    loadLanguage();
    {
        const auto screen = loadLines("meus-arquivos.txt");
        g_singlePane = screen.empty() || screen.front() != "duas";
    }
    {
        const auto themeLines = loadLines("tema.txt");
        if (!themeLines.empty()) sfm::ui::applyTheme(sfm::ui::themeIndex(themeLines.front()));
    }
    refreshSpace(); panes[0].reload(); panes[1].reload();
    g_startupBusy = false;
    drawMain(); present();
    startDrivePreparation();
    // Primeira abertura: tour curto; depois a tela Início (se ligada). Os dois
    // rodam no primeiro quadro do laço principal, sem prender a preparação.
    g_tourAtStart = loadLines("tour-visto.txt").empty();
    g_homeAtStart = startOnHome();
}

int main(int argc, char** argv) {
    if (argc > 0 && argv && argv[0])
        g_executable = argv[0];
    sfm::paths::setExecutable(g_executable);
    sfm_diag::beginSession(SFM_VERSION, SFM_BUILD_ID, g_executable);
    sfm_diag::write("APP", sfm::build::identity());

    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    padInitializeDefault(&pad);
    hidInitializeTouchScreen();

    const bool graphicsReady = initialize();
    if (graphicsReady) {
        initializeLocalUi();
        uint64_t lastFrame = progressNowMs();
        int frame = 0;
        while (!g_quit && appletMainLoop()) {
            padUpdate(&pad);
            updateTouch();
            const auto now = progressNowMs();
            if (now - lastFrame > 60000) {startDrivePreparation();if(g_index.configured())g_index.start();}
            lastFrame = now;
            pump();
            // A tecla que fecha o tour ou o Início ainda está neste quadro:
            // não pode chegar também à tela de arquivos (abria o item do cursor).
            if (g_tourAtStart || g_homeAtStart) {
                if (g_tourAtStart) { g_tourAtStart = false; welcomeTour(); }
                if (g_homeAtStart && !g_quit) { g_homeAtStart = false; homeScreen(); }
                if (g_session.menuPending && g_session.homeTarget) g_session.menuPending = g_session.homeTarget = false;
                tp = {};
                continue;
            }
            handleInput();
            if (g_session.menuPending && !g_quit) {
                if (g_session.homeTarget) {
                    g_session.menuPending = g_session.homeTarget = false;
                    homeScreen();
                    tp = {}; // a tecla que fechou o Início não vale para a lista
                    continue;
                } else {
                    globalMenu();
                }
            }
            static unsigned lastFtpChanges = 0;
            unsigned ftpChanges = wifi::fileChanges();
            if (ftpChanges != lastFtpChanges) {
                lastFtpChanges = ftpChanges;
                g_index.invalidate("sdmc:/");
                for (int pi = 0; pi < 2; ++pi)
                    if (!panes[pi].drive) panes[pi].reload();
                refreshSpace();
            }
            if (++frame % 300 == 0) refreshSpace();
            // Tela de arquivos: redesenha quando há toque ou botão (inclusive
            // segurado), quando algo visível mudou, ou a cada 250 ms para os
            // avisos de fundo. Parada, não gasta bateria redesenhando igual.
            static std::string lastMainSig;
            static u64 lastMainDraw = 0;
            const auto stickL = padGetStickPos(&pad, 0), stickR = padGetStickPos(&pad, 1);
            const bool input = padGetButtons(&pad) != 0 || tp.down || tp.released ||
                               std::abs(stickL.x) > 8000 || std::abs(stickL.y) > 8000 ||
                               std::abs(stickR.x) > 8000 || std::abs(stickR.y) > 8000;
            std::string mainSig = std::to_string(active) + g_hint + g_initNotice;
            for (const auto& pane : panes)
                mainSig += "|" + pane.path + ":" + std::to_string(pane.cur) + ":" + std::to_string(pane.scroll) + ":" +
                           std::to_string(pane.items.size()) + ":" + std::to_string(pane.marks.size()) + ":" +
                           std::to_string(pane.drive) + ":" + pane.filter + ":" + std::to_string(pane.sortMode) +
                           (pane.sortDesc ? "d" : "a") + (pane.contextFocused ? "f" : "n");
            mainSig += "|" + std::to_string(C_BG.r) + "," + std::to_string(C_BG.g) + "," + std::to_string(C_ACC.b);
            const u64 nowMs = progressNowMs();
            if (input || mainSig != lastMainSig || nowMs - lastMainDraw >= 250) {
                lastMainSig = mainSig;
                lastMainDraw = nowMs;
                drawMain();
                present();
            } else {
                svcSleepThread(16000000ULL);
            }
        }
    }

    wakeLockForceRelease("saida-app");
    g_library.stop();
    g_index.save(true);g_index.cancel();
    g_updates.stop();
    gd::preparation::stop();
    gd::setNetworkPump({});
    wifi::stop();
    gd::netExit();
    if(!g_updateHelper.empty()) {
        Result result=envSetNextLoad(g_updateHelper.c_str(),("\""+g_updateHelper+"\"").c_str());
        if(R_FAILED(result)) {
            std::string error="Falha no next-load Result="+std::to_string(unsigned(result));
            sfm_diag::write("UPDATES",error);
            message("Atualização não iniciada","O Switch não deixou abrir o auxiliar de atualização.\nO app instalado continua igual. Detalhes no log.");
        }
    }
    home_led::off();
    sfm_diag::endSession();
    shutdown();
    return graphicsReady ? 0 : 1;
}
