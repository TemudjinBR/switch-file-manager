// Switch File Manager — instalação de jogos a partir do microSD.
// Este é o único arquivo do SFM compilado com exceções: ele chama o motor
// importado do Tinfoil/TinWoo (third_party/tinwoo) e converte toda exceção em
// um Outcome, para que nenhuma exceção atravesse o código do aplicativo.
#include "games/game_install.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <exception>
#include <functional>
#include <memory>
#include <stdexcept>
#include <sys/stat.h>

#include <switch.h>

#include "install/install_nsp.hpp"
#include "install/install_xci.hpp"
#include "install/remote_package.hpp"
#include "install/sdmc_nsp.hpp"
#include "install/sdmc_xci.hpp"
#include "nx/ipc/es.h"
#include "nx/ipc/ns_ext.h"
#include "sfm_install_hooks.hpp"

namespace {
struct CancelledError : std::runtime_error {
    CancelledError() : std::runtime_error("cancelado") {}
};

struct Session {
    sfm::install::hooks::Options options;
    const sfm::games::Callbacks* callbacks = nullptr;
    sfm::games::Progress progress;
};
Session* g_session = nullptr;

// Serviços do sistema usados só durante a instalação (contagem de referência do libnx).
class InstallServices {
  public:
    InstallServices() {
        check(ncmInitialize(), "ncm");
        check(nsInitialize(), "ns");
        check(nsextInitialize(), "ns (extensão)");
        check(esInitialize(), "es");
        check(splCryptoInitialize(), "spl:mig");
        check(splInitialize(), "spl");
    }
    ~InstallServices() {
        if (spl_) splExit();
        if (splCrypto_) splCryptoExit();
        if (es_) esExit();
        if (nsext_) nsextExit();
        if (ns_) nsExit();
        if (ncm_) ncmExit();
    }
    bool ok() const { return error_.empty(); }
    const std::string& error() const { return error_; }

  private:
    void check(Result rc, const char* name) {
        if (!error_.empty()) return;
        if (R_FAILED(rc)) {
            char buf[128];
            snprintf(buf, sizeof(buf), "Serviço do sistema %s indisponível (código 0x%x).", name, rc);
            error_ = buf;
            return;
        }
        bool* flags[] = {&ncm_, &ns_, &nsext_, &es_, &splCrypto_, &spl_};
        for (bool* flag : flags)
            if (!*flag) { *flag = true; break; }
    }
    bool ncm_ = false, ns_ = false, nsext_ = false, es_ = false, splCrypto_ = false, spl_ = false;
    std::string error_;
};

std::string lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return char(std::tolower(c)); });
    return s;
}
bool endsWith(const std::string& s, const char* suffix) {
    const size_t n = strlen(suffix);
    return s.size() >= n && s.compare(s.size() - n, n, suffix) == 0;
}
} // namespace

namespace sfm::install::hooks {
const Options& options() {
    static const Options fallback;
    return g_session ? g_session->options : fallback;
}
bool confirmInvalidSignature(const std::string& ncaId) {
    if (!g_session || !g_session->callbacks->confirmInvalidSignature) return false;
    return g_session->callbacks->confirmInvalidSignature(ncaId);
}
void warnTicketMissing() {
    if (g_session && g_session->callbacks->ticketMissing) g_session->callbacks->ticketMissing();
}
void reportBytes(std::uint64_t bytes, const std::string& item) {
    if (!g_session) return;
    auto& p = g_session->progress;
    p.item = item;
    p.done = p.total ? std::min(p.total, p.done + bytes) : p.done + bytes; // 0 = tamanho desconhecido (USB)
    if (g_session->callbacks->progress && !g_session->callbacks->progress(p)) throw CancelledError();
}
bool waitToRetry(unsigned attempt, const std::string& error) {
    // Cerca de 3 minutos no total: 5, 10, 15, 20, 30, 30, 30, 30 s.
    static const unsigned delays[] = {5, 10, 15, 20, 30, 30, 30, 30};
    if (!g_session || attempt == 0 || attempt > sizeof(delays) / sizeof(delays[0])) return false;
    const unsigned seconds = delays[attempt - 1];
    const u64 start = armTicksToNs(armGetSystemTick()) / 1000000ULL;
    for (;;) {
        const u64 elapsed = armTicksToNs(armGetSystemTick()) / 1000000ULL - start;
        if (elapsed >= u64(seconds) * 1000) return true;
        const unsigned left = seconds - unsigned(elapsed / 1000);
        const std::string text = "Sem conexão (" + error + ").\nTentando de novo em " + std::to_string(left) +
            " s (tentativa " + std::to_string(attempt) + " de " + std::to_string(sizeof(delays) / sizeof(delays[0])) +
            "). B cancela.";
        if (g_session->callbacks->waiting && !g_session->callbacks->waiting(text)) throw CancelledError();
        svcSleepThread(100000000ULL);
    }
}
} // namespace sfm::install::hooks

