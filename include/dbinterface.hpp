#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <sqlite3.h>

class dbinterface {
private:
  sqlite3 *sqlitedb;

public:
    void initDB();
    void addMeasurement();
    void getAllMeasurements();
    void clearMeasurements();
    dbinterface();
    ~dbinterface();
};

#endif  // DATABASE_HPP
