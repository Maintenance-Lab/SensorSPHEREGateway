#include "unitmanager.hpp"
#include "spdlog/spdlog.h"

namespace ssphere::unitmanager {

unitmanager::~unitmanager() {
    delete instance;
}

unitmanager *unitmanager::get() {
    if (instance == nullptr)
        instance = new unitmanager();
    return instance;
}

void unitmanager::update_unit(shared_ptr<db::dbinterface> db, unit::unit *unit) {
    spdlog::debug("Updating unit {}", unit->mac);
}

}// namespace ssphere::unitmanager
