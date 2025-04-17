#include "dbmanager.hpp"

namespace ssphere::db {

dbmanager *dbmanager::_instance = nullptr;

void dbmanager::set_dbinterface(std::unique_ptr<db::dbinterface> db) {
    dbmanager *instance = get_instance();
    instance->db = std::move(db);
}

dbmanager *dbmanager::get_instance() {
    if (_instance == nullptr)
        _instance = new dbmanager();
    return _instance;
}

dbmanager::~dbmanager() {
    delete _instance;
}

}// namespace ssphere::db
