#include "dbinterface/dbinterface.hpp"
#include "dbmanager.hpp"

dbmanager *dbmanager::_instance = nullptr;

dbmanager *dbmanager::get_instance() {
    if (_instance == nullptr) {
        _instance = new dbmanager();
    }
    return _instance;
}

dbmanager::dbmanager() {
}

dbmanager::~dbmanager() {
}

