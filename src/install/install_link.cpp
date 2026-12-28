// Switch File Manager — normalização de links para instalação de jogos.
// Sem dependências do Switch (testado no host).
#include "games/game_install.h"

#include <cctype>

namespace sfm::games {
namespace {
std::string trim(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && std::isspace(static_cast<unsigned char>(s[a]))) ++a;
    while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) --b;
    return s.substr(a, b - a);
}
bool validId(const std::string& id) {
    if (id.size() < 10 || id.size() > 200) return false;
    for (unsigned char c : id)
        if (!std::isalnum(c) && c != '-' && c != '_') return false;
    return true;
}
// Valor de um parâmetro da query (?a=1&b=2).
std::string queryValue(const std::string& url, const std::string& key) {
    const size_t q = url.find('?');
    if (q == std::string::npos) return {};
    size_t pos = q + 1;
    while (pos < url.size()) {
        size_t end = url.find_first_of("&#", pos);
        if (end == std::string::npos) end = url.size();
        const std::string pair = url.substr(pos, end - pos);
        if (pair.compare(0, key.size() + 1, key + "=") == 0) return pair.substr(key.size() + 1);
        if (end < url.size() && url[end] == '#') break;
        pos = end + 1;
    }
    return {};
}
std::string hostOf(const std::string& url) {
    const size_t start = url.find("://") + 3;
    size_t end = url.find_first_of("/?#", start);
    if (end == std::string::npos) end = url.size();
    std::string host = url.substr(start, end - start);
    const size_t at = host.rfind('@');
    if (at != std::string::npos) host = host.substr(at + 1);
    const size_t colon = host.find(':');
    if (colon != std::string::npos) host = host.substr(0, colon);
    for (auto& c : host) c = char(std::tolower(static_cast<unsigned char>(c)));
    return host;
}
} // namespace

std::string normalizeLink(const std::string& raw) {
    std::string url = trim(raw);
    if (url.empty() || url.size() > 2048) return {};
    for (unsigned char c : url)
        if (c <= 0x20 || c == 0x7f) return {};
    std::string lowerUrl = url;
    for (auto& c : lowerUrl) c = char(std::tolower(static_cast<unsigned char>(c)));
    if (lowerUrl.compare(0, 7, "http://") != 0 && lowerUrl.compare(0, 8, "https://") != 0) {
        if (lowerUrl.find("://") != std::string::npos) return {};
        url = "https://" + url;
    }
    const std::string host = hostOf(url);
    if (host.empty() || host.find('.') == std::string::npos) return {};

    // Google Drive: /file/d/<id>/..., /open?id=<id>, /uc?id=<id>
    if (host == "drive.google.com" || host == "docs.google.com" || host == "drive.usercontent.google.com") {
        std::string id;
        const size_t marker = url.find("/d/");
        if (marker != std::string::npos) {
            const size_t start = marker + 3;
            size_t end = url.find_first_of("/?#", start);
            if (end == std::string::npos) end = url.size();
            id = url.substr(start, end - start);
        } else {
            id = queryValue(url, "id");
        }
        if (validId(id)) return "https://drive.usercontent.google.com/download?id=" + id + "&export=download&confirm=t";
        return {};
    }
    // Dropbox: dl=0 (página) vira dl=1 (arquivo).
    if (host == "dropbox.com" || host == "www.dropbox.com") {
        const size_t dl = url.find("dl=0");
        if (dl != std::string::npos && (url[dl - 1] == '?' || url[dl - 1] == '&')) return url.replace(dl, 4, "dl=1");
        if (queryValue(url, "dl").empty()) return url + (url.find('?') == std::string::npos ? "?dl=1" : "&dl=1");
    }
    return url;
}

std::string normalizeServerAddress(const std::string& raw) {
    const std::string typed = trim(raw);
    if (typed.empty() || typed.find("://") != std::string::npos) return normalizeLink(typed);
    return normalizeLink("http://" + typed);
}

std::string linkFileName(const std::string& url) {
    std::string path = url.substr(0, url.find_first_of("?#"));
    const size_t slash = path.find_last_of('/');
    std::string raw = slash == std::string::npos ? path : path.substr(slash + 1), out;
    for (size_t i = 0; i < raw.size(); ++i) {
        if (raw[i] == '%' && i + 2 < raw.size() && std::isxdigit(static_cast<unsigned char>(raw[i + 1])) &&
            std::isxdigit(static_cast<unsigned char>(raw[i + 2]))) {
            out += char(std::stoi(raw.substr(i + 1, 2), nullptr, 16));
            i += 2;
        } else if (raw[i] == '+') {
            out += ' ';
        } else {
            out += raw[i];
        }
    }
    return out;
}

std::vector<std::string> parseListing(const std::string& html, const std::string& base) {
    std::vector<std::string> links;
    const size_t schemeEnd = base.find("://");
    if (schemeEnd == std::string::npos) return links;
    const size_t hostEnd = base.find('/', schemeEnd + 3);
    const std::string origin = hostEnd == std::string::npos ? base : base.substr(0, hostEnd);
    std::string folder = base.substr(0, base.find_first_of("?#"));
    if (folder.size() <= origin.size()) folder = origin + "/";
    else if (folder.back() != '/') folder = folder.substr(0, folder.find_last_of('/') + 1);
    for (size_t pos = 0; (pos = html.find("href=", pos)) != std::string::npos;) {
        pos += 5;
        if (pos >= html.size()) break;
        const char quote = html[pos];
        size_t start = pos, end;
        if (quote == '"' || quote == '\'') { start = pos + 1; end = html.find(quote, start); }
        else end = html.find_first_of(" >\t\r\n", start);
        if (end == std::string::npos) break;
        std::string href = html.substr(start, end - start);
        pos = end;
        for (size_t amp; (amp = href.find("&amp;")) != std::string::npos;) href.replace(amp, 5, "&");
        if (href.empty() || href[0] == '#' || href.compare(0, 7, "mailto:") == 0 || href.compare(0, 11, "javascript:") == 0) continue;
        std::string absolute;
        if (href.compare(0, 7, "http://") == 0 || href.compare(0, 8, "https://") == 0) absolute = href;
        else if (href.compare(0, 2, "//") == 0) absolute = base.substr(0, schemeEnd + 1) + href;
        else if (href[0] == '/') absolute = origin + href;
        else absolute = folder + href;
        if (!isInstallable(linkFileName(absolute))) continue;
        bool seen = false;
        for (const auto& link : links) if (link == absolute) { seen = true; break; }
        if (!seen) links.push_back(absolute);
    }
    return links;
}
} // namespace sfm::games
