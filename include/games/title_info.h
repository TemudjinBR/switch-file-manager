// Switch File Manager — identificação de jogo, atualização e DLC pelo nome do
// arquivo ([0100…] e [v…]) ou pelo ticket dentro do NSP. Sem libnx: testável
// no host.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace sfm::games {

enum class TitleKind { Unknown, Base, Update, Dlc };

struct TitleRef {
    std::uint64_t id = 0;      // 0 = não identificado
    std::uint64_t baseId = 0;  // jogo ao qual pertence
    std::uint32_t version = 0;
    bool versionKnown = false;
    TitleKind kind = TitleKind::Unknown;
};

// Classifica um ID de título: ...000 = jogo, ...800 = atualização, o resto = DLC.
TitleRef classifyTitleId(std::uint64_t id);
// Lê "[0100ABCD12345000]" e "[v65536]" do nome. Sem ID, usa só "[UPD]"/"[DLC]".
TitleRef parseTitleName(const std::string& fileName);
// "<32 hex>.tik" -> os 16 primeiros dígitos (ID do título); 0 se não for ticket.
std::uint64_t titleIdFromTicketName(const std::string& entryName);
// Lê o cabeçalho PFS0 (NSP/NSZ) e procura o ticket. Falso se não achar.
bool peekTicketTitleId(const std::string& path, std::uint64_t& id);
// Nome + ticket: o que der para descobrir sem instalar.
TitleRef identifyPackage(const std::string& path, const std::string& fileName);
// Ordem de instalação: jogos (e não identificados) primeiro, depois
// atualizações, depois DLCs; mantém a ordem original dentro de cada grupo.
std::vector<std::size_t> installOrder(const std::vector<TitleRef>& titles);
std::string formatTitleId(std::uint64_t id);

} // namespace sfm::games
