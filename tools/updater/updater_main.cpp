#include "sfm_diag.h"
#include "updates/update_core.h"
#include "version.h"
#include <cstdio>
#include <cstdlib>
#include <dirent.h>
#include <string>
#include <switch.h>
// O auxiliar e outro NRO: o aplicativo antigo ja saiu antes de mover seu arquivo.
static const char identity[] = "SFM_BUILD:" SFM_BUILD_ID;
int main(int argc, char **argv) {
    consoleInit(nullptr);
    printf("Atualizador do Switch File Manager %s\n%s\n", SFM_VERSION, identity);
    std::string path = argc > 0 && argv && argv[0] ? argv[0] : "";
    sfm::paths::setExecutable(path);
    sfm_diag::beginSession(SFM_VERSION, SFM_BUILD_ID, path);
    const std::string suffix = "/helper.nro";
    std::string recoveryPath;
    if (path == sfm::paths::kHelperNro && envHasNextLoad()) {
        DIR *dir = opendir(sfm::paths::kUpdateDir);
        uint64_t latest = 0;
        bool found = false;
        if (dir) {
            while (auto *entry = readdir(dir)) {
                std::string name = entry->d_name, prefix = ".sfm-update-";
                if (name.rfind(prefix, 0) != 0 || name.size() == prefix.size() ||
                    name.find_first_not_of("0123456789", prefix.size()) != std::string::npos)
                    continue;
                uint64_t slot = strtoull(name.c_str() + prefix.size(), nullptr, 10);
                sfm::updates::Transaction candidate;
                std::string ignored;
                std::string task = std::string(sfm::paths::kUpdateDir) + "/" + name;
                if ((!found || slot > latest) && sfm::updates::readTransaction(task, candidate, ignored) &&
                    sfm::updates::validateNro(task + "/helper.nro", candidate.manifest, true, ignored)) {
                    latest = slot;
                    found = true;
                    recoveryPath = task + "/helper.nro";
                }
            }
            closedir(dir);
        }
    }
    std::string error;
    sfm::updates::Transaction transaction;
    bool ok = false;
    if (path.size() > suffix.size() && path.substr(path.size() - suffix.size()) == suffix &&
        envHasNextLoad()) {
        std::string dir = path.substr(0, path.size() - suffix.size());
        if (sfm::updates::readTransaction(dir, transaction, error)) {
            std::string request;
            std::string ignored;
            bool rollback = sfm::updates::readSmall(dir + "/rollback.request", request, ignored) &&
                            request == "SFM_ROLLBACK_1\n";
            ok = sfm::updates::install(transaction, rollback, error);
            if (ok) {
                printf("Instalacao/recuperacao verificada. Reabrindo aplicativo...\n");
                Result rc = envSetNextLoad(sfm::updates::officialTarget,
                                           (std::string("\"") + sfm::updates::officialTarget + "\"").c_str());
                if (R_SUCCEEDED(rc)) {
                    sfm_diag::endSession();
                    consoleExit(nullptr);
                    return 0;
                }
                error = "Instalado, mas retorno ao aplicativo falhou: " + std::to_string(unsigned(rc));
            }
        }
    } else
        error = "Auxiliar sem caminho/next-load seguro; nenhum NRO foi alterado";
    sfm_diag::event(sfm_diag::Level::Error, "UPDATES", "instalar-ou-recuperar", 0, error);
    if (!recoveryPath.empty())
        printf("Recuperação verificada disponível. A: abrir auxiliar seguro da transação.\n");
    printf("%s\n\nNROs/backups preservados. Consulte o guia de recuperacao.\nB: sair\n", error.c_str());
    PadState pad;
    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    padInitializeDefault(&pad);
    while (appletMainLoop()) {
        padUpdate(&pad);
        if ((padGetButtonsDown(&pad) & HidNpadButton_A) && !recoveryPath.empty()) {
            Result rc = envSetNextLoad(recoveryPath.c_str(), ("\"" + recoveryPath + "\"").c_str());
            if (R_SUCCEEDED(rc))
                break;
            printf("Falha next-load Result=%u; originais preservados\n", unsigned(rc));
        }
        if (padGetButtonsDown(&pad) & HidNpadButton_B)
            break;
        consoleUpdate(nullptr);
    }
    sfm_diag::endSession();
    consoleExit(nullptr);
    return ok ? 0 : 1;
}
