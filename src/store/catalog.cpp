// Switch File Manager — lógica pura do ecossistema de loja/conteúdo
// (ver store/catalog.h). Sem sockets e sem dependências de outros módulos
// SFM: parser JSON próprio (o parseJson de updates/update_core.cpp limita a
// 256 KiB e catálogos reais passam de vários MiB), filtros/ordenação,
// coleções, favoritos, registro de instalados e espelhos do catálogo.
#include "store/catalog.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>

namespace sfm::store {
namespace {

// ---- JSON mínimo (recursive descent), limites generosos p/ catálogos
struct JVal {
    enum Type { Null, Object, Array, String, Number };
    Type type = Null;
    std::map<std::string, JVal> object;
    std::vector<JVal> array;
    std::string value; // String: já sem escapes; Number: dígito bruto
    const JVal& get(const std::string& key) const {
        static const JVal empty;
        const auto i = object.find(key);
        return i == object.end() ? empty : i->second;
    }
    std::string str(const std::string& key) const {
        const JVal& v = get(key);
        return v.type == String ? v.value : std::string();
    }
    uint64_t integer(const std::string& key) const {
        const JVal& v = get(key);
        if (v.type != Number && v.type != String) return 0;
        if (v.value.empty() || v.value.find_first_not_of("0123456789") != std::string::npos) return 0;
        uint64_t n = 0;
        for (char c : v.value) {
            if (n > (UINT64_MAX - unsigned(c - '0')) / 10) return UINT64_MAX;
            n = n * 10 + uint64_t(c - '0');
        }
        return n;
    }
};

struct JParser {
    const std::string& s;
    size_t p = 0;
    explicit JParser(const std::string& text) : s(text) {}

