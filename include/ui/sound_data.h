// Switch File Manager — som ao terminar a instalação (como os sons do TinWoo):
// toque gerado pelo app ou WAV do usuário em
// sdmc:/switch/SwitchFileManager/sons/sucesso.wav e erro.wav.
// Tudo em PCM 16 bits, 48 kHz, estéreo. Sem libnx: testável no host.
#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace sfm::sound {

inline constexpr int kRate = 48000;
inline constexpr double kMaxSeconds = 10.0;

// Notas curtas com ataque e queda suaves (sem estalo).
inline std::vector<int16_t> chime(bool success) {
    struct Note { double hz, seconds; };
    const std::vector<Note> notes = success ? std::vector<Note>{{659.25, 0.12}, {880.0, 0.26}}
                                            : std::vector<Note>{{329.63, 0.18}, {220.0, 0.32}};
    std::vector<int16_t> pcm;
    for (const auto& note : notes) {
        const int frames = int(note.seconds * kRate);
        for (int i = 0; i < frames; ++i) {
            const double t = double(i) / kRate;
            const double attack = std::min(1.0, t / 0.008);
            const double release = std::exp(-4.0 * t / note.seconds);
            const double v = std::sin(2 * M_PI * note.hz * t) * 0.32 * attack * release;
            const int16_t s = int16_t(v * 32767);
            pcm.push_back(s);
            pcm.push_back(s);
        }
    }
    return pcm;
}

inline uint32_t le32(const uint8_t* p) { return p[0] | (p[1] << 8) | (p[2] << 16) | (uint32_t(p[3]) << 24); }
inline uint16_t le16(const uint8_t* p) { return uint16_t(p[0] | (p[1] << 8)); }

// WAV PCM 16 bits, mono ou estéreo, qualquer taxa: devolve 48 kHz estéreo.
// Vazio se o arquivo não servir.
inline std::vector<int16_t> decodeWav(const std::vector<uint8_t>& file) {
    std::vector<int16_t> out;
    if (file.size() < 44 || std::memcmp(file.data(), "RIFF", 4) || std::memcmp(file.data() + 8, "WAVE", 4)) return out;
    uint16_t format = 0, channels = 0, bits = 0;
    uint32_t rate = 0;
    const uint8_t* data = nullptr;
    size_t dataSize = 0;
    for (size_t pos = 12; pos + 8 <= file.size();) {
        const uint32_t size = le32(file.data() + pos + 4);
        const uint8_t* body = file.data() + pos + 8;
        const size_t avail = file.size() - pos - 8;
        if (!std::memcmp(file.data() + pos, "fmt ", 4) && size >= 16 && avail >= 16) {
            format = le16(body); channels = le16(body + 2); rate = le32(body + 4); bits = le16(body + 14);
        } else if (!std::memcmp(file.data() + pos, "data", 4)) {
            data = body;
            dataSize = size < avail ? size : avail;
            break;
        }
        if (size > avail) break;
        pos += 8 + size + (size & 1);
    }
    if (format != 1 || bits != 16 || (channels != 1 && channels != 2) || rate < 8000 || rate > 192000 || !data) return out;
    const size_t frames = dataSize / (2u * channels);
    const size_t outFrames = size_t(double(frames) * kRate / rate);
    if (!frames || double(outFrames) > kMaxSeconds * kRate) return out;
    out.reserve(outFrames * 2);
    auto sample = [&](size_t frame, int ch) {
        if (frame >= frames) frame = frames - 1;
        return int16_t(le16(data + (frame * channels + (channels == 2 ? ch : 0)) * 2));
    };
    for (size_t i = 0; i < outFrames; ++i) {
        const double src = double(i) * rate / kRate;
        const size_t a = size_t(src);
        const double f = src - double(a);
        for (int ch = 0; ch < 2; ++ch)
            out.push_back(int16_t(sample(a, ch) * (1 - f) + sample(a + 1, ch) * f));
    }
    return out;
}

} // namespace sfm::sound
