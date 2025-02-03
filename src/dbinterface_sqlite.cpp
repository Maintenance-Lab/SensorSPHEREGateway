#include <cstdio>
#include <iostream>
#include <string>

#include "fmt/core.h"

#include "dbinterface.hpp"
#include "utils.hpp"

namespace ssphere::db {
/*
bool dbinterface_sqlite::init_db() {
    if (sqlite3_open("cache.db", &this->sqlitedb) != 0) {
        std::cerr << "Opening database failed" << std::endl;
    } else {
        std::cout << "DB opened" << std::endl;
    }

    std::string init_query = "CREATE TABLE IF NOT EXISTS measurements("
                             "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                             "topic TEXT NOT NULL,"
                             "data TEXT NOT NULL,"
                             "macaddress TEXT NOT NULL,"
                             "synced_flag INT DEFAULT(0),"
                             "timestamp DATETIME DEFAULT(STRFTIME('%Y-%m-%d %H:%M:%f', 'NOW')));";
    char *messaggeError;
    int exitval = sqlite3_exec(this->sqlitedb, init_query.c_str(), nullptr, nullptr, &messaggeError);
    if (exitval != SQLITE_OK) {
        std::cerr << "Error creating table" << std::endl;
        std::cerr << messaggeError << std::endl;
    } else {
        std::cout << "Created Table" << std::endl;
    }
    sqlite3_free(messaggeError);
}


void dbinterface_sqlite::add_data(const std::string &topic, const std::string &data) {
    // std::string add_query = "INSERT INTO measurements(topic, data, macaddress) VALUES(\"" + topic + "\", \'" + data + R"(', "FF:FF:FF:FF:FF:FF"))";
    std::string add_query = fmt::format("INSERT INTO measurements(topic, data, macaddress) VALUES('{}', '{}', '{}')",
                                        topic, data,
                                        utils::get_mac_from_topic(topic));
    std::printf("EXEC QUERY: %s\n", add_query.c_str());

    auto callback = [](void *data, int argc, char **argv, char **azColName) -> int {
        for (int i = 0; i < argc; ++i) {
            printf("%s = %s", azColName[i], argv[i] ? argv[i] : "NULL");
        }
        return 0;
    };

    char *errmsg = nullptr;
    int exitval = sqlite3_exec(this->sqlitedb, add_query.c_str(), callback, nullptr, &errmsg);
    if (errmsg != nullptr && exitval != SQLITE_OK) {
        std::cerr << "Error adding data" << std::endl;
        std::cerr << errmsg << std::endl;
    }
    sqlite3_free(errmsg);
}

void dbinterface_sqlite::get_all_measurements(std::vector<dbentry_t> &entries, bool onlyUnsynced) {
    std::string get_data_query = "SELECT topic, data FROM measurements;";
    sqlite3_stmt *stmt;
    int rc = sqlite3_prepare_v2(this->sqlitedb, get_data_query.c_str(), -1, &stmt, nullptr);

    if (rc != SQLITE_OK) {
        std::cerr << "Cannot prepare query: " << sqlite3_errmsg(this->sqlitedb) << std::endl;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int columnCount = sqlite3_column_count(stmt);

        dbentry_t dbentry;
        for (int i = 0; i < columnCount; ++i) {
            const char *columnName = sqlite3_column_name(stmt, i);
            const char *columnValue = reinterpret_cast<const char *>(sqlite3_column_text(stmt, i));
            switch (i) {
                case 0:
                    dbentry.topic = std::string(columnValue);
                    break;
                case 1:
                    dbentry.data = std::string(columnValue);
                    break;
                default:
                    break;
            }
        }
        std::cout << "topic: " << dbentry.topic << " | data: " << dbentry.data;
        std::cout << std::endl;
    }

    sqlite3_finalize(stmt);
}

void dbinterface_sqlite::get_measurement_batch(std::vector<dbentry_t> &entries, int batchSize, bool onlyUnsynced) {}

void dbinterface_sqlite::clear_measurements() {
}

void dbinterface_sqlite::close() {
    sqlite3_close(sqlitedb);
}

void dbinterface_sqlite::set_synced_flag(const std::string &objid, bool value) {
    // TODO: Implement
}
*/
}// namespace ssphere::db
