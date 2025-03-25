#include "unit.hpp"
#include <chrono>
#include <cstdio>
#include <string>

namespace ssphere::unit {

unit::unit(const std::string &mac) {
    printf("Hello, World\n");
    auto tp = std::chrono::system_clock::now();
    std::chrono::time_point tp2 = std::chrono::system_clock::now();
}

}// namespace ssphere::unit
