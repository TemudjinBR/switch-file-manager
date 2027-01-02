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

// sha256 (hex minúsculo) de bytes — verificação do manifest do catálogo.
std::string sha256Hex(const std::string& data);

// Extras de um pedido: andamento (devolver false cancela), status HTTP (0 = sem
// resposta) e a espera pedida pelo servidor em Retry-After (segundos, 0 = nada).
struct FetchHooks {
    std::function<bool(uint64_t received, uint64_t total)> progress;
    int* status = nullptr;
    int* retryAfter = nullptr;
};

// Fetcher real: GET com até 3 redirecionamentos; https no NRO via SSL libnx.
// Pode ser chamado por mais de uma thread ao mesmo tempo.
bool httpFetch(const std::string& url, std::string& body, std::string& err, int timeoutMs,
               const FetchHooks& hooks = {});

} // namespace sfm::store
