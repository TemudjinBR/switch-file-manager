// Switch File Manager — biblioteca da loja (ver store/library.h).
#include "store/library.h"

#include "core/worker.h"
#include "sfm_diag.h"

#include <chrono>
#include <cstdio>
#include <sys/stat.h>

namespace sfm::store {
namespace {

uint64_t nowMs() {
    using namespace std::chrono;
    return uint64_t(duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count());
}
void log(const std::string& text) { sfm_diag::write("LOJA", text); }

struct Files {
    std::string name, catalog, index, manifest;
    explicit Files(const LibraryOptions& o)
        : name(catalogFileForLanguage(o.language)), catalog(o.cacheDir + "/" + name),
          index(o.cacheDir + "/index-" + name + ".json"), manifest(o.cacheDir + "/manifest.json") {}
};
uint64_t fileBytes(const std::string& path) {
    struct stat st{};
    return stat(path.c_str(), &st) == 0 && S_ISREG(st.st_mode) ? uint64_t(st.st_size) : 0;
}
bool tell(const LibraryOptions& o, Stage stage, uint64_t done = 0, uint64_t total = 0) {
    return !o.progress || o.progress(stage, done, total);
}
std::string manifestHash(const CatalogManifest& manifest, const std::string& file) {
    const auto it = manifest.files.find(file);
    return it == manifest.files.end() ? std::string() : it->second;
}
// Índice utilizável: todo registro precisa do id (chave das capas e favoritos).
bool complete(const StoreIndex& index, const std::string& file) {
    return index.catalogFile == file && !index.entries.empty() && !index.entries.front().id.empty();
}
// As versões publicadas são data e hora (20261221T083836-343151): com o mesmo
// formato, a ordem do texto é a ordem do tempo.
bool olderVersion(const std::string& a, const std::string& b) {
    auto dated = [](const std::string& v) {
        return v.size() >= 15 && v[8] == 'T' && v.find_first_not_of("0123456789") == 8;
    };
    return dated(a) && dated(b) && a < b;
}
bool indexCatalog(const LibraryOptions& o, const std::string& text, const std::string& file, StoreIndex& out,
                  std::string& err) {
    return buildIndex(text, file, out, err, [&](size_t done, size_t total) { return tell(o, Stage::Indexing, done, total); });
}

} // namespace

bool openLibrary(const LibraryOptions& o, StoreIndex& index, std::string& reason, std::string& err) {
    const Files files(o);
    const uint64_t begin = nowMs();
    reason.clear();
    err.clear();
    tell(o, Stage::Opening);
    const uint64_t bytes = fileBytes(files.catalog);
    StoreIndex loaded;
    std::string why;
    if (!indexLoad(files.index, loaded, why)) reason = fileBytes(files.index) ? "indice-ilegivel" : "sem-indice";
    else if (!complete(loaded, files.name)) reason = "indice-incompleto";
    // Regras de classifyGame mudaram: o índice é refeito uma vez mesmo com o
    // catálogo igual no cartão (as categorias antigas não valem mais).
    else if (loaded.classV != kClassifyVersion) reason = "regras-classificacao";
    else if (!bytes) reason = "catalogo-ausente";
    else if (loaded.catalogBytes && loaded.catalogBytes != bytes) reason = "catalogo-trocado";
    else if (!loaded.catalogBytes) {
        // Índice da versão anterior: vale se o manifest guardado com o catálogo
        // confirma o mesmo arquivo. Ganha a identidade e não é mais questionado.
        std::string text;
        CatalogManifest manifest;
        if (readFile(files.manifest, text, why) && parseCatalogManifest(text, manifest, why) &&
            !loaded.catalogHash.empty() && manifestHash(manifest, files.name) == loaded.catalogHash) {
            loaded.version = manifest.version;
            loaded.catalogBytes = bytes;
            indexSave(files.index, loaded, why);
            log("etapa=indice-adotado versao=" + loaded.version);
        } else reason = "indice-sem-identidade";
    }
    if (reason.empty()) {
        index = std::move(loaded);
        log("etapa=indice origem=cartao itens=" + std::to_string(index.entries.size()) + " versao=" + index.version +
            " ms=" + std::to_string(nowMs() - begin));
        return true;
    }
    if (!bytes) {
        err = "loja: nenhuma biblioteca salva no cartão";
        log("etapa=indice origem=nenhuma motivo=" + reason + " ms=" + std::to_string(nowMs() - begin));
        return false;
    }
    std::string text;
    StoreIndex built;
    if (!readFile(files.catalog, text, err) || !indexCatalog(o, text, files.name, built, err)) {
        log("etapa=reconstrucao resultado=falha motivo=" + reason + " erro=" + err + " ms=" + std::to_string(nowMs() - begin));
        return false;
    }
    const uint64_t parsed = nowMs();
    built.catalogHash = sha256Hex(text);
    std::string manifestText;
    CatalogManifest manifest;
    if (readFile(files.manifest, manifestText, why) && parseCatalogManifest(manifestText, manifest, why) &&
        manifestHash(manifest, files.name) == built.catalogHash)
        built.version = manifest.version;
    tell(o, Stage::Saving);
    const bool saved = indexSave(files.index, built, why);
    index = std::move(built);
    log("etapa=reconstrucao resultado=ok motivo=" + reason + " itens=" + std::to_string(index.entries.size()) +
        " analise_ms=" + std::to_string(parsed - begin) + " gravacao_ms=" + std::to_string(nowMs() - parsed) +
        " salvo=" + (saved ? "sim" : "nao") + " ms=" + std::to_string(nowMs() - begin));
    return true;
}

Update updateLibrary(const LibraryOptions& o, StoreIndex& index, std::string& err) {
    const Files files(o);
    const uint64_t begin = nowMs();
    const bool have = complete(index, files.name) && fileBytes(files.catalog) == index.catalogBytes;
    std::vector<std::string> bases = o.mirrors;
    if (bases.empty()) bases = {mirrorBaseUrl(0), mirrorBaseUrl(1)};
    bool cancelled = false;
    auto get = [&](const std::string& url, std::string& body, Stage stage) {
        if (!tell(o, stage)) { cancelled = true; return false; }
        if (o.fetch) return o.fetch(url, body, err);
        FetchHooks hooks;
        hooks.progress = [&](uint64_t done, uint64_t total) {
            if (!tell(o, stage, done, total)) cancelled = true;
            return !cancelled;
        };
        return httpFetch(url, body, err, o.timeoutMs, hooks);
    };
    auto finish = [&](Update result, const std::string& detail) {
        log("etapa=novidades resultado=" + detail + " versao=" + index.version + " ms=" + std::to_string(nowMs() - begin));
        return result;
    };
    err.clear();
    std::string last;
    for (size_t i = 0; i < bases.size(); ++i) {
        const std::string mirror = " espelho=" + std::to_string(i + 1);
        // Manifest e catálogo sempre do MESMO espelho: os hashes não conferem entre eles.
        std::string manifestText, body;
        CatalogManifest manifest;
        err.clear();
        if (!get(bases[i] + "manifest.json", manifestText, Stage::Checking) ||
            !parseCatalogManifest(manifestText, manifest, err)) {
            if (cancelled) return finish(Update::Cancelled, "cancelado");
            last = err;
            log("etapa=novidades" + mirror + " falha=" + err);
            continue;
        }
        const std::string hash = manifestHash(manifest, files.name);
        if (hash.empty()) { last = "loja: o espelho não tem " + files.name; continue; }
        if (have) {
            const bool same = hash == index.catalogHash;
            if (same && manifest.version != index.version) {
                index.version = manifest.version;
                std::string ignored;
                indexSave(files.index, index, ignored);
            }
            if (same || (!manifest.version.empty() && manifest.version == index.version))
                return finish(Update::Unchanged, "sem-mudanca" + mirror);
            if (olderVersion(manifest.version, index.version))
                return finish(Update::Unchanged, "espelho-atrasado" + mirror + " publicado=" + manifest.version);
        }
        const uint64_t fetchStart = nowMs();
        if (!get(bases[i] + files.name, body, Stage::Downloading)) {
            if (cancelled) return finish(Update::Cancelled, "cancelado");
            last = err;
            log("etapa=novidades" + mirror + " falha=" + err);
            continue;
        }
        if (sha256Hex(body) != hash) {
            last = "loja: o catálogo recebido não confere (sha256)";
            log("etapa=novidades" + mirror + " falha=sha256 bytes=" + std::to_string(body.size()));
            continue;
        }
        const uint64_t buildStart = nowMs();
        StoreIndex built;
        if (!indexCatalog(o, body, files.name, built, err)) {
            if (err == "cancelado") return finish(Update::Cancelled, "cancelado");
            last = err;
            log("etapa=novidades" + mirror + " falha=" + err);
            continue;
        }
        const uint64_t saveStart = nowMs();
        built.catalogHash = hash;
        built.version = manifest.version;
        tell(o, Stage::Saving);
        // O índice antigo sai antes da troca: ele aponta para posições do arquivo antigo.
        remove(files.index.c_str());
        if (!writeFileAtomic(files.catalog, body, err)) return finish(Update::Failed, "falha-gravacao" + mirror);
        std::string ignored;
        writeFileAtomic(files.manifest, manifestText, ignored);
        const bool saved = indexSave(files.index, built, ignored);
        index = std::move(built);
        log("etapa=reconstrucao resultado=ok motivo=catalogo-novo" + mirror + " itens=" + std::to_string(index.entries.size()) +
            " download_ms=" + std::to_string(buildStart - fetchStart) + " analise_ms=" + std::to_string(saveStart - buildStart) +
            " gravacao_ms=" + std::to_string(nowMs() - saveStart) + " salvo=" + (saved ? "sim" : "nao"));
        err.clear();
        return finish(Update::Changed, "atualizado" + mirror);
    }
    err = last.empty() ? "loja: nenhum espelho respondeu" : last;
    return finish(Update::Failed, "falha erro=" + err);
}

// ---------------------------------------------------------------- carregador

bool LibraryLoader::start(LibraryOptions options, bool online) {
    {
        std::lock_guard<std::mutex> guard(lock_);
        if (now_.running) return false;
    }
    stop(); // recolhe a thread anterior, já terminada
    options_ = std::move(options);
    options_.progress = [this](Stage stage, uint64_t done, uint64_t total) {
        std::lock_guard<std::mutex> guard(lock_);
        now_.stage = stage;
        now_.done = done;
        now_.total = total;
        return !cancel_;
    };
    online_ = online;
    cancel_ = false;
    {
        std::lock_guard<std::mutex> guard(lock_);
        now_ = {};
        now_.running = true;
        events_.clear();
    }
    joinable_ = startWorker(thread_, entry, this);
    if (!joinable_) {
        Event failed;
        failed.finished = true;
        failed.update = Update::Failed;
        failed.error = "loja: memória insuficiente para abrir a biblioteca";
        publish(std::move(failed));
    }
    return true;
}

void LibraryLoader::stop() {
    cancel_ = true;
    if (joinable_) pthread_join(thread_, nullptr);
    joinable_ = false;
}

LibraryLoader::Snapshot LibraryLoader::snapshot() const {
    std::lock_guard<std::mutex> guard(lock_);
    return now_;
}

bool LibraryLoader::take(Event& event) {
    std::lock_guard<std::mutex> guard(lock_);
    if (events_.empty()) return false;
    event = std::move(events_.front());
    events_.erase(events_.begin());
    return true;
}

void LibraryLoader::publish(Event event) {
    std::lock_guard<std::mutex> guard(lock_);
    if (event.finished) now_.running = false;
    events_.push_back(std::move(event));
}

void* LibraryLoader::entry(void* self) {
    static_cast<LibraryLoader*>(self)->run();
    return nullptr;
}

void LibraryLoader::run() {
    leaveScreenCore();
    StoreIndex index;
    Event last;
    last.finished = true;
    std::string reason;
    const bool opened = openLibrary(options_, index, reason, last.error);
    if (opened) {
        Event ready;
        ready.hasIndex = true;
        ready.index = index;
        publish(std::move(ready));
    }
    if (cancel_) last.update = Update::Cancelled;
    else if (!opened || online_) {
        last.online = true;
        last.update = updateLibrary(options_, index, last.error);
        last.hasIndex = last.update == Update::Changed;
        if (last.hasIndex) last.index = std::move(index);
    }
    publish(std::move(last));
}

} // namespace sfm::store
