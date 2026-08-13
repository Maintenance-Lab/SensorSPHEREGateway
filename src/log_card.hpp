#pragma once

#include <string>

namespace ssphere::log {

constexpr const char* kReset   = "\033[0m";
constexpr const char* kYellow  = "\033[33m";
constexpr const char* kMagenta = "\033[35m";
constexpr const char* kBold    = "\033[1m";

// Direction badges, colored by the communication channel:
//   Unit <-> Gateway  = yellow
//   Gateway <-> Portal = purple
inline const char* unit_to_gw()   { return "\033[33mU -> G\033[0m"; }
inline const char* gw_to_portal() { return "\033[35mG -> P\033[0m"; }
inline const char* portal_to_gw() { return "\033[35mG <- P\033[0m"; }
inline const char* gw_to_unit()   { return "\033[33mU <- G\033[0m"; }

// Builds a single log line: "<direction>  <command padded>  <detail>"
inline std::string card(
    const std::string& direction,
    const std::string& command,
    const std::string& detail = ""
) {
    std::string out = direction;
    out += "  ";
    std::string cmd = command;
    if (cmd.size() < 22) cmd.append(22 - cmd.size(), ' ');
    out += cmd;
    if (!detail.empty()) {
        out += "  ";
        out += detail;
    }
    return out;
}

}  // namespace ssphere::log