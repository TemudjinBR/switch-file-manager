// Switch File Manager — lógica pura do ecossistema de loja/conteúdo
// (ver store/catalog.h). Sem sockets e sem dependências de outros módulos
// SFM: parser JSON próprio (o parseJson de updates/update_core.cpp limita a
// 256 KiB e catálogos reais passam de vários MiB), filtros/ordenação,
// coleções, favoritos, registro de instalados e espelhos do catálogo.
#include "store/catalog.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstdio>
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
            // Copia de uma vez o trecho sem escape: letra por letra era o maior
            // custo da leitura do catálogo no console.
            const size_t run = p;
            while (p < s.size() && s[p] != '"' && s[p] != '\\') ++p;
            out.value.append(s, run, p - run);
            if (p >= s.size()) return false;
            if (s[p++] == '"') return true;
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

// Mapeia um objeto JVal do catálogo para StoreGame — usado pelo parse
// completo e pela leitura sob demanda de um registro (readGameRecord).
void fillGameFromJson(const JVal& j, StoreGame& g) {
    g = StoreGame{};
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

// Normaliza o formato do release ("NSZ (compactado…)" → "NSZ"). Olha
// image_format primeiro; sem sinal lá, caça tags no título ([XCI]…).
std::string extractFormat(const std::string& imageFormat, const std::string& title) {
    static const char* kKnown[] = {"NSZ", "NSP", "XCI", "XCZ", "NRO"};
    for (int pass = 0; pass < 2; ++pass) {
        const std::string& src = pass == 0 ? imageFormat : title;
        std::string up;
        for (char ch : src) up += char(std::toupper((unsigned char)(ch)));
        for (const char* k : kKnown)
            if (up.find(k) != std::string::npos) return k;
    }
    return "";
}

// Dobras UTF-8 p/ busca sem acento: letras latinas acentuadas são 2 bytes
// (0xC3 XX) e caem na letra base (À→A, ç→c, ñ→n, ß→s…).
std::string foldAccents(std::string s) {
    for (size_t i = 0; i + 1 < s.size();) {
        if (uint8_t(s[i]) != 0xC3) { ++i; continue; }
        char folded = 0;
        switch (uint8_t(s[i + 1])) {
            case 0x80: case 0x81: case 0x82: case 0x83: case 0x84: case 0x85: folded = 'A'; break;
            case 0x87: folded = 'C'; break;
            case 0x88: case 0x89: case 0x8A: case 0x8B: folded = 'E'; break;
            case 0x8C: case 0x8D: case 0x8E: case 0x8F: folded = 'I'; break;
            case 0x91: folded = 'N'; break;
            case 0x92: case 0x93: case 0x94: case 0x95: case 0x96: folded = 'O'; break;
            case 0x99: case 0x9A: case 0x9B: case 0x9C: folded = 'U'; break;
            case 0x9D: folded = 'Y'; break;
            case 0x9F: folded = 's'; break;
            case 0xA0: case 0xA1: case 0xA2: case 0xA3: case 0xA4: case 0xA5: folded = 'a'; break;
            case 0xA7: folded = 'c'; break;
            case 0xA8: case 0xA9: case 0xAA: case 0xAB: folded = 'e'; break;
            case 0xAC: case 0xAD: case 0xAE: case 0xAF: folded = 'i'; break;
            case 0xB1: folded = 'n'; break;
            case 0xB2: case 0xB3: case 0xB4: case 0xB5: case 0xB6: folded = 'o'; break;
            case 0xB9: case 0xBA: case 0xBB: case 0xBC: folded = 'u'; break;
            case 0xBD: case 0xBF: folded = 'y'; break;
            default: break;
        }
        if (folded) { s[i] = folded; s.erase(i + 1, 1); } // i não avança: o
        else i += 2;                                      // caractere dobrado é relido
    }
    return s;
}

StoreCategory classifyGame(const std::string& title, const std::string& genre,
                           const std::string& imageFormat) {
    const std::string t = lower(title);
    const std::string g = lower(genre);
    const std::string f = lower(imageFormat);
    // 1) Port: tag "(port ...)" (com fronteira de palavra — "(Portal)" não
    // é port) ou "porty" (plural russo usado nos releases de порты), também
    // com fronteira de palavra ("Reporty" não é port).
    {
        size_t at = 0;
        while ((at = t.find("(port", at)) != std::string::npos) {
            const size_t after = at + 5;
            if (after >= t.size() || !std::isalnum((unsigned char)(t[after]))) return StoreCategory::Port;
            at += 5;
        }
        at = 0; // o laço anterior terminou em npos: recomeça a busca
        while ((at = t.find("porty", at)) != std::string::npos) {
            const bool before = at == 0 || !std::isalnum((unsigned char)(t[at - 1]));
            const bool after = at + 5 >= t.size() || !std::isalnum((unsigned char)(t[at + 5]));
            if (before && after) return StoreCategory::Port;
            at += 5;
        }
    }
    // 2) Homebrew: NRO no formato/título, gênero Homebrew ou tag "(homebrew)".
    {
        bool nro = false;
        for (size_t at = 0; (at = f.find("nro", at)) != std::string::npos; at += 3) {
            const bool before = at == 0 || !std::isalnum((unsigned char)(f[at - 1]));
            const bool after = at + 3 >= f.size() || !std::isalnum((unsigned char)(f[at + 3]));
            if (before && after) { nro = true; break; }
        }
        if (nro || t.find("[nro]") != std::string::npos || t.find("(nro)") != std::string::npos ||
            g.find("homebrew") != std::string::npos || t.find("(homebrew)") != std::string::npos)
            return StoreCategory::Homebrew;
    }
    // 3) Mod: palavra "Mod" no título (cobre "mod Nathria", "(Mod.)", "Voice Mod.").
    {
        size_t at = 0;
        while ((at = t.find("mod", at)) != std::string::npos) {
            const bool before = at == 0 || !std::isalnum((unsigned char)(t[at - 1]));
            const bool after = at + 3 >= t.size() || !std::isalnum((unsigned char)(t[at + 3]));
            if (before && after) return StoreCategory::Mod;
            at += 3;
        }
    }
    return StoreCategory::Game;
}

const char* storeCategoryName(StoreCategory category) {
    switch (category) {
        case StoreCategory::Game: return "Jogos";
        case StoreCategory::Mod: return "Mods";
        case StoreCategory::Port: return "Ports";
        case StoreCategory::Homebrew: return "Homebrew";
        default: return "Todos";
    }
}

std::vector<StoreCategory> panelCategories(const std::vector<StoreCategory>& wanted,
                                           const std::vector<int>& counts) {
    std::vector<StoreCategory> out;
    for (const StoreCategory category : wanted) {
        const int index = int(category);
        if (index >= 0 && index < int(counts.size()) && counts[index] > 0) out.push_back(category);
    }
    return out;
}

std::string coverCacheKey(const std::string& topicId, const std::string& coverUrl) {
    auto sanitize = [](const std::string& in) {
        std::string out;
        for (char c : in)
            if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
                c == '.' || c == '_' || c == '-')
                out += c;
        return out;
    };
    std::string key = sanitize(topicId);
    if (key.empty() && !coverUrl.empty()) {
        std::string rest = coverUrl;
        const size_t q = rest.find_first_of("?#");
        if (q != std::string::npos) rest = rest.substr(0, q);
        const size_t slash = rest.find_last_of('/');
        key = sanitize(slash == std::string::npos ? rest : rest.substr(slash + 1));
    }
    if (key.empty()) key = "cover";
    return key;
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
        fillGameFromJson(j, g);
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

// O filtro de gênero casa o gênero inteiro OU um token dele ("Action,
// Adventure" casa com "Action"). Jogo sem gênero só casa com filtro vazio
// ("Exibir tudo") — não se inventa gênero para quem não tem.
static bool genreMatches(const std::string& gameGenre, const std::string& wantedFolded) {
    if (wantedFolded.empty()) return true; // filtro vazio = "Exibir tudo"
    if (gameGenre.empty()) return false;   // jogo sem gênero não casa com gênero específico
    if (foldAccents(lower(trim(gameGenre))) == wantedFolded) return true;
    size_t start = 0;
    for (;;) {
        const size_t comma = gameGenre.find(',', start);
        const std::string token = gameGenre.substr(start, comma == std::string::npos ? std::string::npos : comma - start);
        const std::string folded = foldAccents(lower(trim(token)));
        if (!folded.empty() && folded == wantedFolded) return true;
        if (comma == std::string::npos) break;
        start = comma + 1;
    }
    return false;
}

std::vector<const StoreGame*> applyQuery(const std::vector<StoreGame>& games, const StoreQuery& q) {
    std::vector<const StoreGame*> out;
    const std::string needle = foldAccents(lower(trim(q.search)));
    const std::string genre = foldAccents(lower(q.genre));
    const std::string lang = foldAccents(lower(q.language));
    const std::string format = lower(trim(q.format));
    for (const StoreGame& g : games) {
        if (q.category != StoreCategory::All &&
            classifyGame(g.title, g.genre, g.imageFormat) != q.category)
            continue;
        if (!needle.empty() && foldAccents(lower(g.title)).find(needle) == std::string::npos) continue;
        if (!genre.empty() && !genreMatches(g.genre, genre)) continue;
        if (!lang.empty()) {
            const bool hit = foldAccents(lower(g.interfaceLang)).find(lang) != std::string::npos ||
                             foldAccents(lower(g.languages)).find(lang) != std::string::npos;
            if (!hit) continue;
        }
        if (!format.empty() && lower(extractFormat(g.imageFormat, g.title)) != format) continue;
        if (q.yearMin > 0 && g.yearValue < q.yearMin) continue;
        if (q.sizeMax > 0 && g.sizeBytes > q.sizeMax) continue;
        out.push_back(&g);
    }
    const auto byName = [](const StoreGame* a, const StoreGame* b) {
        return lower(a->title) < lower(b->title);
    };
    switch (q.sort) {
        case SortKey::Name: {
            std::vector<std::string> keys(games.size());
            for (auto game : out) keys[game - games.data()] = lower(game->title);
            std::stable_sort(out.begin(), out.end(), [&](auto a, auto b) {
                return keys[a - games.data()] < keys[b - games.data()];
            });
            break;
        }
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

static void collectGenreTokens(const std::string& genre, std::vector<std::string>& out) {
    size_t start = 0;
    for (;;) {
        const size_t comma = genre.find(',', start);
        const std::string token = trim(genre.substr(start, comma == std::string::npos ? std::string::npos : comma - start));
        if (!token.empty()) {
            bool seen = false;
            for (const std::string& existing : out)
                if (lower(existing) == lower(token)) { seen = true; break; }
            if (!seen) out.push_back(token);
        }
        if (comma == std::string::npos) break;
        start = comma + 1;
    }
}

std::vector<std::string> genreTokens(const std::vector<StoreGame>& games) {
    std::vector<std::string> out;
    for (const StoreGame& g : games) collectGenreTokens(g.genre, out);
    std::sort(out.begin(), out.end(), [](const std::string& a, const std::string& b) {
        return lower(a) < lower(b);
    });
    return out;
}

std::vector<std::string> genreTokens(const std::vector<const StoreGame*>& games) {
    std::vector<std::string> out;
    for (const StoreGame* g : games) collectGenreTokens(g->genre, out);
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
    if (!readFile(path, text, err)) { favs.clear(); return false; }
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
    return writeFileAtomic(path, out, err);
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
    if (!readFile(path, text, err)) { reg = InstalledRegistry{}; return false; }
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
    return writeFileAtomic(path, out, err);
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

// ---- índice leve / offsets / registro sob demanda

bool readFile(const std::string& path, std::string& text, std::string& err) {
    std::ifstream f(path, std::ios::binary | std::ios::ate);
    if (!f.is_open()) { // troca interrompida entre o remove e o rename
        const std::string temp = path + ".novo";
        if (rename(temp.c_str(), path.c_str()) == 0) f.open(path, std::ios::binary | std::ios::ate);
    }
    if (!f.is_open()) { err = "arquivo: não dá para ler " + path; return false; }
    const std::streamoff size = f.tellg();
    if (size < 0 || size > std::streamoff(64) << 20) { err = "arquivo: tamanho inesperado em " + path; return false; }
    text.resize(size_t(size));
    f.seekg(0);
    if (size && !f.read(&text[0], size)) { err = "arquivo: leitura incompleta de " + path; return false; }
    return true;
}

bool writeFileAtomic(const std::string& path, const std::string& text, std::string& err) {
    const std::string temp = path + ".novo";
    std::ofstream f(temp, std::ios::binary | std::ios::trunc);
    if (!f.is_open()) { err = "arquivo: não dá para gravar " + path; return false; }
    f.write(text.data(), std::streamsize(text.size()));
    f.close(); // no cartão cheio o erro só aparece ao fechar
    if (!f) { remove(temp.c_str()); err = "arquivo: gravação incompleta em " + path; return false; }
    remove(path.c_str()); // no microSD o rename não substitui um arquivo existente
    if (rename(temp.c_str(), path.c_str()) != 0) { err = "arquivo: não dá para substituir " + path; return false; }
    return true;
}

bool buildIndex(const std::string& text, const std::string& catalogFile, StoreIndex& out, std::string& err,
                const std::function<bool(size_t, size_t)>& progress) {
    StoreIndex idx;
    idx.catalogFile = catalogFile;
    idx.catalogBytes = text.size();
    idx.classV = kClassifyVersion; // índice novo carrega a versão das regras
    JParser parser{text};
    parser.ws();
    if (!parser.lit("[")) { err = "catálogo: esperada uma lista de jogos"; return false; }
    parser.ws();
    size_t reported = 0;
    for (bool first = true; !parser.lit("]"); first = false) {
        if (!first && !parser.lit(",")) { err = "catálogo: lista mal formada"; return false; }
        parser.ws();
        const size_t offset = parser.p;
        JVal v;
        if (!parser.value(v, 0)) { err = "catálogo: JSON inválido"; return false; }
        parser.ws();
        if (progress && parser.p - reported > (256u << 10)) {
            reported = parser.p;
            if (!progress(parser.p, text.size())) { err = "cancelado"; return false; }
        }
        if (v.type != JVal::Object) continue; // ruído tolerado
        StoreGame g;
        fillGameFromJson(v, g);
        if (g.title.empty()) continue;
        StoreIndexEntry e;
        e.category = int(classifyGame(g.title, g.genre, g.imageFormat));
        e.format = extractFormat(g.imageFormat, g.title);
        e.title = std::move(g.title);
        e.genre = std::move(g.genre);
        e.year = std::move(g.year);
        e.size = std::move(g.size);
        e.topicId = std::move(g.topicId);
        e.cover = std::move(g.cover);
        e.interfaceLang = std::move(g.interfaceLang);
        e.id = std::move(g.id);
        e.sizeBytes = g.sizeBytes;
        e.yearValue = g.yearValue;
        e.offset = offset;
        idx.entries.push_back(std::move(e));
    }
    parser.ws();
    if (parser.p != text.size()) { err = "catálogo: JSON com texto sobrando"; return false; }
    if (idx.entries.empty()) { err = "catálogo: nenhum jogo na lista"; return false; }
    out = std::move(idx);
    return true;
}

bool indexSave(const std::string& path, const StoreIndex& idx, std::string& err) {
    std::string out = "{\"catalogFile\":" + jsonQuote(idx.catalogFile) +
                      ",\"catalogHash\":" + jsonQuote(idx.catalogHash) +
                      ",\"version\":" + jsonQuote(idx.version) +
                      ",\"catalogBytes\":" + std::to_string(idx.catalogBytes) +
                      ",\"classV\":" + std::to_string(idx.classV) + ",\"entries\":[";
    bool first = true;
    for (const StoreIndexEntry& e : idx.entries) {
        if (!first) out += ",";
        first = false;
        out += "{\"id\":" + jsonQuote(e.id) + ",\"category\":" + std::to_string(e.category) +
               ",\"title\":" + jsonQuote(e.title) + ",\"genre\":" + jsonQuote(e.genre) +
               ",\"year\":" + jsonQuote(e.year) + ",\"size\":" + jsonQuote(e.size) +
               ",\"topicId\":" + jsonQuote(e.topicId) + ",\"cover\":" + jsonQuote(e.cover) +
               ",\"format\":" + jsonQuote(e.format) + ",\"interfaceLang\":" + jsonQuote(e.interfaceLang) +
               ",\"sizeBytes\":" + std::to_string(e.sizeBytes) +
               ",\"yearValue\":" + std::to_string(e.yearValue) +
               ",\"offset\":" + std::to_string(e.offset) + "}";
    }
    out += "]}";
    return writeFileAtomic(path, out, err);
}

// Leitura direta do formato canônico produzido por indexSave. Para JSON
// antigo, espaçado ou com campos em outra ordem, usa o parser geral abaixo.
static bool loadCanonicalIndex(const std::string& text, StoreIndex& idx) {
    JParser p(text);
    auto field = [&](const char* prefix, std::string& target) {
        JVal value;
        if (!p.lit(prefix) || !p.string(value)) return false;
        target = std::move(value.value);
        return true;
    };
    auto number = [&](const char* prefix, auto& target) {
        if (!p.lit(prefix)) return false;
        const size_t begin = p.p;
        uint64_t n = 0;
        while (p.p < text.size() && text[p.p] >= '0' && text[p.p] <= '9') {
            const unsigned digit = text[p.p++] - '0';
            if (n > (UINT64_MAX - digit) / 10) return false;
            n = n * 10 + digit;
        }
        target = n;
        return p.p != begin;
    };
    StoreIndex result;
    if (!field("{\"catalogFile\":", result.catalogFile) ||
        !field(",\"catalogHash\":", result.catalogHash)) return false;
    // Índices gravados até a versão anterior não têm estes dois campos.
    if (text.compare(p.p, 11, ",\"version\":") == 0 &&
        (!field(",\"version\":", result.version) || !number(",\"catalogBytes\":", result.catalogBytes))) return false;
    // Sem classV (índices anteriores): fica 0 e a abertura refaça o índice.
    if (text.compare(p.p, 12, ",\"classV\":") == 0 && !number(",\"classV\":", result.classV)) return false;
    if (!p.lit(",\"entries\":[")) return false;
    result.entries.reserve(text.size() / 240);
    while (!p.lit("]}")) {
        if (!result.entries.empty() && !p.lit(",")) return false;
        StoreIndexEntry e;
        if (!field("{\"id\":", e.id) || !number(",\"category\":", e.category) ||
            !field(",\"title\":", e.title) || e.title.empty() ||
            !field(",\"genre\":", e.genre) || !field(",\"year\":", e.year) ||
            !field(",\"size\":", e.size) || !field(",\"topicId\":", e.topicId) ||
            !field(",\"cover\":", e.cover) || !field(",\"format\":", e.format) ||
            !field(",\"interfaceLang\":", e.interfaceLang) || !number(",\"sizeBytes\":", e.sizeBytes) ||
            !number(",\"yearValue\":", e.yearValue) || !number(",\"offset\":", e.offset) ||
            !p.lit("}")) return false;
        result.entries.push_back(std::move(e));
    }
    if (p.p != text.size()) return false;
    idx = std::move(result);
    return true;
}

bool indexLoad(const std::string& path, StoreIndex& idx, std::string& err) {
    std::string text;
    if (!readFile(path, text, err)) { idx = StoreIndex{}; return false; }
    if (loadCanonicalIndex(text, idx)) return true;
    JVal root;
    if (!parseStoreJson(text, root, err)) { idx = StoreIndex{}; return false; }
    idx = StoreIndex{};
    idx.catalogFile = root.str("catalogFile");
    idx.catalogHash = root.str("catalogHash");
    idx.version = root.str("version");
    idx.catalogBytes = root.integer("catalogBytes");
    idx.classV = int(root.integer("classV"));
    const JVal& entries = root.get("entries");
    if (entries.type != JVal::Array) { err = "índice: formato inválido"; return false; }
    idx.entries.reserve(entries.array.size());
    for (const JVal& j : entries.array) {
        if (j.type != JVal::Object) continue;
        StoreIndexEntry e;
        e.id = j.str("id");
        e.category = int(j.integer("category"));
        e.title = j.str("title");
        e.genre = j.str("genre");
        e.year = j.str("year");
        e.size = j.str("size");
        e.topicId = j.str("topicId");
        e.cover = j.str("cover");
        e.format = j.str("format");
        e.interfaceLang = j.str("interfaceLang");
        e.sizeBytes = j.integer("sizeBytes");
        e.yearValue = int(j.integer("yearValue"));
        e.offset = j.integer("offset");
        if (e.title.empty()) continue;
        idx.entries.push_back(std::move(e));
    }
    return true;
}

bool readGameRecord(const std::string& path, uint64_t offset, StoreGame& game, std::string& err) {
    std::ifstream f(path, std::ios::binary);
    if (!f.is_open()) { err = "arquivo: não dá para ler " + path; return false; }
    f.seekg(std::streamoff(offset), std::ios::beg);
    if (!f) { err = "registro: offset inválido"; return false; }
    // Lê até as chaves do objeto balancearem (strings e escapes considerados).
    int depth = 0;
    bool inStr = false, esc = false;
    std::string rec;
    char c;
    while (f.get(c)) {
        rec += c;
        if (inStr) {
            if (esc) esc = false;
            else if (c == '\\') esc = true;
            else if (c == '"') inStr = false;
        } else {
            if (c == '"') inStr = true;
            else if (c == '{') ++depth;
            else if (c == '}') {
                --depth;
                if (depth == 0) break;
            }
        }
        if (rec.size() > (8u << 20)) { err = "registro grande demais"; return false; }
    }
    if (depth != 0 || rec.empty()) { err = "registro incompleto no offset"; return false; }
    JVal root;
    if (!parseStoreJson(rec, root, err)) return false;
    if (root.type != JVal::Object) { err = "registro não é objeto"; return false; }
    fillGameFromJson(root, game);
    return true;
}

} // namespace sfm::store