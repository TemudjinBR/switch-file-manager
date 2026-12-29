#pragma once
// Entrada determinística para executar o main.cpp real no host; não emula hardware.
#include "switch.h"
#include <chrono>
#include <functional>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
using u64 = uint64_t;
inline constexpr u64 HidNpadButton_A = 1ull << 0, HidNpadButton_B = 1ull << 1, HidNpadButton_X = 1ull << 2,
                     HidNpadButton_Y = 1ull << 3, HidNpadButton_L = 1ull << 6, HidNpadButton_R = 1ull << 7,
                     HidNpadButton_ZL = 1ull << 8, HidNpadButton_ZR = 1ull << 9,
                     HidNpadButton_StickL = 1ull << 4, HidNpadButton_StickR = 1ull << 5,
                     HidNpadButton_Plus = 1ull << 10, HidNpadButton_Minus = 1ull << 11,
                     HidNpadButton_Left = 1ull << 12, HidNpadButton_Up = 1ull << 13,
                     HidNpadButton_Right = 1ull << 14, HidNpadButton_Down = 1ull << 15,
                     HidNpadButton_StickLLeft = 1ull << 16, HidNpadButton_StickLRight = 1ull << 18,
                     HidNpadButton_StickRLeft = 1ull << 20, HidNpadButton_StickRUp = 1ull << 21,
                     HidNpadButton_StickRRight = 1ull << 22, HidNpadButton_StickRDown = 1ull << 23,
                     HidNpadButton_StickLUp = 1ull << 17, HidNpadButton_StickLDown = 1ull << 19;
inline constexpr int HidNpadStyleSet_NpadStandard = 1;
struct PadState {};
namespace host_input {
inline std::vector<u64> frames;
struct Touch {
    bool down = false;
    unsigned x = 0, y = 0;
};
inline std::vector<Touch> touches;
inline size_t position = 0;
inline std::function<void(size_t)> mutation;
inline u64 current = 0, previous = 0;
inline std::string text;
inline void reset() {
    frames.clear();
    touches.clear();
    position = 0;
    current = previous = 0;
    text.clear();
}
inline void tap(u64 key) { frames.insert(frames.end(), {0, key, 0}); }
} // namespace host_input
inline void padConfigureInput(int, int) {}
inline void padInitializeDefault(PadState *) {}
inline void padUpdate(PadState *) {
    if(host_input::mutation)host_input::mutation(host_input::position);
    host_input::previous = host_input::current;
    host_input::current =
        host_input::position < host_input::frames.size() ? host_input::frames[host_input::position++] : 0;
}
inline u64 padGetButtonsDown(PadState *) { return host_input::current & ~host_input::previous; }
inline u64 padGetButtons(PadState *) { return host_input::current; }
struct HidAnalogStickState {
    int x = 0, y = 0;
};
inline HidAnalogStickState padGetStickPos(PadState *, unsigned index) {
    const u64 h = host_input::current;
    return index == 0 ? HidAnalogStickState{int(bool(h & HidNpadButton_StickLRight)) * 32767 -
                                                int(bool(h & HidNpadButton_StickLLeft)) * 32767,
                                            int(bool(h & HidNpadButton_StickLUp)) * 32767 -
                                                int(bool(h & HidNpadButton_StickLDown)) * 32767}
                      : HidAnalogStickState{int(bool(h & HidNpadButton_StickRRight)) * 32767 -
                                                int(bool(h & HidNpadButton_StickRLeft)) * 32767,
                                            int(bool(h & HidNpadButton_StickRUp)) * 32767 -
                                                int(bool(h & HidNpadButton_StickRDown)) * 32767};
}
inline void appletSetMediaPlaybackState(bool) {}
inline void svcSleepThread(unsigned long long) {}
inline bool appletMainLoop() { return host_input::position < host_input::frames.size(); }
struct HidTouchScreenState {
    unsigned count = 0;
    struct {
        unsigned x = 0, y = 0;
    } touches[1];
};
inline void hidGetTouchScreenStates(HidTouchScreenState *p, int) {
    *p = {};
    if (host_input::position && host_input::position - 1 < host_input::touches.size()) {
        const auto &touch = host_input::touches[host_input::position - 1];
        p->count = touch.down ? 1 : 0;
        p->touches[0].x = touch.x;
        p->touches[0].y = touch.y;
    }
}
inline void hidInitializeTouchScreen() {}
inline u64 armGetSystemTick() {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
               std::chrono::steady_clock::now().time_since_epoch())
        .count();
}
inline u64 armTicksToNs(u64 v) { return v; }
struct SwkbdConfig {};
inline Result swkbdCreate(SwkbdConfig *, int) { return 0; }
inline void swkbdConfigMakePresetDefault(SwkbdConfig *) {}
inline void swkbdConfigMakePresetPassword(SwkbdConfig *) {}
inline void swkbdConfigSetGuideText(SwkbdConfig *, const char *) {}
inline void swkbdConfigSetInitialText(SwkbdConfig *, const char *) {}
inline void swkbdConfigSetStringLenMax(SwkbdConfig *, int) {}
inline Result swkbdShow(SwkbdConfig *, char *buf, size_t n) {
    std::strncpy(buf, host_input::text.c_str(), n - 1);
    return host_input::text.empty() ? 1 : 0;
}
inline void swkbdClose(SwkbdConfig *) {}
inline bool envHasNextLoad() { return false; }
inline Result envSetNextLoad(const char *, const char *) { return 1; }
inline unsigned R_MODULE(Result r) { return r & 511; }
inline unsigned R_DESCRIPTION(Result r) { return (r >> 9) & 8191; }
