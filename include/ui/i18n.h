// Switch File Manager — idiomas (0.17).
// O texto do app é escrito em português no código. Esta camada troca a frase
// inteira pela tradução na hora de desenhar (janelas, telas e rótulos).
// Frase sem tradução aparece em português: nunca some nem quebra a tela.
// "Rótulo: valor" é traduzido em duas partes ("Tema: Claro" -> "Theme: Light").
#pragma once
#include <string>
#include <map>
#include <vector>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace sfm::i18n {

enum class Lang { Auto, Pt, En, Es };

struct Entry { const char *pt, *en, *es; };
inline const Entry kTable[] = {
#include "ui/i18n_table.inc"
};

inline Lang &chosen() { static Lang value = Lang::Auto; return value; }
inline Lang &systemLang() { static Lang value = Lang::Pt; return value; }
inline Lang current() { return chosen(); }
inline Lang effective() { return chosen() == Lang::Auto ? systemLang() : chosen(); }
inline void set(Lang lang) { chosen() = lang; }
inline void setSystem(Lang lang) { systemLang() = lang == Lang::Auto ? Lang::Pt : lang; }

inline const char *languageName(Lang lang) {
    switch (lang) {
    case Lang::Pt: return "Português";
    case Lang::En: return "English";
    case Lang::Es: return "Español";
    default: return "Automático (idioma do console)";
    }
}
inline const char *languageCode(Lang lang) {
    switch (lang) {
    case Lang::Pt: return "pt";
    case Lang::En: return "en";
    case Lang::Es: return "es";
    default: return "auto";
    }
}
inline Lang fromCode(const std::string &code) {
    if (code == "pt") return Lang::Pt;
    if (code == "en") return Lang::En;
    if (code == "es") return Lang::Es;
    return Lang::Auto;
}

// std::map em vez de unordered_map: mesmo lookup por frase, sem depender
// dos símbolos fora de linha do unordered_map (mais portável entre
// toolchains — ver testes de host no termux/clang).
inline const std::map<std::string, const Entry *> &index() {
    static const std::map<std::string, const Entry *> map = [] {
        std::map<std::string, const Entry *> m;
        for (const auto &e : kTable) m.emplace(e.pt, &e);
        return m;
    }();
    return map;
}

inline const char *pick(const Entry *e, Lang lang) { return lang == Lang::En ? e->en : e->es; }

// Números e tamanhos viram "#" para achar a frase-modelo ("Instalar todos (3)"
// -> "Instalar todos (#)"); na tradução cada "#" recebe o valor original, na ordem.
inline bool templated(const std::string &pt, Lang lang, std::string &out) {
    static const char *const units[] = {"KiB", "MiB", "GiB", "TiB", "KB", "MB", "GB", "TB", "B", "%"};
    std::string key;
    std::vector<std::string> values;
    for (size_t i = 0; i < pt.size();) {
        const unsigned char c = static_cast<unsigned char>(pt[i]);
        const bool wordBefore = i > 0 && (isalpha(static_cast<unsigned char>(pt[i - 1])) || pt[i - 1] == '_');
        if (!isdigit(c) || wordBefore) { key += pt[i++]; continue; }
        size_t j = i;
        while (j < pt.size() && isdigit(static_cast<unsigned char>(pt[j]))) ++j;
        if (j + 1 < pt.size() && (pt[j] == '.' || pt[j] == ',') && isdigit(static_cast<unsigned char>(pt[j + 1]))) {
            ++j;
            while (j < pt.size() && isdigit(static_cast<unsigned char>(pt[j]))) ++j;
        }
        size_t k = j;
        if (k < pt.size() && pt[k] == ' ') ++k;
        for (const char *u : units) {
            const size_t n = strlen(u);
            if (pt.compare(k, n, u) == 0 && (k + n == pt.size() || !isalnum(static_cast<unsigned char>(pt[k + n])))) { j = k + n; break; }
        }
        values.push_back(pt.substr(i, j - i));
        key += '#';
        i = j;
    }
    if (values.empty()) return false;
    const auto &map = index();
    const auto it = map.find(key);
    if (it == map.end()) return false;
    out.clear();
    size_t v = 0;
    for (const char *t = pick(it->second, lang); *t; ++t) {
        if (*t == '#' && v < values.size()) out += values[v++];
        else out += *t;
    }
    return true;
}

