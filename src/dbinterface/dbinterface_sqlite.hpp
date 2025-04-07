/**
 * @file dbinterface_sqlite.hpp
 * @author Simon Zweers
 * @brief Interface for SQLite database.
 */

#include "dbinterface.hpp"

#include <cstdio>
#include <iostream>
#include <string>

#include "spdlog/fmt/bundled/core.h"

//namespace ssphere::db {
//
//class dbinterface_sqlite : public dbinterface {
//private:
//    sqlite3 *sqlitedb;
//
//public:
//    bool init_db() override;
//
//    void add_data(const std::string &topic, const std::string &data) override;
//
//    void get_all_measurements(std::vector<dbentry_t> &entries, bool only_unsynced) override;
//
//    void get_measurement_batch(std::vector<dbentry_t> &entries, int batch_size, bool only_unsynced) override;
//
//    void set_synced_flag(const std::string &objid, bool value) override;
//
//    void clear_measurements() override;
//
//    void close() override;
//
//    ~dbinterface_sqlite() override {
//        close();
//    }
//};
//}