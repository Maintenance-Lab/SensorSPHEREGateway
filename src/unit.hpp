#ifndef UNIT_HPP
#define UNIT_HPP

#include <chrono>
#include <cstdint>
#include <string>

#include "nlohmann/json.hpp"

using namespace std;
using namespace std::chrono;

using json = nlohmann::json;

namespace ssphere::unit {

/**
 * The unittracker class keeps track of the state in a single unit.
 * It Updates the database with status updates.
 */
class unit {

public:
    std::string mac;
    uint32_t battery;
    // json config;
    std::chrono::time_point<std::chrono::system_clock> last_seen;
    std::string firmware;

    /**
	 * Create a unit tracker
	 */
    unit(const std::string &mac);

    ~unit();
};


}// namespace ssphere::unit

#endif// UNITTRACKER
