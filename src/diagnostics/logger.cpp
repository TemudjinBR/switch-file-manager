#include "core/paths.h"
#include "security/sha256.h"
#include "sfm_diag.h"
#include <algorithm>
#include <atomic>
#include <cctype>
#include <cerrno>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <dirent.h>
#include <fcntl.h>
#include <map>
#include <mutex>
#include <sys/stat.h>
#include <unistd.h>
#include <vector>
#ifdef __SWITCH__
#include <switch.h>
#endif
namespace sfm_diag {
namespace {
SessionInfo information;
std::mutex mutex;
std::atomic<int> lastError{0};
Options options;
bool active = false;
std::string sid, marker, executable;
std::vector<std::string> secrets;
using Clock = std::chrono::steady_clock;
Clock::time_point started;
uint64_t budget = 0;
struct Pending {
    Level level;
    std::string component, stage, message, context;
    int code;
    uint64_t suppressed = 0;
    Clock::time_point emitted;
};
std::map<std::string, Pending> pending;
#ifdef HOST_TEST
bool clockOverride = false, knownOffset = false;
int clockOffset = 0;
int64_t clockEpoch = 0;
std::string faultStage;
int faultCode = 0;
#endif
bool failure(int code) {
    if (!code)
        code = EIO;
    if (lastError.exchange(code) != code)
        fprintf(stderr, "Switch File Manager: falha no log (errno=%d)\n", code);
    return false;
}
bool before(const char *stage) {
#ifdef HOST_TEST
    if (faultStage == stage) {
        faultStage.clear();
        errno = faultCode;
        return false;
    }
#else
    (void)stage;
#endif
    return true;
}
std::string digest(const std::string &value) {
    sfm::security::Sha256 hash;
    hash.update(reinterpret_cast<const uint8_t *>(value.data()), value.size());
    return hash.finish();
}
bool directory(const std::string &path) {
    struct stat st {};
    if (lstat(path.c_str(), &st) == 0)
        return S_ISDIR(st.st_mode) || failure(ENOTDIR);
    if (errno != ENOENT)
        return failure(errno);
    size_t slash = path.find_last_of('/');
    if (slash != std::string::npos && slash > 5 && !directory(path.substr(0, slash)))
        return false;
    if (mkdir(path.c_str(), 0700) != 0 && errno != EEXIST)
        return failure(errno);
    return true;
}
bool moveExclusive(const std::string &from, const std::string &to) {
    struct stat st {};
    if (lstat(to.c_str(), &st) == 0) {
        errno = EEXIST;
        return false;
    }
    if (errno != ENOENT)
        return false;
    // Somente um processo SFM escreve logs no Switch; nunca substituir um arquivo existente.
    return rename(from.c_str(), to.c_str()) == 0;
}
bool writeBytes(const std::string &path, const std::string &text, bool exclusive) {
    int flags = O_WRONLY | O_CREAT | (exclusive ? O_EXCL : O_APPEND);
#ifdef O_NOFOLLOW
    flags |= O_NOFOLLOW;
#endif
    int fd = open(path.c_str(), flags, 0600);
    if (fd < 0)
        return failure(errno);
    size_t at = 0;
    int cause = 0;
    while (at < text.size()) {
        ssize_t n = before("gravar") ? ::write(fd, text.data() + at, text.size() - at) : -1;
        if (n < 0 && errno == EINTR)
            continue;
        if (n <= 0) {
            cause = n < 0 ? errno : EIO;
            break;
        }
        at += size_t(n);
    }
    if (!cause && (!before("sincronizar") || fsync(fd) != 0))
        cause = errno;
    int closed = close(fd);
    if (closed && !cause)
        cause = errno;
    return cause ? failure(cause) : true;
}
std::string readSmall(const std::string &path) {
    struct stat st {};
    if (lstat(path.c_str(), &st) != 0 || !S_ISREG(st.st_mode) || st.st_size < 0 || st.st_size > 4096)
        return "";
    int fd = open(path.c_str(), O_RDONLY);
    if (fd < 0)
        return "";
    char b[4096];
    ssize_t n = read(fd, b, sizeof b);
    close(fd);
    return n > 0 ? std::string(b, size_t(n)) : std::string();
}
struct Time {
    std::string utc, offset;
    bool valid = false;
};
Time now() {
    time_t value = time(nullptr);
    bool known = false;
    int offset = 0;
#ifdef HOST_TEST
    if (clockOverride) {
        value = time_t(clockEpoch);
        known = knownOffset;
        offset = clockOffset;
    } else
#endif
    {
#ifdef __SWITCH__
        Result rc = timeInitialize();
        if (R_SUCCEEDED(rc)) {
            TimeCalendarTime calendar{};
            TimeCalendarAdditionalInfo additional{};
            rc = timeToCalendarTimeWithMyRule(uint64_t(value), &calendar, &additional);
            if (R_SUCCEEDED(rc)) {
                known = true;
                offset = additional.offset;
            }
            timeExit();
        }
#else
        struct tm local {};
        if (localtime_r(&value, &local)) {
#if defined(__GLIBC__) || defined(__APPLE__)
            known = true;
            offset = int(local.tm_gmtoff);
#endif
        }
#endif
    }
    Time result;
    result.valid = int64_t(value) >= 1577836800LL && int64_t(value) <= 4102444800LL;
    if (result.valid) {
        struct tm utc {};
        char stamp[40];
        if (gmtime_r(&value, &utc) && strftime(stamp, sizeof stamp, "%Y-%m-%dT%H:%M:%SZ", &utc))
            result.utc = stamp;
        else
            result.valid = false;
    }
    if (!result.valid)
        result.utc = "relogio-invalido(epoch=" + std::to_string(int64_t(value)) + ")";
    if (known && offset >= -86400 && offset <= 86400) {
        char text[20];
        snprintf(text, sizeof text, "%c%02d:%02d", offset < 0 ? '-' : '+', abs(offset) / 3600,
                 abs(offset) / 60 % 60);
        result.offset = text;
    } else
        result.offset = "fuso-nao-identificado";
    return result;
}
std::string escaped(std::string text) {
    std::string out;
    for (unsigned char c : text) {
        if (c == '\n')
            out += "\\n";
        else if (c == '\r')
            out += "\\r";
        else if (c == '\t')
            out += "\\t";
        else if (c < 32 || c == 127)
            out += '?';
        else
            out += char(c);
    }
    return out;
}
std::string lower(std::string value) {
    for (char &c : value)
        c = char(std::tolower(static_cast<unsigned char>(c)));
    return value;
}
std::string scrub(std::string text) {
    for (const auto &secret : secrets) {
        size_t at = 0;
        while ((at = text.find(secret, at)) != std::string::npos) {
            text.replace(at, secret.size(), "[REDACTED]");
            at += 10;
        }
    }
    const std::vector<std::string> keys = {"access_token",  "refresh_token", "client_secret",
                                           "authorization", "password",      "senha",
                                           "token",         "oauth_code",    "code_verifier"};
    for (const auto &key : keys) {
        size_t start = 0;
        for (;;) {
            std::string folded = lower(text);
            size_t at = folded.find(key, start);
            if (at == std::string::npos)
                break;
            size_t p = at + key.size();
            if (at && std::isalnum(static_cast<unsigned char>(text[at - 1]))) {
                start = p;
                continue;
            }
            if (p < text.size() && text[p] == '"')
                ++p;
            while (p < text.size() && text[p] == ' ')
                ++p;
            if (p >= text.size() || (text[p] != '=' && text[p] != ':')) {
                start = p;
                continue;
            }
            ++p;
            while (p < text.size() && text[p] == ' ')
                ++p;
            bool quoted = p < text.size() && text[p] == '"';
            if (quoted)
                ++p;
            size_t end = p;
            if (key == "authorization")
                while (end < text.size() && text[end] != '\n' && text[end] != '\r' && text[end] != ',')
                    ++end;
            else
                while (end < text.size() &&
                       (quoted ? text[end] != '"'
                               : text[end] != '&' && text[end] != ',' &&
                                     !std::isspace(static_cast<unsigned char>(text[end]))))
                    ++end;
            text.replace(p, end - p, "[REDACTED]");
            start = p + 10;
        }
    }
    size_t at = 0;
    while ((at = text.find('@', at)) != std::string::npos) {
        auto allowed = [](char c) {
            return std::isalnum(static_cast<unsigned char>(c)) || c == '.' || c == '_' || c == '-' ||
                   c == '+' || c == '%';
        };
        size_t first = at, last = at + 1;
        while (first && allowed(text[first - 1]))
            --first;
        while (last < text.size() && allowed(text[last]))
            ++last;
        if (first < at && last > at + 1) {
            text.replace(first, last - first, "[EMAIL]");
            at = first + 7;
        } else
            ++at;
    }
    if (options.privatePaths) {
        size_t p = 0;
        while ((p = text.find("sdmc:/", p)) != std::string::npos) {
            bool technical =
                text.compare(p, strlen(sfm::paths::kAppRoot), sfm::paths::kAppRoot) == 0 ||
                text.compare(p, strlen(sfm::paths::kLegacyConfigDir), sfm::paths::kLegacyConfigDir) == 0 ||
                text.compare(p, strlen(sfm::paths::kLegacyAppRoot), sfm::paths::kLegacyAppRoot) == 0 ||
                (!executable.empty() && text.compare(p, executable.size(), executable) == 0);
            if (technical) {
                p += 6;
                continue;
            }
            size_t end = text.find_first_of("\n\r;\"", p);
            if (end == std::string::npos)
                end = text.size();
            for (const char *field : {" errno=", " Result=", " codigo=", " bytes=", " etapa=", " recebidos=",
                                      " publicados=", " destino=", " real=", " virtual="}) {
                size_t q = text.find(field, p + 6);
                if (q != std::string::npos)
                    end = std::min(end, q);
            }
            std::string replacement = "sdmc:/[privado:" + digest(text.substr(p, end - p)).substr(0, 12) + "]";
            text.replace(p, end - p, replacement);
            p += replacement.size();
        }
    }
    return escaped(text);
}
bool archive(const std::string &from) {
    std::string dir = std::string(sfm::paths::kBackupDir) + "/logs";
    if (!directory(dir))
        return false;
    for (uint64_t i = 0; i < 1000000; ++i) {
        std::string target = dir + "/sfm-" + sid + "-" + std::to_string(i) + ".log";
        if (moveExclusive(from, target))
            return true;
        if (errno != EEXIST)
            return failure(errno);
    }
    return failure(EOVERFLOW);
}
bool rotate(uint64_t incoming) {
    struct stat st {};
    if (lstat(sfm::paths::kLogFile, &st) != 0)
        return errno == ENOENT ? true : failure(errno);
    if (!S_ISREG(st.st_mode))
        return failure(EINVAL);
    if (st.st_size <= 0 || uint64_t(st.st_size) + incoming <= options.rotationBytes)
        return true;
    std::string base = sfm::paths::kLogFile;
    for (unsigned i = options.activeFiles; i > 0; --i) {
        std::string from = base + "." + std::to_string(i);
        if (lstat(from.c_str(), &st) == 0) {
            if (!S_ISREG(st.st_mode))
                return failure(EINVAL);
            if (i == options.activeFiles) {
                if (!archive(from))
                    return false;
            } else if (!moveExclusive(from, base + "." + std::to_string(i + 1)))
                return failure(errno);
        } else if (errno != ENOENT)
            return failure(errno);
    }
    return moveExclusive(base, base + ".1") ? true : failure(errno);
}
const char *levelName(Level level) {
    return level == Level::Error ? "ERRO" : level == Level::Warning ? "AVISO" : "INFO";
}
bool append(Level level, const std::string &component, const std::string &stage, int code,
            const std::string &message, const std::string &context, const std::string &id) {
    Time stamp = now();
    std::string line = "[" + stamp.utc + "] [" + levelName(level) + "] [" + scrub(component) +
                       "] sid=" + sid + " offset=" + stamp.offset + " codigo=" + std::to_string(code) +
                       " etapa=" + scrub(stage) + " evento=" + id +
                       (context.empty() ? "" : " contexto=" + scrub(context)) + " msg=" + scrub(message) +
                       "\n";
    if (options.totalBytes && (budget >= options.totalBytes || line.size() > options.totalBytes - budget))
        return failure(ENOSPC);
    if (!rotate(line.size()) || !writeBytes(sfm::paths::kLogFile, line, false))
        return false;
    budget += line.size();
    lastError = 0;
    return true;
}
bool flush(Pending &value, const std::string &id) {
    if (!value.suppressed)
        return true;
    uint64_t count = value.suppressed;
    if (!append(value.level, value.component, value.stage, value.code,
                "Resumo: suprimidos=" + std::to_string(count), value.context, id))
        return false;
    value.suppressed = 0;
    value.emitted = Clock::now();
    return true;
}
bool record(Level level, const std::string &component, const std::string &stage, int code,
            const std::string &message, const std::string &context) {
    std::string key = digest(std::to_string(int(level)) + "|" + component + "|" + stage + "|" +
                             std::to_string(code) + "|" + context + "|" + message)
                          .substr(0, 20);
    auto at = pending.find(key);
    auto instant = Clock::now();
    if (at != pending.end()) {
        ++at->second.suppressed;
        if (instant - at->second.emitted >= std::chrono::milliseconds(options.repeatWindowMs))
            return flush(at->second, key);
        return true;
    }
    if (pending.size() >= 512) {
        auto first = pending.begin();
        if (!flush(first->second, first->first))
            return false;
        pending.erase(first);
    }
    if (!append(level, component, stage, code, message, context, key))
        return false;
    pending.emplace(key, Pending{level, component, stage, message, context, code, 0, instant});
    return true;
}
uint64_t countBytes(const std::string &path, unsigned depth = 0) {
    if (depth > 4)
        return 0;
    DIR *dir = opendir(path.c_str());
    if (!dir)
        return 0;
    uint64_t total = 0;
    while (auto *e = readdir(dir)) {
        std::string name = e->d_name;
        if (name == "." || name == "..")
            continue;
        std::string full = path + "/" + name;
        struct stat st {};
        if (lstat(full.c_str(), &st) == 0) {
            if (S_ISDIR(st.st_mode))
                total += countBytes(full, depth + 1);
            else if (S_ISREG(st.st_mode) && name.find(".log") != std::string::npos && st.st_size > 0)
                total += uint64_t(st.st_size);
        }
    }
    closedir(dir);
    return total;
}
int configure() {
    std::string path = std::string(sfm::paths::kConfigDir) + "/logging.conf";
    struct stat st {};
    if (lstat(path.c_str(), &st) != 0)
        return errno == ENOENT ? 0 : errno;
    std::string text = readSmall(path);
    if (text.empty())
        return EINVAL;
    size_t start = 0;
    while (start < text.size()) {
        size_t end = text.find('\n', start);
        if (end == std::string::npos)
            end = text.size();
        std::string row = text.substr(start, end - start);
        start = end + 1;
        if (row.empty() || row[0] == '#')
            continue;
        size_t p = row.find('=');
        if (p == std::string::npos)
            return EINVAL;
        std::string key = row.substr(0, p), value = row.substr(p + 1);
        if (value.empty() || value.find_first_not_of("0123456789") != std::string::npos)
            return EINVAL;
        errno = 0;
        uint64_t n = strtoull(value.c_str(), nullptr, 10);
        if (errno == ERANGE)
            return EINVAL;
        if (key == "rotation_bytes" && n >= 4096 && n <= 64 * 1024 * 1024)
            options.rotationBytes = n;
        else if (key == "active_files" && n >= 1 && n <= 64)
            options.activeFiles = unsigned(n);
        else if (key == "total_bytes" && (n == 0 || (n >= 4096 && n <= 1024 * 1024 * 1024)))
            options.totalBytes = n;
        else if (key == "repeat_ms" && n >= 1 && n <= 3600000)
            options.repeatWindowMs = unsigned(n);
        else if (key == "private_paths" && n <= 1)
            options.privatePaths = n != 0;
        else
            return EINVAL;
    }
    return 0;
}
bool begin(const std::string &version, const std::string &build, const std::string &path, Options settings) {
    if (active)
        return failure(EALREADY);
    options = settings;
    executable = path;
    pending.clear();
    if (!options.activeFiles || !options.rotationBytes)
        return failure(EINVAL);
    if (!directory(sfm::paths::kLogDirectory))
        return false;
    std::vector<std::string> unclosed;
    uint64_t maximum = 0;
    DIR *dir = opendir(sfm::paths::kLogDirectory);
    if (!dir)
        return failure(errno);
    while (auto *e = readdir(dir)) {
        std::string name = e->d_name;
        if (name.rfind(".session-", 0) != 0 || name.size() != 34 || name.substr(29) != ".open")
            continue;
        std::string digits = name.substr(9, 20);
        if (digits.find_first_not_of("0123456789") != std::string::npos)
            continue;
        uint64_t n = strtoull(digits.c_str(), nullptr, 10);
        maximum = std::max(maximum, n);
        std::string base = std::string(sfm::paths::kLogDirectory) + "/" + name.substr(0, 29);
        struct stat st {};
        if (lstat((base + ".closed").c_str(), &st) != 0 && errno == ENOENT &&
            lstat((base + ".recovered").c_str(), &st) != 0 && errno == ENOENT &&
            readSmall(base + ".open").rfind("SFM_SESSION_2\n", 0) == 0)
            unclosed.push_back(base);
    }
    closedir(dir);
    for (unsigned attempt = 0; attempt < 1024; ++attempt) {
        if (maximum == UINT64_MAX)
            return failure(EOVERFLOW);
        char number[24];
        snprintf(number, sizeof number, "%020llu", (unsigned long long)++maximum);
        sid = "SFM-" + std::string(number);
        marker = std::string(sfm::paths::kLogDirectory) + "/.session-" + number;
        if (writeBytes(marker + ".open", "SFM_SESSION_2\n" + sid + "\n", true))
            break;
        if (errno != EEXIST)
            return false;
        if (attempt == 1023)
            return failure(EOVERFLOW);
    }
    Options safe = options;
    int configError = configure();
    if (configError)
        options = safe;
    budget =
        countBytes(sfm::paths::kLogDirectory) + countBytes(std::string(sfm::paths::kBackupDir) + "/logs");
    if (options.totalBytes && budget > options.totalBytes)
        return failure(ENOSPC);
    active = true;
    started = Clock::now();
    Time stamp = now();
    information = {sid, version, build, path, stamp.utc, stamp.utc, stamp.offset, 0, true, !unclosed.empty()};
    if (!append(Level::Info, "APP", "sessao-inicio", 0,
                "Switch File Manager; Inicio v" + version + "; SFM_BUILD:" + build + "; executavel=" + path +
                    "; inicio=" + stamp.utc + "; offset=" + stamp.offset +
                    "; recuperacao=" + (unclosed.empty() ? "0" : "1"),
                "", "sessao"))
        return false;
    for (const auto &previous : unclosed) {
        if (!append(Level::Warning, "APP", "sessao-recuperada", 0,
                    "Sessão anterior sem fechamento; evidência preservada", previous, "recuperacao"))
            return false;
        if (!writeBytes(previous + ".recovered", "SFM_RECOVERED_2\n" + sid + "\n", true) && errno != EEXIST)
            return false;
    }
    if (configError)
        append(Level::Warning, "LOGGER", "configuracao", configError,
               "logging.conf inválido/inacessível preservado; padrões em uso", "", "configuracao");
    return true;
}
} // namespace
int lastErrorCode() { return lastError.load(); }
SessionInfo sessionInfo() {
    std::lock_guard<std::mutex> guard(mutex);
    auto result = information;
    auto stamp = now();
    result.currentUtc = stamp.utc;
    result.offset = stamp.offset;
    result.active = active;
    if (active)
        result.elapsedMs =
            std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - started).count();
    return result;
}
std::string sessionId() {
    std::lock_guard<std::mutex> guard(mutex);
    return sid;
}
void protect(const std::string &value) {
    if (value.size() < 6)
        return;
    std::lock_guard<std::mutex> guard(mutex);
    if (std::find(secrets.begin(), secrets.end(), value) == secrets.end())
        secrets.push_back(value);
}
bool beginSession(const std::string &version, const std::string &build, const std::string &path,
                  Options settings) {
    std::lock_guard<std::mutex> guard(mutex);
    return begin(version, build, path, settings);
}
bool event(Level level, const std::string &component, const std::string &stage, int code,
           const std::string &message, const std::string &context) {
    std::lock_guard<std::mutex> guard(mutex);
    if (!active && !begin("não-informada", "não-informado", "", {}))
        return false;
    return record(level, component, stage, code, message, context);
}
bool write(const char *category, const std::string &message) {
    std::string component = category ? category : "APP", stage = "legado";
    int code = 0;
    size_t at = message.find("etapa=");
    if (at != std::string::npos) {
        size_t end = message.find_first_of(" ;\n\r", at + 6);
        stage = message.substr(at + 6, end == std::string::npos ? end : end - at - 6);
    }
    for (const char *key : {"errno=", "codigo="}) {
        at = message.find(key);
        if (at != std::string::npos) {
            code = atoi(message.c_str() + at + strlen(key));
            break;
        }
    }
    Level level = component == "ERRO" || code >= 400 || (code > 0 && code < 200) ? Level::Error : Level::Info;
    return event(level, component, stage, code, message);
}
void flushDue() {
    std::lock_guard<std::mutex> guard(mutex);
    if (!active)
        return;
    auto instant = Clock::now();
    for (auto &item : pending)
        if (instant - item.second.emitted >= std::chrono::milliseconds(options.repeatWindowMs))
            flush(item.second, item.first);
}
bool endSession() {
    std::lock_guard<std::mutex> guard(mutex);
    if (!active)
        return true;
    bool ok = true;
    for (auto &item : pending)
        if (!flush(item.second, item.first))
            ok = false;
    uint64_t duration = std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - started).count();
    if (!append(Level::Info, "APP", "sessao-fim", 0,
                "Encerramento normal; fim=" + now().utc + "; duracao_ms=" + std::to_string(duration), "",
                "sessao"))
        ok = false;
    if (ok && !writeBytes(marker + ".closed", "SFM_SESSION_CLOSED_2\n" + sid + "\n", true))
        ok = false;
    active = false;
    pending.clear();
    return ok;
}
#ifdef HOST_TEST
void testClock(int64_t epoch, bool known, int offset) {
    std::lock_guard<std::mutex> guard(mutex);
    clockOverride = true;
    clockEpoch = epoch;
    knownOffset = known;
    clockOffset = offset;
}
void testFailure(const std::string &stage, int code) {
    std::lock_guard<std::mutex> guard(mutex);
    faultStage = stage;
    faultCode = code;
}
#endif
} // namespace sfm_diag
