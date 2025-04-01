#include "unitmanager.hpp"
#include "spdlog/spdlog.h"
#include <memory>
#include <utility>

namespace ssphere::unitmanager {

unitmanager::~unitmanager() {
    delete instance;
}

unitmanager *unitmanager::get_instance() {
    if (instance == nullptr)
        instance = new unitmanager();
    return instance;
}

unit::unit *unitmanager::get_unit(std::string &mac) {
    unit::unit *unit = unit_map[mac].get();
    return unit;
}

unit::unit *unitmanager::add_unit(std::string &mac) {
    unique_ptr<unit::unit> new_unit = make_unique<unit::unit>(mac);
    unit::unit *new_unit_p = new_unit.get();
    unit_map[mac] = std::move(new_unit);
    return new_unit_p;
}

void unitmanager::update_unit(shared_ptr<db::dbinterface> db, unit::unit *unit) {
    spdlog::debug("Updating unit {}", unit->mac);
}

}// namespace ssphere::unitmanager
