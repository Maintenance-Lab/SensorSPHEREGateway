/**
 * @file dbinterface.hpp
 * @author Simon Zweers
 * @brief Manages units, and database transactions
 */

#ifndef UNITMANAGER_HPP
#define UNITMANAGER_HPP

#include "dbinterface/dbinterface.hpp"
#include "dbinterface/dbmanager.hpp"
#include "unit.hpp"
#include <chrono>
#include <vector>

namespace ssphere::unitmanager {

using mac_addr = std::string;

class unitmanager {
private:
    std::vector<unit::unit> _units;
    static unitmanager *_instance;
    std::unordered_map<mac_addr, unique_ptr<unit::unit>> _unit_map;

    unitmanager() = default;

    /**
	 * @brief Create unit in database
	 */
    void create_unit(db::dbmanager *db, unit::unit *unit);

    /**
	 * @brief Update battery percentage in database
	 */
    void update_unit_data(db::dbmanager *db, unit::unit *unit, const uint32_t percentage, const std::chrono::system_clock::time_point last_seen, std::string firmware);

    void update_config(db::dbmanager *db, unit::unit *unit);

    void update_session(db::dbmanager *db, unit::unit *unit);

public:
    ~unitmanager();

    static unitmanager *get_instance();

    unit::unit *get_unit(std::string &mac);

    unit::unit *add_unit(std::string &mac);

    void update_unit(db::dbmanager *db, unit::unit *unit, const uint32_t battery_percentage, std::string firmware);

    std::vector<unit::unit> *get_all_units();
};

}// namespace ssphere::unitmanager

#endif// UNIT_MANAGER_HPP