namespace sfm::games {
namespace {
using TaskFactory = std::function<std::unique_ptr<tin::install::Install>(NcmStorageId storage, bool ignoreFirmware)>;

Outcome run(u64 total, Destination destination, const Options& options, const Callbacks& callbacks,
            const TaskFactory& factory) {
    Outcome outcome;
    InstallServices services;
    if (!services.ok()) { outcome.error = services.error(); return outcome; }

    Session session;
    session.options.validateNCAs = options.validateNCAs;
    session.options.fixTicket = options.fixTicket;
    session.callbacks = &callbacks;
    session.progress.total = total;
    g_session = &session;

    const NcmStorageId storage = destination == Destination::Console ? NcmStorageId_BuiltInUser : NcmStorageId_SdCard;
    try {
        sfm::install::hooks::reportBytes(0, "Preparando");
        std::unique_ptr<tin::install::Install> task = factory(storage, options.ignoreRequiredFirmware);
        task->Prepare();
        task->InstallTicketCert();
        task->Begin();
        session.progress.done = session.progress.total;
        if (callbacks.progress) callbacks.progress(session.progress);
        outcome.ok = true;
    } catch (const CancelledError&) {
        outcome.cancelled = true;
        outcome.error = "Instalação cancelada. O jogo pode ter ficado incompleto; instale de novo para corrigir.";
    } catch (const std::exception& e) {
        outcome.error = e.what();
    } catch (...) {
        outcome.error = "Erro desconhecido durante a instalação.";
    }
    g_session = nullptr;
    return outcome;
}
} // namespace

Outcome install(const std::string& path, Destination destination, const Options& options, const Callbacks& callbacks) {
    Outcome outcome;
    if (!isInstallable(path)) { outcome.error = "Formato não suportado. Use NSP, NSZ, XCI ou XCZ."; return outcome; }
    struct stat st {};
    if (stat(path.c_str(), &st) != 0 || !S_ISREG(st.st_mode)) { outcome.error = "Arquivo não encontrado."; return outcome; }
    const std::string name = lower(path);
    const bool xci = endsWith(name, ".xci") || endsWith(name, ".xcz");
    return run(u64(st.st_size), destination, options, callbacks, [&](NcmStorageId storage, bool ignoreFirmware) {
        std::unique_ptr<tin::install::Install> task;
        if (xci) {
            auto package = std::make_shared<tin::install::xci::SDMCXCI>(path);
            task = std::make_unique<tin::install::xci::XCIInstallTask>(storage, ignoreFirmware, package);
        } else {
            auto package = std::make_shared<tin::install::nsp::SDMCNSP>(path);
            task = std::make_unique<tin::install::nsp::NSPInstall>(storage, ignoreFirmware, package);
        }
        return task;
    });
}

Outcome installRemote(const RemoteSource& source, Destination destination, const Options& options, const Callbacks& callbacks) {
    Outcome outcome;
    u64 total = 0;
    if (!source.size || !source.read) { outcome.error = "Origem inválida."; return outcome; }
    if (!source.size(total, outcome.error)) {
        if (outcome.error.empty()) outcome.error = "Não foi possível consultar o tamanho do arquivo.";
        return outcome;
    }
    if (total && total < 0x200) { outcome.error = "O arquivo é pequeno demais para ser um jogo."; return outcome; }
    return run(total, destination, options, callbacks, [&](NcmStorageId storage, bool ignoreFirmware) {
        // Reconhecer pelo conteúdo: NSP/NSZ começam com "PFS0"; XCI/XCZ têm "HEAD" em 0x100.
        u8 head[0x104] = {};
        sfm::install::remoteRead(source, head, 0, sizeof(head));
        std::unique_ptr<tin::install::Install> task;
        if (memcmp(head, "PFS0", 4) == 0) {
            auto package = std::make_shared<sfm::install::RemoteNSP>(source);
            task = std::make_unique<tin::install::nsp::NSPInstall>(storage, ignoreFirmware, package);
        } else if (memcmp(head + 0x100, "HEAD", 4) == 0) {
            auto package = std::make_shared<sfm::install::RemoteXCI>(source);
            task = std::make_unique<tin::install::xci::XCIInstallTask>(storage, ignoreFirmware, package);
        } else {
            throw std::runtime_error("O arquivo não é um jogo NSP, NSZ, XCI ou XCZ (ou o link não aponta para o arquivo).");
        }
        return task;
    });
}
} // namespace sfm::games
