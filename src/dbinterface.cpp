#include <iostream>
#include <cstdio>
#include <string>

#include "dbinterface.hpp"

void dbinterface::initDB() {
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


void dbinterface::addData(const std::string& topic, const std::string& data){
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

void dbinterface::getAllMeasurements() {
    std::string get_data_query = "SELECT topic, data FROM measurements;";
    auto callback = [](void* data, int argc, char** argv, char** azColName) -> int {
        for (int i = 0; i < argc; ++i) {
            printf("%s = %s", azColName[i], argv[i] ? argv[i] : "NULL");
        }
        return 0;
    };
    sqlite3_exec(this->sqlitedb, get_data_query.c_str(), callback, nullptr, nullptr);

}

void dbinterface::clearMeasurements() {

}

void dbinterface::close() {
    sqlite3_close(sqlitedb);
}

dbinterface::dbinterface() = default;

dbinterface::~dbinterface() {
    close();
}
