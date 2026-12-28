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
} // namespace sfm::games
