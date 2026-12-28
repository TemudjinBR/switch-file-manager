// Switch File Manager — som de fim de instalação pelo audout do Switch.
#include "ui/install_sound.h"
#include "ui/sound_data.h"

#include <cstdio>
#include <cstdlib>
#include <malloc.h>

#include <switch.h>

namespace sfm::sound {
namespace {
std::vector<int16_t> customSound(bool success) {
    const char* path = success ? "sdmc:/switch/SwitchFileManager/sons/sucesso.wav"
                               : "sdmc:/switch/SwitchFileManager/sons/erro.wav";
    FILE* f = fopen(path, "rb");
    if (!f) return {};
    std::vector<uint8_t> data;
    uint8_t buf[16384];
    size_t n;
    while ((n = fread(buf, 1, sizeof buf, f)) > 0 && data.size() < 4u * 1024 * 1024) data.insert(data.end(), buf, buf + n);
    fclose(f);
    return decodeWav(data);
}
} // namespace

void playInstallResult(bool success) {
    std::vector<int16_t> pcm = customSound(success);
    if (pcm.empty()) pcm = chime(success);
    const size_t bytes = pcm.size() * sizeof(int16_t);
    const size_t aligned = (bytes + 0xFFF) & ~size_t(0xFFF);
    void* buffer = memalign(0x1000, aligned);
    if (!buffer) return;
    memset(buffer, 0, aligned);
    memcpy(buffer, pcm.data(), bytes);
    if (R_SUCCEEDED(audoutInitialize())) {
        if (R_SUCCEEDED(audoutStartAudioOut())) {
            AudioOutBuffer out{};
            out.next = nullptr;
            out.buffer = buffer;
            out.buffer_size = aligned;
            out.data_size = bytes;
            out.data_offset = 0;
            AudioOutBuffer* released = nullptr;
            audoutPlayBuffer(&out, &released);
            audoutStopAudioOut();
        }
        audoutExit();
    }
    free(buffer);
}
} // namespace sfm::sound
