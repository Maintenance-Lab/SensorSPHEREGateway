/**
 * @file dbinterface.hpp
 * @author Simon Zweers
 * @brief Manages units, and database transactions
 */

#ifndef UNITMANAGER_HPP
#define UNITMANAGER_HPP

#include "dbinterface/dbinterface.hpp"
#include "unit.hpp"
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
    void create_unit(shared_ptr<db::dbinterface> db, unit::unit *unit);

    /**
	 * @brief Update battery percentage in database
	 */
    void update_battery(shared_ptr<db::dbinterface> db, unit::unit *unit, const uint32_t percentage);

    void update_last_seen(shared_ptr<db::dbinterface> db, unit::unit *unit, chrono::time_point<chrono::system_clock>);

    void update_config(shared_ptr<db::dbinterface> db, unit::unit *unit);

    void update_session(shared_ptr<db::dbinterface> db, unit::unit *unit);

public:
    ~unitmanager();

    static unitmanager *get_instance();

    unit::unit *get_unit(std::string &mac);

    unit::unit *add_unit(std::string &mac);

    void update_unit(shared_ptr<db::dbinterface> db, unit::unit *unit);

    std::vector<unit::unit> *get_all_units();

    std::vector<unit::unit> *get_all_active_units();
};

}// namespace ssphere::unitmanager

#endif// UNIT_MANAGER_HPP
