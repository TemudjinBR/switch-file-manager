#pragma once
#include <string>

namespace sfm::updates {

// Esta fase NAO altera o destino de rede: somente o contrato legado esta
// conectado ao servico. Um espelho futuro requer aprovacao explicita.
inline bool completeSha40(const std::string &value) {
    if (value.size() != 40 || value == std::string(40, '0'))
        return false;
    for (char c : value)
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f')))
            return false;
    return true;
}
inline bool legacyReleaseIdentityMatches(const std::string &sourceCommit,
                                         const std::string &releaseTarget) {
    return completeSha40(sourceCommit) && releaseTarget == sourceCommit;
}

// Separacao futura: SHA da fonte nao se confunde com o SHA da distribuicao.
// Nao invocada pelo servico atual. Sem origem explicitamente aprovada,
// a validacao falha fechada.
inline bool mirrorReleaseIdentityMatches(const std::string &sourceCommit,
                                         const std::string &distributionCommit,
                                         const std::string &releaseTarget,
                                         const std::string &manifestRepository,
                                         const std::string &approvedRepository,
                                         bool distributionEnabled) {
    return distributionEnabled && !approvedRepository.empty() &&
           manifestRepository == approvedRepository &&
           completeSha40(sourceCommit) && completeSha40(distributionCommit) &&
           sourceCommit != distributionCommit &&
           releaseTarget == distributionCommit;
}

} // namespace sfm::updates
