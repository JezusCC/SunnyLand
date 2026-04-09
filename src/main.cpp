#include <iostream>
#include "nlohmann/json.hpp"
#include <spdlog/spdlog.h>
int main() {
    nlohmann::json j = {{"pi", 3.141}, {"happy", true}};
    std::cout << j << std::endl;
    spdlog::default_logger()->info("Hello, world!");
    return 0;
}