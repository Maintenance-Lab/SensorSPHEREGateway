#include "unit.hpp"
#include "spdlog/spdlog.h"
#include <chrono>
#include <cstdio>
#include <string>

namespace ssphere::unit {

unit::unit(const std::string &mac) : mac{mac} {
    spdlog::debug("Created unit {}", mac);
}

}// namespace ssphere::unit
