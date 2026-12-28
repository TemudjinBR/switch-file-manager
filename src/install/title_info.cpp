// Switch File Manager — identificação de jogo, atualização e DLC (sem libnx).
#include "games/title_info.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <fstream>

namespace sfm::games {
namespace {
bool hex16(const std::string& s, std::size_t pos, std::uint64_t& out) {
    if (pos + 16 > s.size()) return false;
    std::uint64_t v = 0;
    for (std::size_t i = 0; i < 16; ++i) {
        const char c = s[pos + i];
        int d;
        if (c >= '0' && c <= '9') d = c - '0';
        else if (c >= 'a' && c <= 'f') d = c - 'a' + 10;
        else if (c >= 'A' && c <= 'F') d = c - 'A' + 10;
        else return false;
        v = (v << 4) | std::uint64_t(d);
    }
    out = v;
    return true;
}
std::string lower(std::string s) {
    for (auto& c : s) c = char(std::tolower(static_cast<unsigned char>(c)));
    return s;
}
} // namespace

TitleRef classifyTitleId(std::uint64_t id) {
    TitleRef t;
    // Títulos de aplicativo começam em 0x0100...; outros não são jogos.
    if ((id >> 56) != 0x01) return t;
    t.id = id;
    const std::uint64_t low = id & 0xFFF;
    if (low == 0) {
        t.kind = TitleKind::Base;
        t.baseId = id;
    } else if (low == 0x800) {
        t.kind = TitleKind::Update;
        t.baseId = id & ~std::uint64_t(0xFFF);
    } else {
        t.kind = TitleKind::Dlc;
        t.baseId = (id & ~std::uint64_t(0xFFF)) - 0x1000;
    }
    return t;
}

TitleRef parseTitleName(const std::string& fileName) {
    TitleRef t;
    for (std::size_t pos = fileName.find('['); pos != std::string::npos; pos = fileName.find('[', pos + 1)) {
        std::uint64_t id = 0;
        if (pos + 17 < fileName.size() && fileName[pos + 17] == ']' && hex16(fileName, pos + 1, id)) {
            const TitleRef found = classifyTitleId(id);
            if (found.id) { const bool keep = t.versionKnown; const auto v = t.version; t = found; t.versionKnown = keep; t.version = v; break; }
        }
    }
    for (std::size_t pos = fileName.find("[v"); pos != std::string::npos; pos = fileName.find("[v", pos + 1)) {
        std::size_t end = pos + 2;
        std::uint64_t v = 0;
        while (end < fileName.size() && std::isdigit(static_cast<unsigned char>(fileName[end])) && v <= 0xFFFFFFFFull) {
            v = v * 10 + std::uint64_t(fileName[end] - '0');
            ++end;
        }
        if (end > pos + 2 && end < fileName.size() && fileName[end] == ']' && v <= 0xFFFFFFFFull) {
            t.version = std::uint32_t(v);
            t.versionKnown = true;
            break;
        }
    }
    if (!t.id) {
        const std::string l = lower(fileName);
        if (l.find("[upd]") != std::string::npos || l.find("[update]") != std::string::npos) t.kind = TitleKind::Update;
        else if (l.find("[dlc]") != std::string::npos) t.kind = TitleKind::Dlc;
    }
    return t;
}

std::uint64_t titleIdFromTicketName(const std::string& entryName) {
    if (entryName.size() != 36 || lower(entryName.substr(32)) != ".tik") return 0;
    std::uint64_t id = 0, rest = 0;
    if (!hex16(entryName, 0, id) || !hex16(entryName, 16, rest)) return 0;
    return classifyTitleId(id).id;
}

bool peekTicketTitleId(const std::string& path, std::uint64_t& id) {
    id = 0;
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;
    unsigned char head[16];
    if (!in.read(reinterpret_cast<char*>(head), sizeof head) || std::memcmp(head, "PFS0", 4) != 0) return false;
    const std::uint32_t count = head[4] | (head[5] << 8) | (head[6] << 16) | (std::uint32_t(head[7]) << 24);
    const std::uint32_t strings = head[8] | (head[9] << 8) | (head[10] << 16) | (std::uint32_t(head[11]) << 24);
    if (count == 0 || count > 4096 || strings > 1u << 20) return false;
    std::vector<unsigned char> table(std::size_t(count) * 0x18);
    std::vector<char> names(strings + 1, 0);
    if (!in.read(reinterpret_cast<char*>(table.data()), std::streamsize(table.size())) ||
        !in.read(names.data(), std::streamsize(strings)))
        return false;
    for (std::uint32_t i = 0; i < count; ++i) {
        const unsigned char* e = table.data() + std::size_t(i) * 0x18;
        const std::uint32_t off = e[16] | (e[17] << 8) | (e[18] << 16) | (std::uint32_t(e[19]) << 24);
        if (off >= strings) continue;
        const std::string name(names.data() + off);
        const std::uint64_t found = titleIdFromTicketName(name);
        if (found) { id = found; return true; }
    }
    return false;
}

TitleRef identifyPackage(const std::string& path, const std::string& fileName) {
    TitleRef t = parseTitleName(fileName);
    if (!t.id) {
        std::uint64_t id = 0;
        if (peekTicketTitleId(path, id)) {
            TitleRef found = classifyTitleId(id);
            found.version = t.version;
            found.versionKnown = t.versionKnown;
            t = found;
        }
    }
    return t;
}

std::vector<std::size_t> installOrder(const std::vector<TitleRef>& titles) {
    std::vector<std::size_t> order(titles.size());
    for (std::size_t i = 0; i < order.size(); ++i) order[i] = i;
    auto rank = [&](std::size_t i) {
        switch (titles[i].kind) {
            case TitleKind::Update: return 1;
            case TitleKind::Dlc: return 2;
            default: return 0;
        }
    };
    std::stable_sort(order.begin(), order.end(), [&](std::size_t a, std::size_t b) { return rank(a) < rank(b); });
    return order;
}

std::string formatTitleId(std::uint64_t id) {
    char buf[17];
    std::snprintf(buf, sizeof buf, "%016llX", static_cast<unsigned long long>(id));
    return buf;
}

} // namespace sfm::games
