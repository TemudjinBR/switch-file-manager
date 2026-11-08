#include "core/paths.h"
#include "wifi_transfer.h"
#include <cstdlib>
#include <iostream>
#include <string>
int main(int argc, char **argv) {
    if (std::getenv("SFM_TEST_ACTIVE_NRO"))
        sfm::paths::setExecutable(sfm::paths::kMainNro);
    std::string error;
    if (!wifi::start(error)) { std::cerr << error; return 1; }
    if (argc > 1)
        wifi::testFailure(argv[1], 5);
    std::cout << wifi::url() << std::endl;
    std::string stop;
    std::getline(std::cin, stop);
    wifi::stop();
    return 0;
}
