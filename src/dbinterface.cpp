#include <iostream>
#include <cstdio>
#include <string>

#include "dbinterface.hpp"

void sqlite_interface::initDB() {
    if (sqlite3_open("cache.db", &this->sqlitedb) != 0) {
        std::cerr << "Opening database failed" << std::endl;
    } else {
        std::cout << "DB opened" << std::endl;
    }

    std::string init_query = "CREATE TABLE IF NOT EXISTS measurements("
                             "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                             "topic TEXT NOT NULL,"
                             "data TEXT NOT NULL);";
    char* messaggeError;
    int exitval = sqlite3_exec(this->sqlitedb, init_query.c_str(), nullptr, nullptr, &messaggeError);
    if (exitval != SQLITE_OK) {
        std::cerr << "Error creating table" << std::endl;
    } else {
        std::cout << "Created Table" << std::endl;
    }
    sqlite3_free(messaggeError);
}


void sqlite_interface::addData(const std::string& topic, const std::string& data){
    std::string add_query = "INSERT INTO measurements(topic, data) VALUES(\"" + topic + "\", \"" + data + "\")";
    auto callback = [](void* data, int argc, char** argv, char** azColName) -> int {
        for (int i = 0; i < argc; ++i) {
            printf("%s = %s", azColName[i], argv[i] ? argv[i] : "NULL");
        }
        return 0;
    };

    char* errmsg = nullptr;
    printf("Before Exec\n");
    sqlite3_exec(this->sqlitedb, add_query.c_str(), callback, nullptr, &errmsg);
    printf("After Exec\n");
    if (errmsg != nullptr) printf("%s\n", errmsg);
    sqlite3_free(errmsg);
}

void sqlite_interface::getAllMeasurements() {
    std::string get_data_query = "SELECT topic, data FROM measurements;";
    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(this->sqlitedb, get_data_query.c_str(), -1, &stmt, nullptr);

    if (rc != SQLITE_OK) {
        std::cerr << "Cannot prepare query: " << sqlite3_errmsg(this->sqlitedb) << std::endl;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int columnCount = sqlite3_column_count(stmt);

        dbentry_t dbentry;
        for (int i = 0; i < columnCount; ++i) {
            const char* columnName = sqlite3_column_name(stmt, i);
            const char* columnValue = reinterpret_cast<const char*>(sqlite3_column_text(stmt, i));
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

void sqlite_interface::clearMeasurements() {

}

void sqlite_interface::close() {
    sqlite3_close(sqlitedb);
}

dbinterface::dbinterface() = default;

dbinterface::~dbinterface() {
    close();
}