    void ws() {
        while (p < s.size() && (s[p] == ' ' || s[p] == '\t' || s[p] == '\n' || s[p] == '\r')) ++p;
    }
    bool lit(const char* word) {
        const size_t n = std::char_traits<char>::length(word);
        if (s.compare(p, n, word) != 0) return false;
        p += n;
        return true;
    }
    bool utf8(std::string& out, uint32_t v) {
        if (v < 0x80) out += char(v);
        else if (v < 0x800) { out += char(0xC0 | (v >> 6)); out += char(0x80 | (v & 0x3F)); }
        else if (v < 0x10000) {
            out += char(0xE0 | (v >> 12)); out += char(0x80 | ((v >> 6) & 0x3F)); out += char(0x80 | (v & 0x3F));
        } else {
            out += char(0xF0 | (v >> 18)); out += char(0x80 | ((v >> 12) & 0x3F));
            out += char(0x80 | ((v >> 6) & 0x3F)); out += char(0x80 | (v & 0x3F));
        }
        return true;
    }
    bool hex4(uint32_t& v) {
        if (p + 4 > s.size()) return false;
        v = 0;
        for (int i = 0; i < 4; ++i) {
            const char c = s[p + i];
            uint32_t d;
            if (c >= '0' && c <= '9') d = uint32_t(c - '0');
            else if (c >= 'a' && c <= 'f') d = uint32_t(c - 'a' + 10);
            else if (c >= 'A' && c <= 'F') d = uint32_t(c - 'A' + 10);
            else return false;
            v = v * 16 + d;
        }
        p += 4;
        return true;
    }
    bool string(JVal& out) {
        if (p >= s.size() || s[p] != '"') return false;
        ++p;
        out = JVal{};
        out.type = JVal::String;
        while (p < s.size()) {
            const char c = s[p++];
            if (c == '"') return true;
            if (c != '\\') { out.value += c; continue; }
            if (p >= s.size()) return false;
            const char e = s[p++];
            if (e == '"' || e == '\\' || e == '/') out.value += e;
            else if (e == 'n') out.value += '\n';
            else if (e == 'r') out.value += '\r';
            else if (e == 't') out.value += '\t';
            else if (e == 'b') out.value += '\b';
            else if (e == 'f') out.value += '\f';
            else if (e == 'u') {
                uint32_t v = 0;
                if (!hex4(v)) return false;
                if (v >= 0xD800 && v <= 0xDBFF) {
                    if (p + 2 > s.size() || s.compare(p, 2, "\\u") != 0) return false;
                    p += 2;
                    uint32_t lo = 0;
                    if (!hex4(lo)) return false;
                    if (lo < 0xDC00 || lo > 0xDFFF) return false;
                    v = 0x10000 + ((v - 0xD800) << 10) + (lo - 0xDC00);
                } else if (v >= 0xDC00 && v <= 0xDFFF) return false;
                utf8(out.value, v);
            } else return false;
        }
        return false; // string sem fechamento
    }
    bool value(JVal& out, unsigned depth) {
        if (depth > 64) return false;
        ws();
        if (p >= s.size()) return false;
        const char c = s[p];
        if (c == '{') {
            ++p; out = JVal{}; out.type = JVal::Object; ws();
            if (p < s.size() && s[p] == '}') { ++p; return true; }
            for (;;) {
                JVal k;
                if (!string(k)) return false;
                ws();
                if (p >= s.size() || s[p] != ':') return false;
                ++p;
                if (!value(out.object[k.value], depth + 1)) return false;
                ws();
                if (p < s.size() && s[p] == ',') { ++p; ws(); continue; }
                if (p < s.size() && s[p] == '}') { ++p; return true; }
                return false;
            }
        }
        if (c == '[') {
            ++p; out = JVal{}; out.type = JVal::Array; ws();
            if (p < s.size() && s[p] == ']') { ++p; return true; }
            for (;;) {
                JVal item;
                if (!value(item, depth + 1)) return false;
                out.array.push_back(std::move(item));
                ws();
                if (p < s.size() && s[p] == ',') { ++p; ws(); continue; }
                if (p < s.size() && s[p] == ']') { ++p; return true; }
                return false;
            }
        }
        if (c == '"') return string(out);
        if (c == '-' || (c >= '0' && c <= '9')) {
            out = JVal{}; out.type = JVal::Number;
            const size_t start = p;
            if (s[p] == '-') ++p;
            size_t digits = 0;
            while (p < s.size() && std::isdigit((unsigned char)(s[p]))) { ++p; ++digits; }
            if (digits == 0) return false; // "-" sozinho não é número
            if (p < s.size() && s[p] == '.') {
                ++p;
                while (p < s.size() && std::isdigit((unsigned char)(s[p]))) ++p;
            }
            if (p < s.size() && (s[p] == 'e' || s[p] == 'E')) {
                ++p;
                if (p < s.size() && (s[p] == '+' || s[p] == '-')) ++p;
                while (p < s.size() && std::isdigit((unsigned char)(s[p]))) ++p;
            }
            if (p == start) return false;
            out.value = s.substr(start, p - start);
            return true;
        }
        if (lit("true")) { out = JVal{}; out.type = JVal::Number; out.value = "1"; return true; }
        if (lit("false")) { out = JVal{}; out.type = JVal::Number; out.value = "0"; return true; }
        if (lit("null")) { out = JVal{}; return true; }
        return false;
    }
};

bool parseStoreJson(const std::string& text, JVal& out, std::string& err) {
    if (text.size() > (64u << 20)) { err = "catálogo: JSON grande demais"; return false; }
    JParser parser{text};
    if (!parser.value(out, 0)) { err = "catálogo: JSON inválido"; return false; }
    parser.ws();
    if (parser.p != text.size()) { err = "catálogo: JSON com texto sobrando"; return false; }
    return true;
}

// ---- helpers de texto
std::string lower(std::string s) {
    for (char& c : s) c = char(std::tolower((unsigned char)(c)));
    return s;
}

std::string trim(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && std::isspace((unsigned char)(s[a]))) ++a;
    while (b > a && std::isspace((unsigned char)(s[b - 1]))) --b;
    return s.substr(a, b - a);
}

// Slug estável p/ ID quando o release não traz TitleID: minúsculas, [a-z0-9]
// e '-' como separador (colapsado), máx. 48 chars.
std::string slugOf(const std::string& title) {
    std::string out;
    bool prevDash = true;
    for (char ch : title) {
        const char c = char(std::tolower((unsigned char)(ch)));
        const bool ok = (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
        if (ok) { out += c; prevDash = false; }
        else if (!prevDash) { out += '-'; prevDash = true; }
    }
    while (!out.empty() && out.back() == '-') out.pop_back();
    if (out.size() > 48) out.resize(48);
    while (!out.empty() && out.back() == '-') out.pop_back();
    return out;
}

// Primeiro inteiro da string ("2026, dezembro" → 2026); 0 quando não há.
int firstInt(const std::string& s) {
    size_t i = 0;
    while (i < s.size() && !std::isdigit((unsigned char)(s[i]))) ++i;
    if (i >= s.size()) return 0;
    long long v = 0;
    while (i < s.size() && std::isdigit((unsigned char)(s[i]))) {
        v = v * 10 + (s[i] - '0');
        if (v > 99999999) { v = 99999999; break; }
        ++i;
    }
    return int(v);
}

std::vector<std::string> splitOn(const std::string& s, char sep) {
    std::vector<std::string> out;
    size_t start = 0;
    for (size_t i = 0; i <= s.size(); ++i) {
        if (i == s.size() || s[i] == sep) {
            out.push_back(s.substr(start, i - start));
            start = i + 1;
        }
    }
    return out;
}

bool readWholeFile(const std::string& path, std::string& text, std::string& err) {
    std::ifstream f(path, std::ios::binary);
    if (!f.is_open()) { err = "arquivo: não dá para ler " + path; return false; }
    text.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
    return true;
}

bool writeWholeFile(const std::string& path, const std::string& text, std::string& err) {
    std::ofstream f(path, std::ios::binary | std::ios::trunc);
    if (!f.is_open()) { err = "arquivo: não dá para gravar " + path; return false; }
    f.write(text.data(), std::streamsize(text.size()));
    if (!f) { err = "arquivo: gravação incompleta em " + path; return false; }
    return true;
}

// JSON de escrita: strings entre aspas com escapes mínimos.
std::string jsonQuote(const std::string& v) {
    std::string out = "\"";
    for (char c : v) {
        if (c == '"' || c == '\\') { out += '\\'; out += c; }
        else if (c == '\n') out += "\\n";
        else if (c == '\r') out += "\\r";
        else if (c == '\t') out += "\\t";
        else out += c;
    }
    return out + "\"";
}

// Comparação de versões "a.b.c" (até 3 componentes numéricos), estilo
// strcmp: <0, 0, >0. Autônoma p/ não acoplar do módulo de updates.
int versionCmp(const std::string& a, const std::string& b) {
    size_t x = 0, y = 0;
    for (int i = 0; i < 3; ++i) {
        const uint64_t left = std::strtoull(a.c_str() + x, nullptr, 10);
        const uint64_t right = std::strtoull(b.c_str() + y, nullptr, 10);
        if (left != right) return left < right ? -1 : 1;
        const size_t nx = a.find('.', x), ny = b.find('.', y);
        x = nx == std::string::npos ? a.size() : nx + 1;
        y = ny == std::string::npos ? b.size() : ny + 1;
    }
    return 0;
}

} // namespace

std::string stableId(const std::string& titleId, const std::string& title) {
    if (!titleId.empty()) return titleId;
    const std::string slug = slugOf(title);
    return slug.empty() ? std::string("t-jogo") : "t-" + slug;
}

uint64_t parseSizeBytes(const std::string& size) {
    const std::string s = trim(size);
    if (s.empty()) return 0;
    char* end = nullptr;
    const double v = std::strtod(s.c_str(), &end);
    if (end == s.c_str() || !(v >= 0)) return 0;
    const std::string unit = lower(trim(std::string(end)));
    double mult = 1.0; // sem unidade: bytes
    if (unit.rfind("tb", 0) == 0) mult = 1e12;
    else if (unit.rfind("gb", 0) == 0) mult = 1e9;
    else if (unit.rfind("mb", 0) == 0) mult = 1e6;
    else if (unit.rfind("kb", 0) == 0) mult = 1e3;
    double bytes = v * mult;
    if (bytes > 1e15) bytes = 1e15; // sanidade p/ valores absurdos
    return uint64_t(bytes);
}

uint32_t bestUpdateVersion(const StoreGame& game) {
    uint32_t best = 0;
    for (const StoreTitle& t : game.titles)
        if (t.updateVersion > best) best = t.updateVersion;
    return best;
}

std::string latestVersion(const StoreGame& game) {
    std::string best;
    for (const StoreTitle& t : game.titles)
        if (!t.version.empty() && (best.empty() || versionCmp(t.version, best) > 0))
            best = t.version;
    return best;
}

bool parseCatalogJson(const std::string& text, std::vector<StoreGame>& games, std::string& err) {
    JVal root;
    if (!parseStoreJson(text, root, err)) return false;
    if (root.type != JVal::Array) { err = "catálogo: esperada uma lista de jogos"; return false; }
    games.clear();
    games.reserve(root.array.size());
    for (const JVal& j : root.array) {
        if (j.type != JVal::Object) continue; // ruído tolerado
        StoreGame g;
        g.title = j.str("title");
        g.titleId = j.str("title_id");
        g.size = j.str("size");
        g.magnet = j.str("magnet");
        g.url = j.str("url");
        g.topicId = j.str("topic_id");
        g.year = j.str("year");
        g.genre = j.str("genre");
        g.developer = j.str("developer");
        g.publisher = j.str("publisher");
        g.imageFormat = j.str("image_format");
        g.interfaceLang = j.str("interface_lang");
        g.voiceLang = j.str("voice_lang");
        g.languages = j.str("languages");
        g.performance = j.str("performance");
        g.multiplayer = j.str("multiplayer");
        g.cover = j.str("cover");
        g.description = j.str("description");
        g.rating = int(j.integer("rating"));
        if (g.rating < 0) g.rating = 0;
        if (g.rating > 100) g.rating = 100;
        const JVal& shots = j.get("screenshots");
        if (shots.type == JVal::Array)
            for (const JVal& shot : shots.array)
                if (shot.type == JVal::String) g.screenshots.push_back(shot.value);
        // "titles": "ID:update:versão;ID:update:versão" (base/update/DLCs).
        const std::string titles = j.str("titles");
        for (const std::string& part : splitOn(titles, ';')) {
            if (trim(part).empty()) continue;
            const std::vector<std::string> f = splitOn(part, ':');
            StoreTitle t;
            if (!f.empty()) t.titleId = trim(f[0]);
            if (f.size() > 1) {
                // update vem como decimal em f[1]
                uint64_t n = 0;
                for (char c : f[1]) {
                    if (c < '0' || c > '9') { n = 0; break; }
                    n = n * 10 + uint64_t(c - '0');
                    if (n > 0xFFFFFFFF) { n = 0; break; }
                }
                t.updateVersion = uint32_t(n);
            }
            if (f.size() > 2) t.version = trim(f[2]);
            if (!t.titleId.empty()) g.titles.push_back(t);
        }
        g.sizeBytes = parseSizeBytes(g.size);
        g.yearValue = firstInt(g.year);
        g.id = stableId(g.titleId, g.title);
        if (g.title.empty() && g.titleId.empty()) continue; // entrada sem nada útil
        games.push_back(std::move(g));
    }
    return true;
}

bool parseCatalogManifest(const std::string& text, CatalogManifest& man, std::string& err) {
    JVal root;
    if (!parseStoreJson(text, root, err)) return false;
    if (root.type != JVal::Object) { err = "catálogo: manifest esperado objeto"; return false; }
    man = CatalogManifest{};
    man.version = root.str("version");
    const JVal& files = root.get("files");
    if (files.type == JVal::Object)
        for (const auto& kv : files.object)
            if (kv.second.type == JVal::String) man.files[kv.first] = kv.second.value;
    return true;
}

std::vector<const StoreGame*> applyQuery(const std::vector<StoreGame>& games, const StoreQuery& q) {
    std::vector<const StoreGame*> out;
    const std::string needle = lower(trim(q.search));
    const std::string genre = lower(q.genre);
    const std::string lang = lower(q.language);
    for (const StoreGame& g : games) {
        if (!needle.empty() && lower(g.title).find(needle) == std::string::npos) continue;
        if (!genre.empty() && lower(g.genre) != genre) continue;
        if (!lang.empty()) {
            const bool hit = lower(g.interfaceLang).find(lang) != std::string::npos ||
                             lower(g.languages).find(lang) != std::string::npos;
            if (!hit) continue;
        }
        if (q.minRating > 0 && g.rating < q.minRating) continue;
        out.push_back(&g);
    }
    const auto byName = [](const StoreGame* a, const StoreGame* b) {
        return lower(a->title) < lower(b->title);
    };
    switch (q.sort) {
        case SortKey::Name:
            std::stable_sort(out.begin(), out.end(), byName);
            break;
        case SortKey::Size:
            std::stable_sort(out.begin(), out.end(), [](const StoreGame* a, const StoreGame* b) {
                return a->sizeBytes < b->sizeBytes;
            });
            break;
        case SortKey::Year:
            std::stable_sort(out.begin(), out.end(), [](const StoreGame* a, const StoreGame* b) {
                return a->yearValue < b->yearValue;
            });
            break;
        case SortKey::Genre:
            std::stable_sort(out.begin(), out.end(), [&](const StoreGame* a, const StoreGame* b) {
                const bool gl = lower(a->genre) < lower(b->genre);
                return gl ? gl : (lower(a->genre) == lower(b->genre) && byName(a, b));
            });
            break;
        case SortKey::Rating:
            std::stable_sort(out.begin(), out.end(), [](const StoreGame* a, const StoreGame* b) {
                return a->rating < b->rating;
            });
            break;
    }
    if (!q.ascending) std::reverse(out.begin(), out.end());
    return out;
}

std::vector<std::string> genreList(const std::vector<StoreGame>& games) {
    std::vector<std::string> out;
    for (const StoreGame& g : games) {
        const std::string genre = trim(g.genre);
        if (genre.empty()) continue;
        if (std::find(out.begin(), out.end(), genre) == out.end()) out.push_back(genre);
    }
    std::sort(out.begin(), out.end(), [](const std::string& a, const std::string& b) {
        return lower(a) < lower(b);
    });
    return out;
}

std::vector<const StoreGame*> collectionNewest(const std::vector<StoreGame>& games, size_t limit) {
    std::vector<const StoreGame*> out;
    for (const StoreGame& g : games) out.push_back(&g);
    std::stable_sort(out.begin(), out.end(), [](const StoreGame* a, const StoreGame* b) {
        if (a->yearValue != b->yearValue) return a->yearValue > b->yearValue;
        if (a->rating != b->rating) return a->rating > b->rating;
        return lower(a->title) < lower(b->title);
    });
    if (out.size() > limit) out.resize(limit);
    return out;
}

std::vector<const StoreGame*> collectionTopRated(const std::vector<StoreGame>& games, size_t limit) {
    std::vector<const StoreGame*> out;
    for (const StoreGame& g : games) out.push_back(&g);
    std::stable_sort(out.begin(), out.end(), [](const StoreGame* a, const StoreGame* b) {
        if (a->rating != b->rating) return a->rating > b->rating;
        if (a->yearValue != b->yearValue) return a->yearValue > b->yearValue;
        return lower(a->title) < lower(b->title);
    });
    if (out.size() > limit) out.resize(limit);
    return out;
}

// ---- favoritos
bool favoriteToggle(std::vector<Favorite>& favs, const std::string& id, const std::string& title) {
    if (id.empty()) return false;
    for (size_t i = 0; i < favs.size(); ++i) {
        if (favs[i].id == id) { favs.erase(favs.begin() + int(i)); return true; }
    }
    favs.push_back(Favorite{id, title, {}});
    return true;
}

bool favoriteAddTag(std::vector<Favorite>& favs, const std::string& id, const std::string& tag) {
    if (id.empty() || trim(tag).empty()) return false;
    for (Favorite& f : favs) {
        if (f.id != id) continue;
        const std::string t = trim(tag);
        if (std::find(f.tags.begin(), f.tags.end(), t) == f.tags.end()) f.tags.push_back(t);
        return true;
    }
    return false;
}

bool favoriteRemoveTag(std::vector<Favorite>& favs, const std::string& id, const std::string& tag) {
    if (id.empty()) return false;
    for (Favorite& f : favs) {
        if (f.id != id) continue;
        const std::string t = trim(tag);
        const auto it = std::find(f.tags.begin(), f.tags.end(), t);
        if (it != f.tags.end()) f.tags.erase(it);
        return true;
    }
    return false;
}

bool favoritesLoad(const std::string& path, std::vector<Favorite>& favs, std::string& err) {
    std::string text;
    if (!readWholeFile(path, text, err)) { favs.clear(); return false; }
    JVal root;
    if (!parseStoreJson(text, root, err)) { favs.clear(); return false; }
    favs.clear();
    const JVal& list = root.get("favorites");
    if (list.type != JVal::Array) { err = "favoritos: formato inválido"; return false; }
    for (const JVal& j : list.array) {
        if (j.type != JVal::Object) continue;
        Favorite f;
        f.id = j.str("id");
        f.title = j.str("title");
        if (f.id.empty()) continue;
        const JVal& tags = j.get("tags");
        if (tags.type == JVal::Array)
            for (const JVal& t : tags.array)
                if (t.type == JVal::String && !trim(t.value).empty()) f.tags.push_back(trim(t.value));
        favs.push_back(std::move(f));
    }
    return true;
}

bool favoritesSave(const std::string& path, const std::vector<Favorite>& favs, std::string& err) {
    std::string out = "{\"favorites\":[";
    bool first = true;
    for (const Favorite& f : favs) {
        if (!first) out += ",";
        first = false;
        out += "{\"id\":" + jsonQuote(f.id) + ",\"title\":" + jsonQuote(f.title) + ",\"tags\":[";
        for (size_t i = 0; i < f.tags.size(); ++i) {
            if (i) out += ",";
            out += jsonQuote(f.tags[i]);
        }
        out += "]}";
    }
    out += "]}";
    return writeWholeFile(path, out, err);
}

// ---- registro de instalados
bool registryRecord(InstalledRegistry& reg, const InstalledGame& game) {
    if (game.id.empty()) return false;
    for (InstalledGame& g : reg.games) {
        if (g.id == game.id) { g = game; return true; }
    }
    reg.games.push_back(game);
    return true;
}

bool registryIgnoreToggle(InstalledRegistry& reg, const std::string& id) {
    if (id.empty()) return false;
    const auto it = std::find(reg.ignored.begin(), reg.ignored.end(), id);
    if (it != reg.ignored.end()) reg.ignored.erase(it);
    else reg.ignored.push_back(id);
    return true;
}

UpdateStatus updateStatus(const InstalledRegistry& reg, const std::string& id, const StoreGame& game) {
    const InstalledGame* inst = nullptr;
    for (const InstalledGame& g : reg.games)
        if (g.id == id) { inst = &g; break; }
    if (!inst) return UpdateStatus::Unknown;
    if (std::find(reg.ignored.begin(), reg.ignored.end(), id) != reg.ignored.end())
        return UpdateStatus::UpToDate; // update "congelado" pelo usuário
    const uint32_t bestNum = bestUpdateVersion(game);
    if (inst->updateVersion && bestNum)
        return inst->updateVersion >= bestNum ? UpdateStatus::UpToDate : UpdateStatus::UpdateAvailable;
    const std::string bestVer = latestVersion(game);
    if (!inst->version.empty() && !bestVer.empty())
        return versionCmp(inst->version, bestVer) >= 0 ? UpdateStatus::UpToDate : UpdateStatus::UpdateAvailable;
    return UpdateStatus::NoVersion;
}

bool registryLoad(const std::string& path, InstalledRegistry& reg, std::string& err) {
    std::string text;
    if (!readWholeFile(path, text, err)) { reg = InstalledRegistry{}; return false; }
    JVal root;
    if (!parseStoreJson(text, root, err)) { reg = InstalledRegistry{}; return false; }
    reg = InstalledRegistry{};
    const JVal& games = root.get("games");
    if (games.type == JVal::Array)
        for (const JVal& j : games.array) {
            if (j.type != JVal::Object) continue;
            InstalledGame g;
            g.id = j.str("id");
            g.title = j.str("title");
            if (g.id.empty()) continue;
            g.updateVersion = uint32_t(j.integer("updateVersion"));
            g.version = j.str("version");
            reg.games.push_back(std::move(g));
        }
    const JVal& ignored = root.get("ignored");
    if (ignored.type == JVal::Array)
        for (const JVal& j : ignored.array)
            if (j.type == JVal::String && !j.value.empty()) reg.ignored.push_back(j.value);
    return true;
}

bool registrySave(const std::string& path, const InstalledRegistry& reg, std::string& err) {
    std::string out = "{\"games\":[";
    bool first = true;
    for (const InstalledGame& g : reg.games) {
        if (!first) out += ",";
        first = false;
        out += "{\"id\":" + jsonQuote(g.id) + ",\"title\":" + jsonQuote(g.title) +
               ",\"updateVersion\":" + std::to_string(g.updateVersion) +
               ",\"version\":" + jsonQuote(g.version) + "}";
    }
    out += "],\"ignored\":[";
    first = true;
    for (const std::string& id : reg.ignored) {
        if (!first) out += ",";
        first = false;
        out += jsonQuote(id);
    }
    out += "]}";
    return writeWholeFile(path, out, err);
}

// ---- fontes do catálogo (espelhos do i3sey/catalog-data, como no TSN)
std::string catalogFileForLanguage(const std::string& lang) {
    const std::string l = lower(lang);
    if (l.rfind("pt", 0) == 0) return "PT_BR_catalog.json";
    if (l.rfind("es", 0) == 0) return "ES_catalog.json";
    if (l.rfind("fr", 0) == 0) return "FR_catalog.json";
    if (l.rfind("de", 0) == 0) return "DE_catalog.json";
    if (l.rfind("it", 0) == 0) return "IT_catalog.json";
    return "EN_catalog.json"; // "en" e fallback desconhecido
}

std::vector<std::string> mirrorUrls(const std::string& file) {
    return {mirrorBaseUrl(0) + file, mirrorBaseUrl(1) + file};
}

std::string mirrorBaseUrl(int index) {
    if (index == 1) return "https://gitverse.ru/api/repos/i3sey/catalog-data/raw/branch/main/";
    return "https://gitlab.com/i3sey/catalog-data/-/raw/main/";
}

} // namespace sfm::store