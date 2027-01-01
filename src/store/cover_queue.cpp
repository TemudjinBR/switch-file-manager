// Switch File Manager — fila de capas (ver store/cover_queue.h).
#include "store/cover_queue.h"

#include "store/catalog.h"

#include <algorithm>

namespace sfm::store {
namespace {
std::string hostOf(const std::string& url) {
    const size_t at = url.find("://");
    if (at == std::string::npos) return url;
    return url.substr(at + 3, url.find('/', at + 3) - at - 3);
}
} // namespace

std::vector<std::string> imageSources(const std::string& url) {
    std::vector<std::string> out{url};
    for (int from : {0, 1}) {
        const std::string base = mirrorBaseUrl(from);
        if (url.compare(0, base.size(), base) == 0) out.push_back(mirrorBaseUrl(1 - from) + url.substr(base.size()));
    }
    return out;
}

void CoverQueue::want(std::vector<ImageWant> visible) { wanted_ = std::move(visible); }

bool CoverQueue::next(uint64_t now, ImageFetch& job) {
    if (flying_.size() >= parallel_) return false;
    for (const ImageWant& image : wanted_) {
        if (image.key.empty() || image.url.empty() || flying_.count(image.key) || unavailable(image.key)) continue;
        const auto absent = missing_.find(image.key);
        for (const std::string& url : imageSources(image.url)) {
            const std::string host = hostOf(url);
            if (absent != missing_.end() && absent->second.count(host)) continue;
            Host& state = hosts_[host];
            if (state.notBefore > now) continue;
            // Depois de um 429 o ritmo cai: 250 ms, 500 ms, 1 s… até 4 s.
            state.notBefore = now + std::min<uint64_t>(4000, gap_ << std::min(state.limited, 4u));
            flying_.insert(image.key);
            job = {image.key, url, host};
            return true;
        }
    }
    return false;
}

void CoverQueue::finish(const ImageFetch& job, FetchOutcome outcome, int retryAfterSeconds, uint64_t now) {
    flying_.erase(job.key);
    Host& state = hosts_[job.host];
    auto hold = [&](uint64_t ms) { state.notBefore = std::max(state.notBefore, now + ms); state.streak = 0; };
    switch (outcome) {
        case FetchOutcome::Cancelled: break; // saiu da tela: não diz nada sobre o espelho
        case FetchOutcome::Ok:
            state.failures = 0;
            missing_.erase(job.key);
            wanted_.erase(std::remove_if(wanted_.begin(), wanted_.end(), [&](const ImageWant& w) { return w.key == job.key; }),
                          wanted_.end()); // chegou: não pede de novo
            if (++state.streak >= 20) { state.limited = 0; state.streak = 0; } // recuperou a confiança
            break;
        case FetchOutcome::Limited: {
            // O servidor manda no prazo; sem ele, 15 s, 30 s, 60 s… até 10 min.
            const uint64_t own = std::min<uint64_t>(600, 15u << std::min(state.limited, 6u));
            hold(1000 * (retryAfterSeconds > 0 ? uint64_t(std::clamp(retryAfterSeconds, 5, 900)) : own));
            ++state.limited;
            break;
        }
        case FetchOutcome::Missing: {
            auto& hosts = missing_[job.key];
            hosts.insert(job.host);
            const auto wanted = std::find_if(wanted_.begin(), wanted_.end(), [&](const ImageWant& w) { return w.key == job.key; });
            const auto sources = imageSources(wanted == wanted_.end() ? job.url : wanted->url);
            if (std::all_of(sources.begin(), sources.end(), [&](const std::string& u) { return hosts.count(hostOf(u)); }))
                unavailable_.insert(job.key);
            break;
        }
        case FetchOutcome::Failed: // sem rede ou erro do servidor: 2 s, 4 s, 8 s… até 1 min
            hold(1000 * std::min<uint64_t>(60, 2u << std::min(state.failures, 5u)));
            ++state.failures;
            break;
    }
}

uint64_t CoverQueue::waitFor(const std::string& host, uint64_t now) const {
    const auto it = hosts_.find(host);
    return it == hosts_.end() || it->second.notBefore <= now ? 0 : it->second.notBefore - now;
}

} // namespace sfm::store
