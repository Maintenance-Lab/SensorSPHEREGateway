#ifndef UNITTRACKER_HPP
#define UNITTRACKER_HPP

#include <cstdint>
#include <string>

namespace ssphere::unittracker {

/**
 * The unittracker class keeps track of the state in a single unit.
 * It Updates the database with status updates.
 */
class unittracker {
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
    unittracker(const std::string &mac);

    ~unittracker();
};

}// namespace ssphere::unittracker

#endif// UNITTRACKER
