#include "updates/update_service.h"
#include "updates/release_identity.h"
#include "release_origin.h"
#include "cloud/credential_store.h"
#include "network/socket_runtime.h"
#include "sfm_diag.h"
#include "updates/update_http.h"
#include <algorithm>
#include <cerrno>
#include <cstdlib>
#include <ctime>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

namespace sfm::updates {
Service::~Service() { stop(); }
Preferences Service::prefs() const {
    std::lock_guard<std::mutex> guard(mutex);
    return preferences;
}
Snapshot Service::status() const {
    Snapshot copy;
    {
        std::lock_guard<std::mutex> guard(mutex);
        copy = current;
    }
    const auto network = sfm::net::networkStatus();
    copy.networkKnown = network.known;
    copy.networkAvailable = network.available;
    copy.network = network.detail;
    copy.cached = !copy.busy && copy.checkedAt != 0;
    return copy;
}
std::string checkSummary(const Snapshot &s, bool fresh) {
    if (s.busy)
        return s.downloading ? "Baixando pacote verificado. A instalação depende de confirmação."
                             : "Verificando atualizações pela internet…";
    if (s.outcome == Outcome::Offline)
        return s.networkKnown ? "Sem conexão. Nenhuma consulta nova foi concluída."
                              : "Não foi possível identificar a rede. Nenhuma consulta nova concluída.";
    if (s.outcome == Outcome::Failed)
        return "Não foi possível concluir a consulta. Veja os detalhes ou tente novamente.";
    if (s.outcome == Outcome::Cached)
        return s.checkedAt ? "Dados da consulta anterior; nova consulta adiada pelo intervalo."
                           : "Consulta não executada: aguarde o intervalo mínimo entre verificações.";
    if (!fresh) {
        if (s.checkedAt)
            return "Dados da consulta anterior; nenhuma verificação nova confirmada.";
        return "Atualizações ainda não verificadas nesta tela.";
    }
    switch (s.outcome) {
    case Outcome::Current:
        return "Consulta concluída: seu aplicativo está atualizado neste canal.";
    case Outcome::Available:
        return "Consulta concluída: versão " + s.available.version + " disponível. Nada foi instalado.";
    case Outcome::NoRelease:
        return "Consulta concluída: nenhuma versão publicada neste canal.";
    case Outcome::Incompatible:
        return "Há uma versão mais nova sem pacote compatível. Consulte a instalação pelo Android.";
    default:
        return "Nenhuma consulta nova concluída.";
    }
}
std::string releaseNotes(const Snapshot &status) {
    const auto &text = status.available.notes;
    if (text.find_first_not_of(" \t\r\n") == std::string::npos)
        return "Nenhuma nota disponível para esta versão/consulta";
    return text;
}
bool Service::store(std::string &error) {
    gd::persist::Error disk;
    std::string value = "{\"schema\":1,\"channel\":" + quote(preferences.channel) +
                        ",\"automatic\":" + (preferences.automatic ? "true" : "false") +
                        ",\"last_check\":" + std::to_string(preferences.lastCheck) +
                        ",\"retry_after\":" + std::to_string(preferences.retryAfter) +
                        ",\"pending\":" + quote(preferences.pending) + "}";
    if (!gd::persist::save(paths::kConfigDir, gd::persist::File::Updates, value, disk)) {
        error = "Preferencia nao gravada: " + gd::persist::describe(disk);
        return false;
    }
    return true;
}
void Service::initialize(std::string path, std::string ver, std::string build) {
    executable = std::move(path);
    installed = std::move(ver);
    identity = std::move(build);
    std::string text;
    gd::persist::Error disk;
    if (gd::persist::load(paths::kConfigDir, gd::persist::File::Updates, text, disk)) {
        Json json;
        if (!parseJson(text, json) || json.integer("schema") != 1 ||
            (json.str("channel") != "stable" && json.str("channel") != "experimental") ||
            json.get("automatic").type != Json::Boolean || json.integer("last_check") == UINT64_MAX) {
            current.error = "Preferencias invalidas preservadas; verificacao automatica bloqueada";
            preferences.automatic = false;
            return;
        }
        preferences = {json.str("channel"), json.str("pending"), json.get("automatic").value == "true",
                       json.integer("last_check")};
        if (json.get("retry_after").type == Json::Number && json.integer("retry_after") != UINT64_MAX)
            preferences.retryAfter = json.integer("retry_after");
    } else if (disk.code != ENOENT) {
        current.error = "SD: preferencias inacessiveis; checagem automatica desativada";
        preferences.automatic = false;
    }
}
bool Service::configure(const std::string &channel, bool automatic, std::string &error) {
    std::lock_guard<std::mutex> guard(mutex);
    if (current.busy) {
        error = "Aguarde/cancele a tarefa em curso";
        return false;
    }
    if (channel != "stable" && channel != "experimental") {
        error = "Canal invalido";
        return false;
    }
    Preferences old = preferences;
    preferences.channel = channel;
    preferences.automatic = automatic;
    if (!store(error)) {
        preferences = old;
        return false;
    }
    current = {};
    return true;
}
bool Service::check(bool startup, std::string &error) {
    const auto network = sfm::net::networkStatus(true);
    {
        std::lock_guard<std::mutex> guard(mutex);
        if (current.busy) {
            error = "Consulta/tarefa em andamento";
            return false;
        }
        if (startup && !preferences.automatic) {
            current.state = "Checagem automática desativada; não consultado";
            return false;
        }
        if (!network.available) {
            error = network.detail + ". Consulta não executada; tente novamente após voltar a rede.";
            current.state =
                network.known ? "Offline; consulta não executada" : "Rede indisponível para consulta";
            current.error = error;
            current.outcome = Outcome::Offline;
            return false;
        }
        uint64_t now = uint64_t(time(nullptr)), interval = startup ? 86400 : 900;
        uint64_t deadline = preferences.lastCheck ? preferences.lastCheck + interval : 0;
        deadline = std::max(deadline, preferences.retryAfter);
        current.nextCheck = deadline;
        if (deadline && (now < preferences.lastCheck || now < deadline)) {
            error = "Aguarde o intervalo/limite de consulta (manual: 15 min; abertura: 24 h)";
            current.state = preferences.retryAfter > now ? "Muitas consultas seguidas; aguarde um pouco"
                                                         : "Intervalo mínimo; consulta não iniciada";
            current.error = error;
            current.outcome = Outcome::Cached;
            return false;
        }
        // Sem resposta HTTP não consumir cooldown: offline/DNS permite retry seguro.
    }
    return launch(false, error);
}
bool Service::download(std::string &error) { return launch(true, error); }
bool Service::launch(bool download, std::string &error) {
    std::lock_guard<std::mutex> guard(mutex);
    if (!paths::storageReady) {
        error = "Migração pendente: conclua em Configurações › Sistema › Migração e logs antes de atualizar";
        return false;
    }
    if (current.busy) {
        error = "Tarefa em curso";
        return false;
    }
    if (download &&
        (current.available.version.empty() || compareVersions(current.available.version, installed) <= 0)) {
        error = "Nenhuma versao mais nova selecionada";
        return false;
    }
    if (joinable) {
        pthread_join(worker, nullptr);
        joinable = false;
    }
    cancelled = false;
    if (!download) {
        ++current.attempt;
        current.outcome = Outcome::Checking;
    }
    current.downloading = download;
    current.busy = true;
    current.ready = false;
    current.error.clear();
    current.state = download ? "Preparando download" : "Verificando em segundo plano";
    current.done = 0;
    current.total = 0;
    // Preservar o resultado anterior em cache durante uma nova consulta.
    pthread_attr_t attr;
    int rc = pthread_attr_init(&attr);
    if (!rc) {
        rc = pthread_attr_setstacksize(&attr, 256 * 1024);
        if (!rc)
            rc=pthread_create(&worker,&attr,download?[](void* self)->void*{static_cast<Service*>(self)->work(true);return nullptr;}:[](void* self)->void*{static_cast<Service*>(self)->work(false);return nullptr;},this);
        pthread_attr_destroy(&attr);
    }
    if (rc) {
        current.busy = false;
        current.error = "thread de atualizacao pthread=" + std::to_string(rc);
        error = current.error;
        return false;
    }
    joinable = true;
    return true;
}
namespace {
bool validReleaseResponse(const Json &response, const std::string &channel) {
    auto valid = [](const Json &row) {
        return row.type == Json::Object && !row.str("tag_name").empty() &&
               row.get("draft").type == Json::Boolean && row.get("prerelease").type == Json::Boolean;
    };
    if (channel == "stable")
        return valid(response);
    if (response.type != Json::Array)
        return false;
    for (const auto &row : response.array)
        if (!valid(row))
            return false;
    return true;
}
} // namespace
void Service::work(bool download) {
    std::string error;
    Snapshot result = status();
    Preferences p = prefs();
    bool ok = false, limited = false;
    auto read = [&](const std::string &url, uint64_t limit, std::string &text) {
        Response response;
        text.clear();
        bool received = getHttps(
            url, limit,
            [&](const uint8_t *data, size_t n) {
                text.append(reinterpret_cast<const char *>(data), n);
                return !cancelled;
            },
            cancelled, response, error);
        result.httpStatus = response.status;
        limited = limited || rateLimited(response);
        if (response.status) {
            const uint64_t now = uint64_t(time(nullptr));
            result.checkedAt = now;
            if (!download) {
                std::lock_guard<std::mutex> guard(mutex);
                Preferences old = preferences;
                preferences.lastCheck = now;
                if (rateLimited(response)) {
                    uint64_t wait = 900;
                    const auto retry = response.headers.find("retry-after");
                    if (retry != response.headers.end() && !retry->second.empty() &&
                        retry->second.find_first_not_of("0123456789") == std::string::npos)
                        wait = std::min<uint64_t>(
                            86400, std::max<uint64_t>(900, strtoull(retry->second.c_str(), nullptr, 10)));
                    const auto reset = response.headers.find("x-ratelimit-reset");
                    if (reset != response.headers.end() && !reset->second.empty() &&
                        reset->second.find_first_not_of("0123456789") == std::string::npos) {
                        uint64_t epoch = strtoull(reset->second.c_str(), nullptr, 10);
                        if (epoch > now && epoch - now <= 86400)
                            wait = std::max(wait, epoch - now);
                    }
                    preferences.retryAfter = now + wait;
                }
                result.nextCheck = std::max(preferences.retryAfter, now + 900);
                std::string disk;
                if (!store(disk)) {
                    preferences = old;
                    if (error.empty())
                        error = disk;
                }
            }
        }
        return received;
    };
    if (!download) {
        std::string text;
        std::string api = std::string(kGithubReleasesApi) +
                          (p.channel == "stable" ? std::string("/latest") : std::string("?per_page=10"));
        if (read(api, 256 * 1024, text)) {
            Json releases;
            if (!parseJson(text, releases) || !validReleaseResponse(releases, p.channel)) {
                error = "Resposta GitHub invalida";
            } else {
                std::vector<Json> rows =
                    releases.type == Json::Array ? releases.array : std::vector<Json>{releases};
                Json chosen;
                std::string tag;
                for (const auto &row : rows) {
                    bool experimental =
                        row.get("prerelease").type == Json::Boolean && row.get("prerelease").value == "true";
                    if (row.get("draft").type != Json::Boolean ||
                        row.get("prerelease").type != Json::Boolean || row.get("draft").value != "false" ||
                        experimental != (p.channel == "experimental"))
                        continue;
                    std::string candidate = row.str("tag_name");
                    if (candidate.empty() || candidate.front() != 'v' || !version(candidate.substr(1)))
                        continue;
                    if (tag.empty() || compareVersions(candidate.substr(1), tag.substr(1)) > 0) {
                        chosen = row;
                        tag = candidate;
                    }
                }
                if (tag.empty() || compareVersions(tag.substr(1), installed) <= 0) {
                    ok = true;
                    result.state = "Nenhuma atualizacao mais nova neste canal";
                    result.outcome = tag.empty() ? Outcome::NoRelease : Outcome::Current;
                    result.available = {};
                } else {
                    std::string manifestUrl;
                    for (const auto &asset : chosen.get("assets").array)
                        if (asset.str("name") == "update.json" &&
                            officialUrl(asset.str("browser_download_url"), tag, "update.json"))
                            manifestUrl = asset.str("browser_download_url");
                    if (manifestUrl.empty()) {
                        ok = true;
                        result.state = "Release sem manifesto compativel; consulte instalacao Android";
                        result.outcome = Outcome::Incompatible;
                        result.available = {};
                    } else if (read(manifestUrl, 32768, text) &&
                               parseManifest(text, p.channel, result.available, error) &&
                               result.available.tag == tag &&
                               legacyReleaseIdentityMatches(result.available.commit, chosen.str("target_commitish"))) {
                        bool app = false, helper = false;
                        for (const auto &asset : chosen.get("assets").array) {
                            if (asset.str("browser_download_url") == result.available.app.url &&
                                asset.integer("size") == result.available.app.size)
                                app = true;
                            if (asset.str("browser_download_url") == result.available.helper.url &&
                                asset.integer("size") == result.available.helper.size)
                                helper = true;
                        }
                        if (app && helper) {
                            ok = true;
                            result.state = "Atualizacao disponivel";
                            result.outcome = Outcome::Available;
                        } else
                            error = "Release/manifesto divergem em assets/tamanhos";
                    } else if (error.empty())
                        error = "Tag do manifesto diverge da Release";
                }
            }
        } else if (result.httpStatus == 404) {
            ok = true;
            result.available = {};
            result.state = "Nenhuma Release publicada neste canal";
            result.outcome = Outcome::NoRelease;
            error.clear();
        }
    } else {
        Transaction transaction;
        transaction.manifest = result.available;
        if (runningTarget(executable, installed, identity, error) &&
            hashFile(officialTarget, transaction.oldHash, transaction.oldSize, error) &&
            space(officialDirectory, transaction.manifest.app.size + transaction.manifest.helper.size,
                  error) &&
            reserve(transaction, officialDirectory, error)) {
            const auto fetchFile = [&](const Asset &asset, const std::string &name) {
                int fd =
                    open((transaction.directory + "/" + name).c_str(), O_WRONLY | O_CREAT | O_EXCL, 0600);
                if (fd < 0) {
                    sfm_diag::event(sfm_diag::Level::Error, "ATUALIZACAO", "criar-parcial", errno, "");
                    error = "Não foi possível criar o arquivo temporário no cartão.";
                    return false;
                }
                Response response;
                bool stored = getHttps(
                    asset.url, asset.size,
                    [&](const uint8_t *data, size_t size) {
                        size_t off = 0;
                        while (off < size) {
                            ssize_t count = write(fd, data + off, size - off);
                            if (count < 0 && errno == EINTR)
                                continue;
                            if (count <= 0) {
                                sfm_diag::event(sfm_diag::Level::Error, "ATUALIZACAO", "gravar-parcial", errno, "");
                                error = "Não foi possível gravar no cartão.";
                                return false;
                            }
                            off += size_t(count);
                        }
                        std::lock_guard<std::mutex> guard(mutex);
                        current.done += size;
                        return !cancelled;
                    },
                    cancelled, response, error);
                if (fsync(fd) != 0) {
                    stored = false;
                    sfm_diag::event(sfm_diag::Level::Error, "ATUALIZACAO", "sincronizar-parcial", errno, "");
                    error = "Não foi possível concluir a gravação no cartão.";
                }
                if (close(fd) != 0) {
                    stored = false;
                    sfm_diag::event(sfm_diag::Level::Error, "ATUALIZACAO", "fechar-parcial", errno, "");
                    error = "Não foi possível fechar o arquivo no cartão.";
                }
                return stored;
            };
            {
                std::lock_guard<std::mutex> guard(mutex);
                current.state = "Baixando; use Cancelar tarefa";
                current.total = transaction.manifest.app.size + transaction.manifest.helper.size;
            }
            if (fetchFile(transaction.manifest.app, "new.nro") &&
                fetchFile(transaction.manifest.helper, "helper.nro") && !cancelled &&
                runningTarget(executable, installed, identity, error) &&
                prepareTransaction(transaction, error) && !cancelled) {
                std::lock_guard<std::mutex> guard(mutex);
                preferences.pending = transaction.directory;
                if (store(error)) {
                    ok = true;
                    result.ready = true;
                    result.state = "Verificado; pronto para instalar pelo auxiliar";
                }
            }
        }
    }
    {
        std::lock_guard<std::mutex> guard(mutex);
        result.done = current.done;
        result.total = current.total;
        result.busy = false;
        result.error = ok ? "" : (cancelled ? "Cancelado; NRO instalado e parciais preservados" : error);
        if (!ok) {
            if (!download)
                result.outcome = Outcome::Failed;
            if (limited)
                result.state = "Muitas consultas seguidas; aguarde para consultar novamente";
            else
                result.state = (cancelled || download)
                                   ? "Interrompido"
                                   : "Erro de rede/consulta; nenhuma atualização instalada";
        }
        current = std::move(result);
    }
    sfm_diag::write("UPDATES", ok ? "Tarefa concluida" : "Tarefa interrompida; consulte menu Atualizacoes");
}
void Service::cancel() { cancelled = true; }
void Service::stop() {
    cancel();
    if (joinable) {
        pthread_join(worker, nullptr);
        joinable = false;
    }
}
bool Service::pending(Transaction &transaction, std::string &error) const {
    std::string directory;
    {
        std::lock_guard<std::mutex> guard(mutex);
        if (current.busy) {
            error = "Aguarde a tarefa em curso";
            return false;
        }
        directory = preferences.pending;
    }
    if (directory.empty()) {
        error = "Nenhuma transacao registrada";
        return false;
    }
    return readTransaction(directory, transaction, error);
}
} // namespace sfm::updates