// Frase inteira ou frase-modelo com números.
inline bool lookup(const std::string &pt, Lang lang, std::string &out) {
    const auto &map = index();
    const auto it = map.find(pt);
    if (it != map.end()) { out = pick(it->second, lang); return true; }
    return templated(pt, lang, out);
}

#ifdef HOST_TEST
// Testes no computador: SFM_I18N_MISSES=arquivo anota toda frase sem tradução.
inline void noteMiss(const std::string &pt) {
    if (const char *file = getenv("SFM_I18N_MISSES"))
        if (FILE *f = fopen(file, "a")) { fprintf(f, "%s\n", pt.c_str()); fclose(f); }
}
#else
inline void noteMiss(const std::string &) {}
#endif

inline std::string trLine(const std::string &pt, Lang lang, bool split = true) {
    std::string out;
    if (lookup(pt, lang, out)) return out;
    if (!split) { noteMiss(pt); return pt; }
    const size_t colon = pt.find(": ");
    if (colon != std::string::npos && colon > 0) {
        std::string head, tail;
        const bool h = lookup(pt.substr(0, colon), lang, head), t = lookup(pt.substr(colon + 2), lang, tail);
        if (h || t) {
            if (!t) noteMiss(pt.substr(colon + 2));
            return (h ? head : pt.substr(0, colon)) + ": " + (t ? tail : pt.substr(colon + 2));
        }
    }
    // Várias frases numa linha ("Download não iniciado. " + motivo): uma por uma.
    std::string result;
    bool any = false;
    size_t at = 0;
    while (at < pt.size()) {
        size_t end = std::string::npos;
        for (const char *mark : {". ", "? ", "! "}) {
            const size_t m = pt.find(mark, at);
            if (m != std::string::npos && (end == std::string::npos || m < end)) end = m;
        }
        const std::string sentence = pt.substr(at, end == std::string::npos ? std::string::npos : end + 1 - at);
        std::string piece;
        if (lookup(sentence, lang, piece)) { result += piece; any = true; }
        else { result += sentence; if (sentence.size() > 2) noteMiss(sentence); }
        if (end == std::string::npos) break;
        result += ' ';
        at = end + 2;
    }
    return any ? result : pt;
}

// Só a frase inteira, sem dividir "Rótulo: valor" nem linhas. Usada no
// desenho de textos soltos, onde pode haver nome de arquivo ou de jogo.
// Texto marcado como literal (nome de arquivo, jogo, pasta): nunca é traduzido.
inline constexpr char kLiteral = '\x01';
inline std::string literal(const std::string &value) { return std::string(1, kLiteral) + value; }
inline bool isLiteral(const std::string &value) { return !value.empty() && value[0] == kLiteral; }

inline std::string trExact(const std::string &pt) {
    if (isLiteral(pt)) return pt.substr(1);
    const Lang lang = effective();
    if (lang == Lang::Pt || pt.empty()) return pt;
    return trLine(pt, lang, false);
}

inline std::string joinLines(const std::vector<std::string> &lines, size_t from, size_t to) {
    std::string out = lines[from];
    for (size_t k = from + 1; k <= to; ++k) out += ' ' + lines[k];
    return out;
}

// Traduz frase inteira e, se não achar, cada linha separada por \n.
inline std::string tr(const std::string &pt) {
    if (isLiteral(pt)) return pt.substr(1);
    const Lang lang = effective();
    if (lang == Lang::Pt || pt.empty()) return pt;
    if (pt.find('\n') == std::string::npos) return trLine(pt, lang);
    std::string whole;
    if (lookup(pt, lang, whole)) return whole;
    // Mensagem quebrada em linhas pelo app (wrapText): junta as linhas que
    // formam uma frase conhecida antes de traduzir; a janela quebra de novo.
    std::vector<std::string> lines;
    for (size_t at = 0;;) {
        const size_t end = pt.find('\n', at);
        lines.push_back(pt.substr(at, end == std::string::npos ? std::string::npos : end - at));
        if (end == std::string::npos) break;
        at = end + 1;
    }
    std::string out;
    for (size_t i = 0; i < lines.size();) {
        size_t used = i;
        std::string piece;
        bool found = false;
        for (size_t j = lines.size() - 1; j > i && !found; --j)
            if (lookup(joinLines(lines, i, j), lang, piece)) { found = true; used = j; }
        if (!found) piece = trLine(lines[i], lang);
        if (!out.empty()) out += '\n';
        out += piece;
        i = used + 1;
    }
    return out;
}

} // namespace sfm::i18n
