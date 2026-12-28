#pragma once
// Instalação de jogos (NSP, NSZ, XCI, XCZ) a partir do microSD.
// Interface sem exceções: o motor importado roda isolado em game_install.cpp.
#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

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
    // Origem remota sem conexão: mostra o texto e espera. false = cancelar.
    std::function<bool(const std::string& status)> waiting;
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
// Origem remota (Google Drive, link da internet). Funções sem exceções.
struct RemoteSource {
    std::string name;  // nome mostrado na tela
    // Tamanho total do pacote em bytes.
    std::function<bool(std::uint64_t& size, std::string& error)> size;
    // Lê o intervalo [first, last] (inclusivo) em ordem, entregando os bytes ao sink.
    // O sink devolve false para interromper; read então devolve false.
    std::function<bool(std::uint64_t first, std::uint64_t last,
                       const std::function<bool(const std::uint8_t*, std::size_t)>& sink, std::string& error)> read;
    // A última falha de read pode passar tentando de novo (queda de rede)? Vazio = sim.
    std::function<bool()> retryable;
    // Nome do arquivo informado pela origem depois de size() (vazio = desconhecido).
    std::function<std::string()> fileName;
};

inline bool isInstallable(const std::string& name) {
    if (name.size() < 4) return false;
    std::string ext = name.substr(name.size() - 4);
    std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return char(std::tolower(c)); });
    return ext == ".nsp" || ext == ".nsz" || ext == ".xci" || ext == ".xcz";
}
Outcome install(const std::string& path, Destination destination, const Options& options, const Callbacks& callbacks);
// O tipo (NSP/NSZ ou XCI/XCZ) é reconhecido pelo conteúdo, não pelo nome.
Outcome installRemote(const RemoteSource& source, Destination destination, const Options& options, const Callbacks& callbacks);

// Link para instalação: aceita http/https; links de compartilhamento do Google
// Drive e do Dropbox viram links de download direto. Vazio = link inválido.
std::string normalizeLink(const std::string& link);
// Endereço de servidor na rede local: sem protocolo, usa o comum (sem cadeado).
std::string normalizeServerAddress(const std::string& raw);
// Origem HTTP(S) para installRemote (libcurl, segue redirecionamentos).
RemoteSource httpSource(const std::string& url);
// ---- Rede local
// Links de jogos (.nsp/.nsz/.xci/.xcz) numa página de listagem de pasta de um
// servidor HTTP (ex.: app de servidor no celular), já como endereços completos.
std::vector<std::string> parseListing(const std::string& html, const std::string& base);
// Último trecho do caminho do link, decodificado (%20 vira espaço).
std::string linkFileName(const std::string& url);
// Baixa a página do endereço e devolve os links de jogos dela.
bool fetchListing(const std::string& url, std::vector<std::string>& links, std::string& error);
// Protocolo de rede do Tinfoil/Awoo (porta 2000), usado pelo NS-USBloader e
// pelo NS-USBloader Mobile: espera o celular/PC mandar a lista de links.
// keepWaiting recebe o texto de estado (com o IP do Switch); false = cancelar.
bool netWaitUrls(std::vector<std::string>& urls, const std::function<bool(const std::string&)>& keepWaiting,
                 std::string& error);
void netFinish(); // avisa o remetente que terminou e fecha a conexão

// ---- Cabo USB (protocolo USB do Tinfoil/Awoo, NS-USBloader Mobile no Android)
bool usbWaitList(std::vector<std::string>& names, const std::function<bool(const std::string&)>& keepWaiting,
                 std::string& error);
RemoteSource usbSource(const std::string& name);
void usbFinish(); // avisa o remetente que terminou e libera o USB

// ---- HD externo (libusbhsfs, FAT32/exFAT)
struct UsbDrive { std::string mount, label; };
bool usbDrivesOpen(std::vector<UsbDrive>& drives, const std::function<bool(const std::string&)>& keepWaiting,
                   std::string& error);
void usbDrivesClose();

// Endereço de confirmação da página de aviso do Google Drive para arquivos
// grandes (formulário download-form). Vazio se a página não é esse aviso.
std::string confirmationLink(const std::string& page, const std::string& base);
} // namespace sfm::games
