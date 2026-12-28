#pragma once
// Instalação de jogos (NSP, NSZ, XCI, XCZ) a partir do microSD.
// Interface sem exceções: o motor importado roda isolado em game_install.cpp.
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <functional>
#include <string>

namespace sfm::games {
enum class Destination { SdCard, Console };

struct Progress {
    std::string item;          // arquivo interno em instalação (NCA)
    std::uint64_t done = 0;    // bytes lidos do pacote
    std::uint64_t total = 0;   // tamanho do pacote
};

struct Callbacks {
    std::function<bool(const Progress&)> progress;                 // false = cancelar
    std::function<bool(const std::string& ncaId)> confirmInvalidSignature; // true = instalar mesmo assim
    std::function<void()> ticketMissing;
};

struct Options {
    bool validateNCAs = true;
    bool fixTicket = false;
    bool ignoreRequiredFirmware = false;
};

struct Outcome {
    bool ok = false;
    bool cancelled = false;
    std::string error;
};

// Extensão suportada (sem diferenciar maiúsculas).
inline bool isInstallable(const std::string& name) {
    if (name.size() < 4) return false;
    std::string ext = name.substr(name.size() - 4);
    std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return char(std::tolower(c)); });
    return ext == ".nsp" || ext == ".nsz" || ext == ".xci" || ext == ".xcz";
}
Outcome install(const std::string& path, Destination destination, const Options& options, const Callbacks& callbacks);
} // namespace sfm::games
