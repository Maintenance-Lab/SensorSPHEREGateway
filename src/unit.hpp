#ifndef UNIT_HPP
#define UNIT_HPP

#include <cstdint>
#include <string>

namespace ssphere::unit {

/**
 * The unittracker class keeps track of the state in a single unit.
 * It Updates the database with status updates.
 */
class unit {
private:
public:
    /**
	 * @brief Update battery percentage in database
	 */
    void update_battery(const uint32_t percentage);

    /**
	 * @brief update the status of the Unit in database
	 */
    void set_is_online(bool online);

    /**
	 * Create a unit tracker
	 */
    unit(const std::string &mac);

    ~unit();
};

}// namespace ssphere::unit

#endif// UNITTRACKER
