#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <iostream>
#include <sqlite3.h>
#include <string>

#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>
#include <mongocxx/stdx.hpp>
#include <mongocxx/uri.hpp>

typedef struct dbentry {
    std::string topic;
    std::string data;
} dbentry_t;

class dbinterface {
private:
public:
    virtual void initDB() = 0;
    virtual void addData(const std::string& topic, const std::string& data) = 0;
    virtual void getAllMeasurements(std::vector<dbentry_t> &entries) = 0;
    virtual void clearMeasurements() = 0;
    virtual void close() = 0;
};

class dbinterface_sqlite : public dbinterface {
private:
    sqlite3 *sqlitedb;

public:

    void initDB() override;

    void addData(const std::string &topic, const std::string &data) override;

    void getAllMeasurements(std::vector<dbentry_t> &entries) override;

    void clearMeasurements() override;

    void close() override;
};

class dbinterface_mongodb : public dbinterface {
private:
    mongocxx::database &database1;

public:
    dbinterface_mongodb(mongocxx::database &database) : database1(database) {};

    void initDB() override;

    void addData(const std::string &topic, const std::string &data) override;

    void getAllMeasurements(std::vector<dbentry_t> &entries) override;

    void clearMeasurements() override;

    void close() override;
};

#endif  // DATABASE_HPP
