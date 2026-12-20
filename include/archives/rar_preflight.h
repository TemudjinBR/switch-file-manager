#pragma once
#include <cstdint>
#include <string>
namespace sfm::rar {
enum class Status { Ok, PasswordRequired, Unsupported, Invalid, Cancelled };
struct Info {
    Status status = Status::Invalid;
    bool encrypted = false;
    uint64_t bytes = 0;
    uint64_t maxFileBytes = 0;
    unsigned files = 0, dirs = 0;
};
using Poll = bool (*)(void*);
Info inspect(const std::string& local, Poll poll = nullptr, void* context = nullptr);
}
