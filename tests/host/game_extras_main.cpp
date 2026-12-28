// Teste de host: identificação de jogo/atualização/DLC e "Liberar espaço".
#include "games/title_info.h"
#include "storage/space_cleanup.h"
#include "ui/sound_data.h"

#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <cstdio>
#include <fstream>
#include <string>
#include <sys/stat.h>
#include <vector>

using namespace sfm::games;

static void write(const std::string& path, size_t size) {
    std::ofstream out(path, std::ios::binary);
    std::string data(size, 'x');
    out.write(data.data(), std::streamsize(data.size()));
}

static void writePfs0(const std::string& path, const std::vector<std::string>& names) {
    std::string strings;
    std::vector<uint32_t> offsets;
    for (const auto& n : names) { offsets.push_back(uint32_t(strings.size())); strings += n; strings += '\0'; }
    std::string out = "PFS0";
    auto u32 = [&](uint32_t v) { for (int i = 0; i < 4; ++i) out += char((v >> (8 * i)) & 0xFF); };
    u32(uint32_t(names.size())); u32(uint32_t(strings.size())); u32(0);
    for (size_t i = 0; i < names.size(); ++i) {
        for (int k = 0; k < 16; ++k) out += '\0';
        u32(offsets[i]); u32(0);
    }
    out += strings;
    std::ofstream(path, std::ios::binary) << out;
}

