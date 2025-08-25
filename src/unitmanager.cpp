#include "unitmanager.hpp"
#include "spdlog/spdlog.h"
#include <chrono>
#include <memory>
#include <utility>

namespace ssphere::unitmanager {

unitmanager *unitmanager::_instance = NULL;

unitmanager::~unitmanager() { delete _instance; }

void unitmanager::create_unit(
    db::dbmanager* db,
    unit::unit *unit
) {
    db->db->create_unit(unit->mac);
}

void unitmanager::update_unit_data(
    db::dbmanager* db,
    unit::unit *unit,
    const uint32_t percentage,
    const std::chrono::system_clock::time_point last_seen
) {
    unit->battery = percentage;
    db->db->update_unit_data(unit->mac, percentage, last_seen);
}

void unitmanager::update_config(
    db::dbmanager* db,
    unit::unit *unit
) {}

void unitmanager::update_session(
    db::dbmanager* db,
    unit::unit *unit
) {}

unitmanager *unitmanager::get_instance() {
    if (_instance == nullptr) _instance = new unitmanager();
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

    // TODO: add unit in database
    spdlog::warn("unigmanager::add_unit() not updating database yet");

    return new_unit_p;
}

void unitmanager::update_unit(
    db::dbmanager* db,
    unit::unit *unit
) {
    spdlog::debug("Updating unit {}", unit->mac);
    update_unit_data(db, unit, unit->battery, chrono::system_clock::now());
    // update_config(db, unit);
    // update_session(db, unit);
}

std::vector<unit::unit> *unitmanager::get_all_units() {
    std::vector<unit::unit> *units = new std::vector<unit::unit>();
    for (auto &unit : _unit_map) {
        // Add the unique unit pointer
        units->push_back(*unit.second);
    }
    return units;
}
}// namespace ssphere::unitmanager
