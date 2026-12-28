// Switch File Manager — pontos de contato entre o motor de instalação importado
// (Tinfoil/TinWoo) e a interface do SFM. Escrito para o SFM.
#pragma once
#include <cstdint>
#include <string>

namespace sfm::install::hooks {
struct Options {
    bool validateNCAs = true;   // conferir a assinatura do cabeçalho de cada NCA
    bool fixTicket = false;     // converter ticket temporário em permanente
};
const Options& options();
// Assinatura NCA não confere: true = instalar mesmo assim.
bool confirmInvalidSignature(const std::string& ncaId);
// O pacote não tem ticket (.tik); a instalação continua.
void warnTicketMissing();
// Bytes lidos do arquivo de origem. Lança exceção se o usuário cancelou.
void reportBytes(std::uint64_t bytes, const std::string& item);
// Depois de uma falha de leitura remota: espera a rede e devolve true para
// tentar de novo do mesmo ponto; false quando as tentativas acabaram.
// Lança exceção se o usuário cancelou durante a espera.
bool waitToRetry(unsigned attempt, const std::string& error);
} // namespace sfm::install::hooks
