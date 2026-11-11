#pragma once
#include <cstdint>
#include <functional>
#include <string>
namespace sfm::migration {
struct Result {
    bool ready = false;
    unsigned copied = 0, identical = 0, conflicts = 0;
    int code = 0;
    std::string stage, detail;
};
// Originais permanecem intocados. Uma falha impede uso de configurações parcialmente migradas.
using Progress = std::function<bool(uint64_t)>;
struct Phase {
    std::string name;
    uint64_t completed = 0, total = 0;
};
using Reporter = std::function<void(const Phase &)>;
Result run(bool recheck = false, Progress progress = {}, Reporter report = {});
// Desativa somente cópias reconhecidas em raízes legadas, sem tocar no NRO em uso.
bool retireLegacyExecutables(std::string &error);
#ifdef HOST_TEST
void testFault(const std::string &stage, int code, bool crash = false);
#endif
} // namespace sfm::migration
