#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <sqlite3.h>
#include <string>

class dbinterface {
private:
    sqlite3 *sqlitedb;

public:
    void initDB();
    void addData(const std::string& topic, const std::string& data);
    void getAllMeasurements();
    void clearMeasurements();
    void close();
    dbinterface();
    ~dbinterface();
};

typedef struct dbentry {
    std::string topic;
    std::string data;
} dbentry_t;

#endif  // DATABASE_HPP
