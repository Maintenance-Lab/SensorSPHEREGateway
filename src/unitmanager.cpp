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

unitmanager *unitmanager::get_instance() {
    if (_instance == nullptr) _instance = new unitmanager();
    return _instance;
}

unit::unit *unitmanager::get_unit_from_mapping(std::string &mac) {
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
    unit::unit *unit,
    const uint32_t battery_percentage,
    const std::string firmware
) {
    unit->battery = battery_percentage;
    spdlog::debug("Updating unit {}", unit->mac);
    db->db->update_unit_data(unit->mac, battery_percentage, chrono::system_clock::now(), firmware);
}

std::tuple<time_point<system_clock>, int, std::string> unitmanager::get_data(db::dbmanager* dbmanager_, std::string &mac) {
    unit::unit *unit = get_unit_from_mapping(mac);
    if (unit != nullptr) {
        spdlog::debug("unitmanager::get_unit_data | unit with mac {} found", mac);
        auto [last_seen, battery, firmware] = dbmanager_->db->get_unit_data(mac);
        return {last_seen, battery, firmware};
    } else {
        spdlog::warn("unitmanager::get_unit_data | unit with mac {} not found", mac);
        return {std::chrono::system_clock::time_point(), -1, "unknown"};
    }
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
