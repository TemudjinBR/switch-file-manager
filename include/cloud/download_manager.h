#pragma once
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace gd::downloads {
enum class State { Connecting, Downloading, Retrying, Paused, Restarting, Validating, Finalizing, Completed, Cancelled, Failed };
enum class Action { Continue, Pause, Cancel };
enum class Kind { Network, Storage, Protocol, Authorization };
struct Error {
    Kind kind = Kind::Protocol;
    std::string stage;
    int code = 0;
    std::string message;
    std::string path;
    unsigned result = 0;
};
struct Remote { std::string id, version, mediaTag; uint64_t size = 0; };
struct Status {
    State state = State::Connecting;
    uint64_t current = 0, total = 0, networkBytes = 0;
    unsigned attempt = 1, maxAttempts = 6, delayMs = 0;
    std::string reason;
};
struct Observer {
    virtual ~Observer() = default;
    virtual bool bytes(uint64_t) { return true; }
    virtual Action action() { return Action::Continue; }
    virtual void update(const Status&) {}
    virtual bool restart(const std::string&) { return true; }
};
struct Fetch {
    int http = 0;
    bool complete = false, headersValid = false, retryable = true, restart = false;
    std::string mediaTag;
};
using Writer = std::function<bool(const uint8_t*, size_t)>;
struct Transport {
    virtual ~Transport() = default;
    virtual bool inspect(const std::string& id, Remote& remote, Error& error) = 0;
    virtual Fetch fetch(const Remote& remote, uint64_t first, uint64_t last, const Writer& write, Error& error) = 0;
};
struct Policy {
    unsigned maxRetries = 5, baseDelayMs = 1000, maxDelayMs = 10000; uint64_t chunkBytes = 8u << 20;
    bool largeFile = false; // arquivo > 4 GiB: parcial criado como arquivo de concatenação
};
struct Job {
    std::string key, owner, id, destination;
    std::string recoveredFrom; // diagnóstico transitório; formato SFMDL2 permanece igual
    Remote remote;
    uint64_t offset = 0, generation = 0;
    uint32_t checksum = 0;
    State state = State::Connecting;
};
const char* label(State state);
bool run(const std::string& area, const std::string& owner, const std::string& id,
         const std::string& destination, Transport& transport, Observer* observer, Error& error, Policy policy = {});
struct Issue {
    std::string path, stage, action;
    int code = 0;
};
bool list(const std::string &area, const std::string &owner, std::vector<Job> &jobs, unsigned &invalid,
          Error &error, std::vector<Issue> *issues = nullptr);
bool cancel(const std::string& area, const std::string& owner, const Job& job, Error& error);
#ifdef HOST_TEST
void testFailure(const std::string& stage, int code);
void testCrash(const std::string& stage);
#endif
}
