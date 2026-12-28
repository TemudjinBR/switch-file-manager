// Switch File Manager — instalação pelo cabo USB (protocolo USB do
// Tinfoil/Awoo, o mesmo do NS-USBloader e do NS-USBloader Mobile). Escrito
// para o SFM a partir da descrição do protocolo:
//   remetente -> Switch: "TUL0", u32 tamanho da lista, 8 bytes de preenchimento,
//                       lista de nomes separada por '\n';
//   Switch -> remetente: cabeçalho "TUC0" (0x20 bytes, cmd 1 = trecho de
//                       arquivo) + {u64 tamanho, u64 início, u64 tamanho do
//                       nome, u64 0} + nome; resposta: cabeçalho de 0x20 bytes
//                       e os dados; cmd 0 = fim.
// Sem exceções.
#include "games/game_install.h"

#include <cstdlib>
#include <cstring>
#include <malloc.h>
#include <memory>

#include <switch.h>

extern "C" {
#include "usb_comms_tinleaf.h"
}

namespace sfm::games {
namespace {
constexpr u32 kListMagic = 0x304C5554;    // "TUL0"
constexpr u32 kCommandMagic = 0x30435554; // "TUC0"
constexpr u64 kWaitStep = 500000000ULL;   // 0,5 s
constexpr u64 kDataTimeout = 30000000000ULL; // 30 s sem dados = falha
constexpr size_t kChunk = 0x100000;       // 1 MiB

struct CommandHeader {
    u32 magic;
    u8 type;
    u8 padding[3];
    u32 command;
    u64 dataSize;
    u8 reserved[0xC];
} __attribute__((packed));
static_assert(sizeof(CommandHeader) == 0x20, "cabeçalho USB deve ter 0x20 bytes");

struct RangeRequest {
    u64 size, offset, nameLength, padding;
};

bool g_open = false;

struct AlignedBuffer {
    u8* data;
    explicit AlignedBuffer(size_t size) : data(static_cast<u8*>(memalign(0x1000, size))) {}
    ~AlignedBuffer() { free(data); }
};

bool readAll(void* out, size_t size, u64 timeout) {
    u8* dst = static_cast<u8*>(out);
    for (size_t done = 0; done < size;) {
        const size_t n = tinleaf_usbCommsRead(dst + done, size - done, timeout);
        if (n == 0) return false;
        done += n;
    }
    return true;
}
bool writeAll(const void* in, size_t size) {
    const u8* src = static_cast<const u8*>(in);
    for (size_t done = 0; done < size;) {
        const size_t n = tinleaf_usbCommsWrite(src + done, size - done, 5000000000ULL);
        if (n == 0) return false;
        done += n;
    }
    return true;
}
bool sendCommand(u32 command, u64 dataSize) {
    AlignedBuffer buffer(sizeof(CommandHeader));
    if (!buffer.data) return false;
    CommandHeader header{};
    header.magic = kCommandMagic;
    header.type = 0; // pedido
    header.command = command;
    header.dataSize = dataSize;
    memcpy(buffer.data, &header, sizeof header);
    return writeAll(buffer.data, sizeof header);
}
u32 usbState() {
    UsbState state = UsbState_Detached;
    usbDsGetState(&state);
    return u32(state);
}
} // namespace

bool usbWaitList(std::vector<std::string>& names, const std::function<bool(const std::string&)>& keepWaiting,
                 std::string& error) {
    names.clear();
    usbFinish();
    const Result rc = tinleaf_usbCommsInitialize();
    if (R_FAILED(rc)) { error = "Não foi possível iniciar o USB do Switch (código 0x" + std::to_string(rc) + ")."; return false; }
    g_open = true;
    AlignedBuffer header(0x10);
    if (!header.data) { error = "Sem memória."; usbFinish(); return false; }
    for (;;) {
        const bool connected = usbState() == 5; // UsbState_Configured
        const std::string status = connected
            ? "Cabo conectado. No celular, abra o NS-USBloader Mobile, escolha Awoo/Tinfoil (USB), selecione os jogos e envie.\nB cancela."
            : "Ligue o Switch ao celular com o cabo USB-C e o adaptador OTG.\nB cancela.";
        if (!keepWaiting(status)) { error = "Cancelado."; usbFinish(); return false; }
        if (!connected) { svcSleepThread(kWaitStep); continue; }
        if (tinleaf_usbCommsRead(header.data, 0x10, kWaitStep) != 0x10) continue;
        u32 magic = 0, listSize = 0;
        memcpy(&magic, header.data, 4);
        memcpy(&listSize, header.data + 4, 4);
        if (magic != kListMagic || listSize == 0 || listSize > (1u << 20)) { error = "O celular mandou uma lista inválida."; usbFinish(); return false; }
        AlignedBuffer list((listSize + 0xFFF) & ~size_t(0xFFF));
        if (!list.data || !readAll(list.data, listSize, 10000000000ULL)) { error = "A lista de jogos não chegou pelo cabo."; usbFinish(); return false; }
        const std::string text(reinterpret_cast<char*>(list.data), listSize);
        size_t start = 0;
        while (start <= text.size()) {
            size_t end = text.find('\n', start);
            if (end == std::string::npos) end = text.size();
            std::string line = text.substr(start, end - start);
            while (!line.empty() && (line.back() == '\r' || line.back() == '\0')) line.pop_back();
            if (!line.empty()) names.push_back(line);
            start = end + 1;
        }
        if (names.empty()) { error = "A lista de jogos veio vazia."; usbFinish(); return false; }
        return true;
    }
}

RemoteSource usbSource(const std::string& name) {
    RemoteSource source;
    const size_t slash = name.find_last_of("/\\");
    source.name = slash == std::string::npos ? name : name.substr(slash + 1);
    // O protocolo não informa o tamanho; o progresso mostra só os bytes recebidos.
    source.size = [](std::uint64_t& size, std::string&) { size = 0; return true; };
    source.read = [name](std::uint64_t first, std::uint64_t last,
                         const std::function<bool(const std::uint8_t*, std::size_t)>& sink, std::string& error) {
        if (!g_open) { error = "USB fechado."; return false; }
        const u64 size = last - first + 1;
        if (!sendCommand(1, sizeof(RangeRequest) + name.size())) { error = "O cabo USB parou de responder."; return false; }
        AlignedBuffer request((sizeof(RangeRequest) + name.size() + 0xFFF) & ~size_t(0xFFF));
        if (!request.data) { error = "Sem memória."; return false; }
        RangeRequest range{size, first, name.size(), 0};
        memcpy(request.data, &range, sizeof range);
        memcpy(request.data + sizeof range, name.data(), name.size());
        if (!writeAll(request.data, sizeof range + name.size())) { error = "O cabo USB parou de responder."; return false; }
        AlignedBuffer response(sizeof(CommandHeader));
        if (!response.data || !readAll(response.data, sizeof(CommandHeader), kDataTimeout)) {
            error = "O celular não respondeu pelo cabo USB."; return false;
        }
        CommandHeader header{};
        memcpy(&header, response.data, sizeof header);
        if (header.magic != kCommandMagic || header.dataSize != size) { error = "Resposta inválida pelo cabo USB."; return false; }
        AlignedBuffer chunk(kChunk);
        if (!chunk.data) { error = "Sem memória."; return false; }
        for (u64 done = 0; done < size;) {
            const size_t want = size - done < kChunk ? size_t(size - done) : kChunk;
            if (!readAll(chunk.data, want, kDataTimeout)) { error = "A transferência pelo cabo USB parou."; return false; }
            done += want;
            // Interromper no meio deixa o remetente desalinhado: só no fim da instalação.
            if (!sink(chunk.data, want)) { error = "Interrompido."; return false; }
        }
        return true;
    };
    source.retryable = []() { return false; };
    return source;
}

void usbFinish() {
    if (!g_open) return;
    if (usbState() == 5) sendCommand(0, 0);
    tinleaf_usbCommsExit();
    g_open = false;
}
} // namespace sfm::games
