// Switch File Manager — "Instalar pelo navegador do celular": o Switch abre uma
// página na rede local (porta 8080) e o celular manda os jogos por ela, sem
// outro app. Os arquivos vão para uma pasta do microSD e depois são
// instalados. Sem exceções.
#pragma once
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace sfm::web {

struct ReceiveStatus {
    std::string address;               // http://IP:porta
    std::string current;               // arquivo chegando agora
    std::uint64_t done = 0, total = 0; // bytes do arquivo atual
    std::vector<std::string> received; // nomes já recebidos
    std::vector<std::string> links;    // links colados na página (modo Adicionar)
};

// Fica recebendo até `keepWaiting` devolver falso (B no Switch). Preenche
// `received` com os caminhos completos dos arquivos que chegaram inteiros.
// gamesOnly=false aceita qualquer arquivo e links (assistente "Adicionar arquivos").
// O endereço leva uma senha curta no caminho (http://IP:porta/<senha>/);
// pedidos sem ela recebem 403.
bool receiveGames(const std::string& folder, const std::function<bool(const ReceiveStatus&)>& keepWaiting,
                  std::vector<std::string>& received, std::string& error, bool gamesOnly = true,
                  std::vector<std::string>* links = nullptr, bool listing = false);
// Insere o lote inteiro ou nenhum item. Até 20 links por sessão.
bool enqueueLinks(const std::string& body, std::vector<std::string>& queue, bool listing = false);
// Link aceito da página: http(s) ou magnet, sem espaços nem caracteres de controle, até 4 KiB.
bool safeLink(const std::string& raw);

// Nome seguro para gravar: só o último componente, sem caracteres de controle,
// e, com gamesOnly, só jogos NSP/NSZ/XCI/XCZ. Vazio se recusado.
std::string safeUploadName(const std::string& raw, bool gamesOnly = true);
std::string percentDecode(const std::string& raw);

} // namespace sfm::web
