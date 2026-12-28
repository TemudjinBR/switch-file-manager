#pragma once
#include <cstdint>
#include <string>
namespace sfm::rar {
// RAR em várias partes: abra pela primeira (.part1.rar ou .rar com .r00);
// NotFirstPart = aberto por outra parte; MissingPart = falta uma parte na pasta.
enum class Status { Ok, PasswordRequired, Unsupported, Invalid, Cancelled, NotFirstPart, MissingPart };
struct Info {
    Status status = Status::Invalid;
    bool encrypted = false;
    bool multipart = false;
    uint64_t bytes = 0;
    uint64_t maxFileBytes = 0;
    unsigned files = 0, dirs = 0;
};
using Poll = bool (*)(void*);
Info inspect(const std::string& local, Poll poll = nullptr, void* context = nullptr);
}
