#pragma once
#include <cstdint>
#include <string>
#define SFM_LOG_SESSIONS_V2 1
namespace sfm_diag {
enum class Level { Info, Warning, Error };
struct Options {
    uint64_t rotationBytes = 1024 * 1024, totalBytes = 64 * 1024 * 1024;
    unsigned activeFiles = 8, repeatWindowMs = 60000;
    bool privatePaths = true;
};
bool beginSession(const std::string &version, const std::string &build, const std::string &executable,
                  Options options = {});
bool endSession();
void flushDue();
void protect(const std::string &value);
bool event(Level level, const std::string &component, const std::string &stage, int code,
           const std::string &message, const std::string &context = "");
bool write(const char *category, const std::string &message);
int lastErrorCode();
std::string sessionId();
struct SessionInfo {
    std::string id, version, build, executable, startUtc, currentUtc, offset;
    uint64_t elapsedMs = 0;
    bool active = false, recovery = false;
};
SessionInfo sessionInfo();
#ifdef HOST_TEST
void testClock(int64_t epoch, bool offsetKnown, int offsetSeconds);
void testFailure(const std::string &stage, int code);
#endif
}
