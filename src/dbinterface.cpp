#include <iostream>

#include "dbinterface.hpp"

void dbinterface::initDB() {
    if (sqlite3_open("cache.db", &sqlitedb) != 0) {
        std::cerr << "Opening database failed" << std::endl;
    } else {
        std::cout << "DB opened" << std::endl;
    }
}