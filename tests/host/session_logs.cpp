#include "core/paths.h"
#include "sfm_diag.h"
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <thread>
#include <vector>
int main(int argc, char **argv) {
    std::string mode = argc > 1 ? argv[1] : "normal";
#ifdef SFM_LOG_SESSIONS_V2
    sfm_diag::Options options;
    options.rotationBytes = 4096;
    options.activeFiles = 2;
    options.repeatWindowMs = 60000;
    if (mode == "periodic")
        options.repeatWindowMs = 20;
    if (mode == "unknown")
        sfm_diag::testClock(1770000000, false, 0);
    if (mode == "offset")
        sfm_diag::testClock(1770000000, true, 3600);
    if (mode == "invalid")
        sfm_diag::testClock(0, false, 0);
    if (!sfm_diag::beginSession("0.10.17", "v0.10.17-ficticio",
                                "sdmc:/switch/SwitchFileManager/SwitchFileManager.nro", options))
        return 2;
    sfm_diag::protect("segredo-ficticio-XYZ");
#else
    sfm_diag::write("APP", "Inicio v0.10.17; SFM_BUILD:v0.10.17-ficticio");
#endif
    if (mode == "periodic") {
        sfm_diag::event(sfm_diag::Level::Warning, "TESTE", "repetido", 2, "fixture");
        for (int i = 0; i < 5; ++i)
            sfm_diag::event(sfm_diag::Level::Warning, "TESTE", "repetido", 2, "fixture");
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
        sfm_diag::flushDue();
        std::ifstream input(sfm::paths::kLogFile);
        std::string text((std::istreambuf_iterator<char>(input)), {});
        unsigned sum = 0;
        size_t at = 0;
        while ((at = text.find("suprimidos=", at)) != std::string::npos) {
            sum += unsigned(atoi(text.c_str() + at + 11));
            at += 11;
        }
        std::cout << "suprimidos-antes-do-fim=" << sum << std::endl;
    } else if (mode == "io-fail") {
        sfm_diag::testFailure("sincronizar", 5);
        if (sfm_diag::write("TESTE", "falha fictícia"))
            return 6;
        if (sfm_diag::lastErrorCode() != 5)
            return 7;
        if (!sfm_diag::write("TESTE", "logger voltou"))
            return 8;
    } else if (mode == "private")
        sfm_diag::write("TESTE", "arquivo=sdmc:/Documents/Pessoal/Nome privado.txt; etapa=fixture");
    else if (mode == "long")
        sfm_diag::write("TESTE", std::string(12000, 'L') + "FIM-INTEGRO");
    else if (mode == "repeat")
        for (int i = 0; i < 100; ++i)
            sfm_diag::write("DRIVE_DOWNLOAD", "etapa=arquivo-ausente codigo=2 path=fixture-A");
    else if (mode == "distinct")
        for (int i = 0; i < 4; ++i)
            sfm_diag::write("ERRO", "etapa=ler errno=5 caminho=fixture-" + std::to_string(i));
    else if (mode == "secrets")
        sfm_diag::write("TESTE", "token=segredo-ficticio-XYZ&client_secret=CLIENTE-SECRETO Authorization: "
                                 "Bearer ACESSO-PRIVADO email=privado@example.test");
    else if (mode == "rotate")
        for (int i = 0; i < 12; ++i)
            sfm_diag::write("TESTE", "indice=" + std::to_string(i) + std::string(3500, 'x'));
    else if (mode == "parallel") {
        std::vector<std::thread> all;
        for (int j = 0; j < 4; ++j)
            all.emplace_back([j] {
                for (int i = 0; i < 30; ++i)
                    sfm_diag::write("THREAD", std::to_string(j) + ":" + std::to_string(i));
            });
        for (auto &t : all)
            t.join();
    } else
        sfm_diag::write("TESTE", "evento-ficticio");
    if (mode == "session-info") {
        auto s = sfm_diag::sessionInfo();
        if (s.version != "0.10.17" || s.build != "v0.10.17-ficticio" || s.id.empty() || s.startUtc.empty() ||
            s.currentUtc.empty() || s.offset.empty() || !s.active)
            return 9;
        std::cout << s.version << " " << s.build << " " << s.startUtc << " " << s.currentUtc << " " << s.id
                  << std::endl;
    }
    if (mode == "crash")
        std::_Exit(77);
#ifdef SFM_LOG_SESSIONS_V2
    if (mode == "normal")
        sfm_diag::testClock(1870000000, false, 0);
    if (!sfm_diag::endSession())
        return 3;
#endif
    return sfm_diag::lastErrorCode() ? 1 : 0;
}
