#include "unitmanager.hpp"
#include "dbinterface/dbinterface.hpp"
#include "spdlog/spdlog.h"
#include <memory>
#include <utility>

namespace ssphere::unitmanager {

unitmanager *unitmanager::_instance = NULL;

unitmanager::~unitmanager() {
    delete _instance;
}

void unitmanager::create_unit(shared_ptr<db::dbinterface> db, unit::unit *unit) {
    db->create_unit(unit->mac);
}

unitmanager *unitmanager::get_instance() {
    if (_instance == nullptr)
        _instance = new unitmanager();
    return _instance;
}

unit::unit *unitmanager::get_unit(std::string &mac) {
    unit::unit *unit = _unit_map[mac].get();
    return unit;
}

unit::unit *unitmanager::add_unit(std::string &mac) {
    unique_ptr<unit::unit> new_unit = make_unique<unit::unit>(mac);
    unit::unit *new_unit_p = new_unit.get();
    _unit_map[mac] = std::move(new_unit);

    return new_unit_p;
}

void unitmanager::update_unit(shared_ptr<db::dbinterface> db, unit::unit *unit) {
    // spdlog::warn("unigmanager::add_unit() not implemented yet");
    spdlog::debug("Updating unit {}", unit->mac);
    create_unit(db, unit);
}

std::vector<unit::unit> *unitmanager::get_all_units() {
    std::vector<unit::unit> *units = new std::vector<unit::unit>();
    for (auto &unit : _unit_map) {
        // Add the unique unit pointer
        units->push_back(*unit.second);
    }
    return units;
}

std::vector<unit::unit> *unitmanager::get_all_active_units() {
    std::vector<unit::unit> *units = new std::vector<unit::unit>();
    for (auto &unit : _unit_map) {
        auto now = std::chrono::system_clock::now();
        if ((now - unit.second->last_seen) < std::chrono::minutes(5)) {
            // unit was seen within the last 5 minutes
            units->push_back(*unit.second);
        }
    }
    return units;
}

}// namespace ssphere::unitmanager
