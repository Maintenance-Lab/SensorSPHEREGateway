#include "unit.hpp"
#include "spdlog/spdlog.h"
#include <chrono>
#include <cstdio>
#include <string>

namespace ssphere::unit {

unit::unit(const std::string &mac) : mac_{mac} {
    spdlog::debug("Created unit {}", mac_);
}

void unit::update_battery(const uint32_t percentage) {
}

void unit::update_last_seen(chrono::time_point<chrono::system_clock>) {
}

void unit::update_config() {
}

void unit::update_session() {
}

}// namespace ssphere::unit
