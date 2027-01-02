// Switch File Manager — threads de trabalho: a tela continua respondendo.
#pragma once

#include <pthread.h>
#if defined(__SWITCH__) && !defined(HOST_TEST)
#include <switch.h>
#endif

namespace sfm {

// Inicia uma thread com pilha para rede, SSL e leitura do catálogo.
inline bool startWorker(pthread_t& thread, void* (*entry)(void*), void* arg) {
    pthread_attr_t attr;
    if (pthread_attr_init(&attr) != 0) return false;
    const bool ok = pthread_attr_setstacksize(&attr, 512 * 1024) == 0 && pthread_create(&thread, &attr, entry, arg) == 0;
    pthread_attr_destroy(&attr);
    return ok;
}

// Chamada pela própria thread: passa para outro núcleo. As threads da libnx
// nascem no núcleo da tela com prioridade menor e só andariam nas folgas dela.
// Se o sistema recusar, tudo continua funcionando no núcleo original.
inline void leaveScreenCore() {
#if defined(__SWITCH__) && !defined(HOST_TEST)
    svcSetThreadCoreMask(CUR_THREAD_HANDLE, 1, 1u << 1);
#endif
}

} // namespace sfm
