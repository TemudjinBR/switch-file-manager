// Dois caminhos de hardware, porque o anel não é ligado do mesmo jeito:
//  - Joy-Con direito e Pro Controller: o controle repete sozinho o padrão
//    enviado pelo serviço hidsys;
//  - Switch Lite: não há controle separado. O LED fica num pino da placa
//    (GPIO, código 0x35000065, sistema 10.0.0+) e a pulsação é feita aqui,
//    ligando e desligando o pino numa thread.
#include "ui/home_led.h"
#include "sfm_diag.h"
#include <string>
#ifndef HOST_TEST
#include "core/worker.h"
#include <switch.h>
#include <atomic>
#include <cstdlib>
#endif

namespace sfm::ui::home_led {
namespace {

bool lit = false, refused = false;

void refuse(const char* step, unsigned code) {
    refused = true; // não insiste a cada quadro; a próxima abertura tenta de novo
    sfm_diag::event(sfm_diag::Level::Warning, "LED", "indisponivel", int(code), std::string("etapa=") + step);
}

#ifdef HOST_TEST
bool start() {
    if (!host.available) { refuse("teste", 1); return false; }
    ++host.started;
    return true;
}
void renew() {}
void stop() { ++host.stopped; }
#else
constexpr u64 kSecond = 1000000000ULL;
// O padrão se apaga sozinho depois disto: se o app travar, o LED não fica preso.
constexpr u64 kTimeout = 60 * kSecond, kRenew = 48 * kSecond;
constexpr u32 kLiteLed = 0x35000065, kReadWrite = 3;

bool lite = false;
HidsysUniquePadId pads[8];
s32 padCount = 0;
u64 armedAt = 0;
GpioPadSession pin;
pthread_t breather;
std::atomic<bool> breathing{false};

u64 now() { return armTicksToNs(armGetSystemTick()); }

Result sendPattern(const HidsysNotificationLedPattern& pattern, HidsysUniquePadId pad) {
    const Result rc = hidsysSetNotificationLedPatternWithTimeout(&pattern, pad, kTimeout);
    return R_SUCCEEDED(rc) ? rc : hidsysSetNotificationLedPattern(&pattern, pad); // 7.0.0 a 8.x
}

// Respiração de 1,6 s: 800 ms subindo, 800 ms descendo, sem fim.
Result armPads() {
    HidsysNotificationLedPattern pattern{};
    pattern.baseMiniCycleDuration = 0x4; // 50 ms por passo
    pattern.totalMiniCycles = 0x1;       // dois miniciclos
    pattern.startIntensity = 0x1;
    pattern.miniCycles[0].ledIntensity = 0xF;
    pattern.miniCycles[0].transitionSteps = 0xF;
    pattern.miniCycles[1].ledIntensity = 0x1;
    pattern.miniCycles[1].transitionSteps = 0xF;
    armedAt = now();
    Result last = 0;
    bool any = false;
    for (s32 i = 0; i < padCount; ++i) { // o Joy-Con esquerdo não tem HOME e recusa
        const Result rc = sendPattern(pattern, pads[i]);
        if (R_SUCCEEDED(rc)) any = true; else last = rc;
    }
    return any ? 0 : last;
}

bool startPads() {
    Result rc = hidsysInitialize();
    if (R_FAILED(rc)) { refuse("hidsys", rc); return false; }
    padCount = 0;
    for (HidNpadIdType id : {HidNpadIdType_Handheld, HidNpadIdType_No1}) {
        s32 found = 0;
        if (R_SUCCEEDED(hidsysGetUniquePadsFromNpad(id, pads + padCount, 4, &found)) && found > 0)
            padCount += found > 4 ? 4 : found;
    }
    rc = padCount ? armPads() : MAKERESULT(Module_Libnx, LibnxError_NotFound);
    if (R_SUCCEEDED(rc)) return true;
    hidsysExit();
    refuse(padCount ? "padrao" : "sem-controle", rc);
    return false;
}

void* breathe(void*) {
    sfm::leaveScreenCore();
    constexpr u64 cycle = 1600000000ULL, period = 2000000ULL; // 500 Hz: sem cintilação visível
    const u64 begin = now();
    while (breathing.load(std::memory_order_acquire)) {
        const u64 phase = (now() - begin) % cycle;
        const u64 level = (phase < cycle / 2 ? phase : cycle - phase) * 100 / (cycle / 2);
        const u64 on = period * level * level / 10000; // ao quadrado: a vista percebe como linear
        if (on > 20000) { gpioPadSetValue(&pin, GpioValue_High); svcSleepThread(s64(on)); }
        if (on + 20000 < period) { gpioPadSetValue(&pin, GpioValue_Low); svcSleepThread(s64(period - on)); }
    }
    gpioPadSetValue(&pin, GpioValue_Low);
    return nullptr;
}

bool startLite() {
    if (hosversionBefore(10, 0, 0)) { refuse("lite-sistema-antigo", 0); return false; }
    Result rc = gpioInitialize();
    if (R_FAILED(rc)) { refuse("lite-gpio", rc); return false; }
    rc = gpioOpenSession2(&pin, kLiteLed, kReadWrite);
    if (R_FAILED(rc)) { gpioExit(); refuse("lite-pino", rc); return false; }
    rc = gpioPadSetDirection(&pin, GpioDirection_Output);
    breathing.store(true, std::memory_order_release);
    if (R_FAILED(rc) || !sfm::startWorker(breather, breathe, nullptr)) {
        breathing.store(false, std::memory_order_release);
        gpioPadClose(&pin);
        gpioExit();
        refuse(R_FAILED(rc) ? "lite-direcao" : "lite-thread", rc);
        return false;
    }
    return true;
}

bool isLite() {
    SetSysProductModel model = SetSysProductModel_Invalid;
    if (R_FAILED(setsysInitialize())) return false;
    const Result rc = setsysGetProductModel(&model);
    setsysExit();
    return R_SUCCEEDED(rc) && model == SetSysProductModel_Hoag;
}

bool start() {
    lite = isLite();
    return lite ? startLite() : startPads();
}

void renew() {
    if (!lite && now() - armedAt > kRenew) armPads();
}

void stop() {
    if (lite) {
        breathing.store(false, std::memory_order_release);
        pthread_join(breather, nullptr);
        gpioPadClose(&pin);
        gpioExit();
        return;
    }
    const HidsysNotificationLedPattern none{}; // tudo zero = apagado
    for (s32 i = 0; i < padCount; ++i) sendPattern(none, pads[i]);
    hidsysExit();
}
#endif

} // namespace

bool pulse() {
    if (lit) { renew(); return true; }
    if (refused) return false;
    lit = start();
    if (lit) sfm_diag::write("LED", "etapa=pulsando");
    return lit;
}

void off() {
    if (!lit) return;
    lit = false;
    stop();
    sfm_diag::write("LED", "etapa=apagado");
}

} // namespace sfm::ui::home_led
