// Switch File Manager — idiomas (0.17).
// O texto do app é escrito em português no código. Esta camada troca a frase
// inteira pela tradução na hora de desenhar (janelas, telas e rótulos).
// Frase sem tradução aparece em português: nunca some nem quebra a tela.
// "Rótulo: valor" é traduzido em duas partes ("Tema: Claro" -> "Theme: Light").
#pragma once
#include <string>
#include <unordered_map>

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

inline const std::unordered_map<std::string, const Entry *> &index() {
    static const std::unordered_map<std::string, const Entry *> map = [] {
        std::unordered_map<std::string, const Entry *> m;
        for (const auto &e : kTable) m.emplace(e.pt, &e);
        return m;
    }();
    return map;
}

inline std::string trLine(const std::string &pt, Lang lang, bool split = true) {
    const auto &map = index();
    const auto it = map.find(pt);
    if (it != map.end()) return lang == Lang::En ? it->second->en : it->second->es;
    if (!split) return pt;
    const size_t colon = pt.find(": ");
    if (colon != std::string::npos && colon > 0) {
        const auto head = map.find(pt.substr(0, colon));
        const auto tail = map.find(pt.substr(colon + 2));
        if (head != map.end() || tail != map.end())
            return (head != map.end() ? (lang == Lang::En ? head->second->en : head->second->es) : pt.substr(0, colon)) +
                   std::string(": ") +
                   (tail != map.end() ? (lang == Lang::En ? tail->second->en : tail->second->es) : pt.substr(colon + 2));
    }
    return pt;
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

// Traduz frase inteira e, se não achar, cada linha separada por \n.
inline std::string tr(const std::string &pt) {
    if (isLiteral(pt)) return pt.substr(1);
    const Lang lang = effective();
    if (lang == Lang::Pt || pt.empty()) return pt;
    if (pt.find('\n') == std::string::npos) return trLine(pt, lang);
    const auto &map = index();
    if (map.count(pt)) return trLine(pt, lang);
    std::string out;
    size_t at = 0;
    while (true) {
        const size_t end = pt.find('\n', at);
        out += trLine(pt.substr(at, end == std::string::npos ? std::string::npos : end - at), lang);
        if (end == std::string::npos) break;
        out += '\n';
        at = end + 1;
    }
    return out;
}

} // namespace sfm::i18n
