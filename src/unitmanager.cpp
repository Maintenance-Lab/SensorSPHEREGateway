#include "unitmanager.hpp"
#include "dbinterface/dbinterface.hpp"
#include "spdlog/spdlog.h"
#include <chrono>
#include <memory>
#include <utility>

namespace ssphere::unitmanager {

unitmanager *unitmanager::_instance = NULL;

unitmanager::~unitmanager() { delete _instance; }

void unitmanager::create_unit(
    shared_ptr<db::dbinterface> db,
    unit::unit *unit
) {
    db->create_unit(unit->mac);
}

void unitmanager::update_battery(
    shared_ptr<db::dbinterface> db,
    unit::unit *unit,
    const uint32_t percentage
) {
    unit->battery = percentage;
    db->update_battery(unit->mac, percentage);
}

void unitmanager::update_last_seen(
    shared_ptr<db::dbinterface> db,
    unit::unit *unit,
    chrono::time_point<chrono::system_clock>
) {}

void unitmanager::update_config(
    shared_ptr<db::dbinterface> db,
    unit::unit *unit
) {}

void unitmanager::update_session(
    shared_ptr<db::dbinterface> db,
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
    shared_ptr<db::dbinterface> db,
    unit::unit *unit
) {
    spdlog::debug("Updating unit {}", unit->mac);
    create_unit(db, unit);
    update_battery(db, unit, unit->battery);
    // update_config(db, unit);
    // update_last_seen(db, unit, chrono::system_clock::now());
    // update_session(db, unit);
}

}// namespace ssphere::unitmanager
