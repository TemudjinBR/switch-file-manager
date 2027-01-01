// Switch File Manager — camada de rede da loja (ver store/catalog.h).
// Fetcher com costura de teste: testes de host usam servidor HTTP local
// (sem internet); o fetcher real usa sockets simples no HOST_TEST e o
// serviço SSL do libnx para https no NRO (mesmo padrão do gdrive.cpp).
#pragma once

#include "store/catalog.h"

#include <functional>
#include <string>
#include <vector>

namespace sfm::store {

// url → body. Retorna false + err em falha. (Costura de teste.)
using FetchFn = std::function<bool(const std::string& url, std::string& body, std::string& err)>;

struct NetOptions {
    std::string language = "pt";    // idioma SFM → arquivo do catálogo
    std::string cacheDir;           // vazio → kCacheDir + "/store"
    FetchFn fetch;                  // vazio → httpFetch real
    int timeoutMs = 15000;
    bool allowNetwork = true;       // false = só cache (modo offline)
    bool needGames = true;          // false = manifest+arquivos sem parsear os
                                     // jogos (caminho rápido com índice em cache)
    std::vector<std::string> mirrors; // URLs base (terminam em '/'); vazio → GitLab/GitVerse
};

struct CatalogState {
    std::vector<StoreGame> games;
    std::string catalogHash;    // sha256 do arquivo do catálogo (manifest)
    std::string manifestVersion;  // versão do manifest em uso ("" = desconhecida)
    std::string catalogFile;      // arquivo em uso (PT_BR_catalog.json etc.)
    std::string sourceUrl;        // espelho que respondeu por último
    bool fromCache = false;       // rede falhou mas o cache salvou (ou offline)
};

// sha256 (hex minúsculo) de bytes — verificação do manifest do catálogo.
std::string sha256Hex(const std::string& data);

// Fetcher real: GET com até 3 redirecionamentos; https no NRO via SSL libnx.
// statusOut (opcional) recebe o último status HTTP (0 = sem resposta).
bool httpFetch(const std::string& url, std::string& body, std::string& err, int timeoutMs,
               int* statusOut = nullptr);

// Fluxo: manifest → compara sha256 por arquivo → baixa só o que mudou →
// valida hash → grava cache → parseia o catálogo. Se a rede falhar e o
// cache existir, volta com fromCache=true (melhor esforço).
bool refreshCatalog(const NetOptions& opts, CatalogState& state, std::string& err);

} // namespace sfm::store