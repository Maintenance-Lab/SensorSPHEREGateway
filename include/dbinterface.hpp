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
    std::string id;
    std::string topic;
    std::string data;
} dbentry_t;

class dbinterface {
private:
public:
    virtual void initDB() = 0;
    virtual void addData(const std::string& topic, const std::string& data) = 0;
    virtual void getAllMeasurements(std::vector<dbentry_t> &entries, bool onlyUnsynced) = 0;
    virtual void setSyncedFlag(const std::string &objid, bool value) = 0;
    virtual void clearMeasurements() = 0;
    virtual void close() = 0;
    virtual ~dbinterface() = default;
};

class dbinterface_sqlite : public dbinterface {
private:
    sqlite3 *sqlitedb;

public:

    void initDB() override;

    void addData(const std::string &topic, const std::string &data) override;

    void getAllMeasurements(std::vector<dbentry_t> &entries, bool onlyUnsynced) override;

    void setSyncedFlag(const std::string &objid, bool value) override;

    void clearMeasurements() override;

    void close() override;

    ~dbinterface_sqlite() override {
        close();
    }
};

class dbinterface_mongodb : public dbinterface {
private:
    mongocxx::database database1;
    mongocxx::client client;

public:
    dbinterface_mongodb() {
        client = mongocxx::client(mongocxx::uri{});
        database1 = client.database("sensorspheresensordata");
    };

    void initDB() override;

    void addData(const std::string &topic, const std::string &data) override;

    void getAllMeasurements(std::vector<dbentry_t> &entries, bool onlyUnsynced) override;

    void setSyncedFlag(const std::string &objid, bool value) override;

    void clearMeasurements() override;

    void close() override;

    ~dbinterface_mongodb() override {
        this->close();
    }
};

#endif  // DATABASE_HPP
