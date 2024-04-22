#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <iostream>
#include <sqlite3.h>
#include <string>

class dbinterface {
private:
public:
    virtual void initDB() = 0;
    virtual void addData(const std::string& topic, const std::string& data) = 0;
    virtual void getAllMeasurements() = 0;
    virtual void clearMeasurements() = 0;
    virtual void close() = 0;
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

class dbinterface_mongodb : public dbinterface {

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