int main(int argc, char** argv) {
    assert(argc == 2);
    const std::string dir = argv[1];
    // Classificação pelo ID.
    auto base = classifyTitleId(0x0100ABCD12340000ull);
    assert(base.kind == TitleKind::Base && base.baseId == 0x0100ABCD12340000ull);
    auto upd = classifyTitleId(0x0100ABCD12340800ull);
    assert(upd.kind == TitleKind::Update && upd.baseId == 0x0100ABCD12340000ull);
    auto dlc = classifyTitleId(0x0100ABCD12341003ull);
    assert(dlc.kind == TitleKind::Dlc && dlc.baseId == 0x0100ABCD12340000ull);
    assert(classifyTitleId(0x0005000012340000ull).id == 0);
    // Nomes no padrão comum.
    auto n1 = parseTitleName("Jogo Legal [0100ABCD12340800][v393216].nsp");
    assert(n1.kind == TitleKind::Update && n1.versionKnown && n1.version == 393216 && n1.baseId == 0x0100ABCD12340000ull);
    auto n2 = parseTitleName("Jogo Legal [0100abcd12341001] [DLC].nsz");
    assert(n2.kind == TitleKind::Dlc && !n2.versionKnown);
    auto n3 = parseTitleName("Jogo sem id [UPD].nsp");
    assert(n3.id == 0 && n3.kind == TitleKind::Update);
    auto n4 = parseTitleName("Jogo [v0] [0100ABCD12340000].xci");
    assert(n4.kind == TitleKind::Base && n4.versionKnown && n4.version == 0);
    assert(parseTitleName("Jogo [0100ABCD1234000].nsp").id == 0); // 15 dígitos
    // Ticket dentro do NSP.
    assert(titleIdFromTicketName("0100ABCD123408000000000000000005.tik") == 0x0100ABCD12340800ull);
    assert(titleIdFromTicketName("0100ABCD123408000000000000000005.cert") == 0);
    writePfs0(dir + "/semnome.nsp", {"abc.nca", "0100abcd123410020000000000000005.tik", "x.cert"});
    uint64_t id = 0;
    assert(peekTicketTitleId(dir + "/semnome.nsp", id) && id == 0x0100ABCD12341002ull);
    auto pk = identifyPackage(dir + "/semnome.nsp", "semnome.nsp");
    assert(pk.kind == TitleKind::Dlc && pk.baseId == 0x0100ABCD12340000ull);
    write(dir + "/lixo.nsp", 100);
    assert(!peekTicketTitleId(dir + "/lixo.nsp", id));
    // Ordem: jogos, atualizações, DLCs.
    std::vector<TitleRef> list = {n2, n1, base, n3, TitleRef{}};
    auto order = installOrder(list);
    assert((order == std::vector<size_t>{2, 4, 1, 3, 0}));
    assert(formatTitleId(0x0100ABCD12340800ull) == "0100ABCD12340800");

    // Liberar espaço.
    const std::string root = dir + "/sd";
    mkdir(root.c_str(), 0755);
    mkdir((root + "/Jogos").c_str(), 0755);
    mkdir((root + "/Jogos/Sub").c_str(), 0755);
    mkdir((root + "/Nintendo").c_str(), 0755);
    mkdir((root + "/Nintendo/Contents").c_str(), 0755);
    mkdir((root + "/Nintendo/Contents/placehld").c_str(), 0755);
    mkdir((root + "/.Trashes").c_str(), 0755);
    write(root + "/Jogos/grande.nsp", 50000);
    write(root + "/Jogos/Sub/medio.nsp", 20000);
    write(root + "/Jogos/baixando.nsp.sfm-part", 7000);
    write(root + "/Jogos/baixando.nsp.sfm-link", 40);
    write(root + "/Jogos/._grande.nsp", 4096);
    write(root + "/Nintendo/Contents/placehld/abc.nca", 9000);
    write(root + "/.Trashes/velho", 3000);
    write(root + "/pequeno.txt", 10);
    using namespace sfm::cleanup;
    uint64_t calls = 0;
    Report r = scan(root, 3, [&](uint64_t) { ++calls; return true; });
    assert(!r.cancelled && r.files == 8);
    assert(r.largestFiles.size() == 3 && r.largestFiles[0].path == root + "/Jogos/grande.nsp" &&
           r.largestFiles[1].bytes == 20000 && r.largestFiles[2].bytes == 9000);
    assert(!r.largestFolders.empty() && r.largestFolders[0].path == root + "/Jogos" && r.largestFolders[0].bytes == 81136);
    assert(r.leftovers.size() == 5);
    assert(r.leftovers[0].kind == Leftover::InstallPlaceholder && r.leftovers[0].bytes == 9000);
    uint64_t left = 0;
    for (const auto& item : r.leftovers) left += item.bytes;
    assert(left == 9000 + 7000 + 40 + 4096 + 3000);
    // Só apaga restos.
    std::string error;
    assert(!removeLeftover({root + "/Jogos/grande.nsp", 50000, false, Leftover::PartialDownload}, error));
    struct stat st {};
    assert(stat((root + "/Jogos/grande.nsp").c_str(), &st) == 0);
    for (const auto& item : r.leftovers) assert(removeLeftover(item, error));
    Report after = scan(root, 3, nullptr);
    assert(after.leftovers.empty() && after.files == 3);
    assert(stat((root + "/.Trashes").c_str(), &st) != 0);
    // Som: toque gerado e WAV do usuário convertido para 48 kHz estéreo.
    auto ok = sfm::sound::chime(true), bad = sfm::sound::chime(false);
    assert(!ok.empty() && ok.size() % 2 == 0 && bad.size() > ok.size());
    int peak = 0;
    for (auto s : ok) peak = std::max(peak, std::abs(int(s)));
    assert(peak > 5000 && peak < 12000);
    auto wav = [](uint32_t rate, uint16_t channels, size_t frames) {
        std::vector<uint8_t> f;
        auto s = [&](const char* x) { f.insert(f.end(), x, x + 4); };
        auto u32 = [&](uint32_t v) { for (int i = 0; i < 4; ++i) f.push_back(uint8_t(v >> (8 * i))); };
        auto u16 = [&](uint16_t v) { f.push_back(uint8_t(v)); f.push_back(uint8_t(v >> 8)); };
        const uint32_t data = uint32_t(frames * channels * 2);
        s("RIFF"); u32(36 + data); s("WAVE"); s("fmt "); u32(16); u16(1); u16(channels); u32(rate);
        u32(rate * channels * 2); u16(uint16_t(channels * 2)); u16(16); s("data"); u32(data);
        for (size_t i = 0; i < frames * channels; ++i) u16(uint16_t(int16_t(1000)));
        return f;
    };
    auto mono = sfm::sound::decodeWav(wav(24000, 1, 24000));
    assert(mono.size() == 2 * 48000 && mono[0] == 1000 && mono[1] == 1000);
    assert(sfm::sound::decodeWav(wav(48000, 2, 48000 * 11)).empty()); // mais de 10 s
    auto bogus = wav(48000, 2, 10);
    bogus[20] = 3; // formato não PCM
    assert(sfm::sound::decodeWav(bogus).empty());
    assert(sfm::sound::decodeWav(std::vector<uint8_t>(10, 0)).empty());
    puts("ok");
}
