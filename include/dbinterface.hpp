#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <iostream>
#include <sqlite3.h>
#include <string>

class dbinterface {
private:
public:
    virtual void initDB() {
        std::cout << "OMG INIT DB NOOO" << std::endl;
    }
    virtual void addData(const std::string& topic, const std::string& data) {
        std::cout << "HELP IK BEN AANGEROEPEN" << std::endl;
    }
    virtual void getAllMeasurements() {
        std::cout << "NEE JE MAG NIET ALLE MEASUREMENTS" << std::endl;
    }
    virtual void clearMeasurements() {
        std::cout << "CLEAR MEASUREMENTS CALLED" << std::endl;
    }
    virtual void close() {
        std::cout << "CLOSE CALLED" << std::endl;
    }
};

class dbinterface_sqlite : public dbinterface {
private:
    sqlite3 *sqlitedb;

public:

    void initDB() override;

    void addData(const std::string &topic, const std::string &data) override;

    void getAllMeasurements() override;

    void clearMeasurements() override;

    void close() override;
};

typedef struct dbentry {
    std::string topic;
    std::string data;
} dbentry_t;

#endif  // DATABASE_HPP
