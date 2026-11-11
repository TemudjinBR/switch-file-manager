#include "cloud/session_preparation.h"
#include "gdrive.h"
#include "sfm_diag.h"
#include <atomic>
#include <mutex>
#include <pthread.h>
#include <utility>
namespace gd::preparation {
namespace {
struct Preparation {
    std::mutex lifecycle;
    std::atomic<State> status{State::Idle};
    std::atomic<bool> cancelled{false};
    pthread_t thread{};
    bool joinable = false;
    std::function<bool()> foreground;
    ~Preparation() { stop(); }
    static void *run(void *context) {
        auto &self = *static_cast<Preparation *>(context);
        State result = State::NoSavedSession;
        if (!self.cancelled && gd::isLoggedIn())
            result = gd::validateSavedSession() ? State::Ready : State::Unavailable;
        else if (!self.cancelled) {
            if (gd::autoLoginAvailable())
                result = gd::netInit() && gd::loadSavedLogin() ? State::Ready : State::Unavailable;
            else {
                const auto saved = gd::sessionStatus();
                if (!saved.readable || saved.automatic)
                    result = State::Unavailable;
            }
        }
        if (self.cancelled)
            result = State::Cancelled;
        sfm_diag::write("DRIVE_PREP", "etapa=concluida estado=" + std::to_string(int(result)));
        self.status.store(result, std::memory_order_release);
        return nullptr;
    }
    bool start(std::function<bool()> pump) {
        std::lock_guard<std::mutex> lock(lifecycle);
        if (joinable)
            return false;
        foreground = std::move(pump);
        cancelled = false;
        status.store(State::Preparing, std::memory_order_release);
        gd::setNetworkPump([this] { return !cancelled.load(); });
        pthread_attr_t attr;
        int error = pthread_attr_init(&attr);
        if (!error) {
            error = pthread_attr_setstacksize(&attr, 512 * 1024);
            if (!error)
                error = pthread_create(&thread, &attr, run, this);
            pthread_attr_destroy(&attr);
        }
        if (error) {
            gd::setNetworkPump(std::move(foreground));
            status = State::Unavailable;
            sfm_diag::write("DRIVE_PREP", "etapa=criar-thread errno=" + std::to_string(error));
            return false;
        }
        joinable = true;
        return true;
    }
    bool finish() {
        std::lock_guard<std::mutex> lock(lifecycle);
        if (!joinable || status.load(std::memory_order_acquire) == State::Preparing)
            return false;
        pthread_join(thread, nullptr);
        joinable = false;
        gd::setNetworkPump(std::move(foreground));
        return true;
    }
    void stop() {
        cancelled = true;
        std::lock_guard<std::mutex> lock(lifecycle);
        if (joinable) {
            pthread_join(thread, nullptr);
            joinable = false;
            gd::setNetworkPump(std::move(foreground));
        }
    }
};
Preparation &service() {
    static Preparation value;
    return value;
}
} // namespace
bool start(std::function<bool()> pump) { return service().start(std::move(pump)); }
State state() { return service().status.load(std::memory_order_acquire); }
bool running() { return state() == State::Preparing; }
void cancel() { service().cancelled = true; }
bool finish() { return service().finish(); }
void stop() { service().stop(); }
} // namespace gd::preparation
