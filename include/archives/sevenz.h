// 7z: ler e extrair (LZMA SDK de Igor Pavlov, domínio público, em third_party/lzma).
// Extração em fluxo: o bloco sólido nunca é carregado inteiro na memória.
#pragma once
#include <stdint.h>
#include <string>

#include "zipx.h"  // zx::Progress (mesma ponte de progresso do ZIP)

namespace sfm::sevenz {

enum class Status {
    Ok,
    NeedPassword,   // o cabeçalho é protegido e nenhuma senha foi dada
    WrongPassword,  // a senha não confere (ou o arquivo está danificado)
    Unsupported,    // método de compressão que este app não lê
    NoMemory,       // dicionário maior que a memória disponível agora
    Corrupt,        // arquivo danificado ou cortado
    IoError,        // falha ao ler o arquivo ou gravar no cartão
    Cancelled,
};

struct Info {
    uint64_t totalBytes = 0;    // soma dos arquivos descompactados
    uint64_t maxFileBytes = 0;  // maior arquivo (limite de 4 GiB do FAT32)
    uint32_t files = 0;
    uint32_t dirs = 0;
    bool encrypted = false;        // algum dado é protegido por senha
    bool headerEncrypted = false;  // até a lista de nomes é protegida
    bool supported = true;         // todos os blocos usam métodos que o app lê
    std::string unsupported;       // nome do método que impede a extração
    uint64_t dictionaryBytes = 0;  // maior dicionário LZMA/LZMA2 (memória necessária)
};

bool isSevenZipName(const std::string& name);

// password vazio = sem senha. Não guarda a senha depois de voltar.
Status inspect(const std::string& path, const std::string& password, Info& out, std::string& error);

// Confere a senha decodificando o começo do primeiro bloco protegido.
Status checkPassword(const std::string& path, const std::string& password, std::string& error);

// Extrai para destDir NOVO (recusa destino existente), como o ZIP: cada arquivo
// é gravado como .sfm-part e só ganha o nome no fim. skipped = itens com
// caminho inseguro. createdDestination informa posse da pasta para a UI.
Status extract(const std::string& path, const std::string& destDir, const std::string& password,
               zx::Progress* progress, int& skipped, std::string& error, bool* createdDestination = nullptr);

}  // namespace sfm::sevenz
