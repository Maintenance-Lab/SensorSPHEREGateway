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
private:
    std::string mac_;
    uint32_t battery_;
    json config_;
    std::chrono::time_point<std::chrono::system_clock> last_seen_;

    /**
	 * @brief Update battery percentage in database
	 */
    void update_battery(const uint32_t percentage);

    void update_last_seen(chrono::time_point<chrono::system_clock>);

    void update_config();

    void update_session();

public:
    /**
	 * Create a unit tracker
	 */
    unit(const std::string &mac);

    ~unit();
};

}// namespace ssphere::unit

#endif// UNITTRACKER
