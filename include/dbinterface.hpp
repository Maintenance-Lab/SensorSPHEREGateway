#ifndef DATABASE_HPP
#define DATABASE_HPP

#include "mongocxx/collection-fwd.hpp"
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
    /**
     * @brief Initialize the database and opens a connection
     */
    virtual void initDB(const std::string &bucketname) = 0;

    /**
     * @brief Add one data-entry to the database
     *
     * @param topic The topic the data was published on as std::string&
     * @param data The raw data that was published on the topic as std::string&
     */
    virtual void addData(const std::string& topic, const std::string& data) = 0;

    /**
     * @brief gets all measurements from the database
     */
    virtual void getAllMeasurements(std::vector<dbentry_t> &entries, bool onlyUnsynced) = 0;

    /**
     * @brief clears all of the measurements from the database
     */
    virtual void setSyncedFlag(const std::string &objid, bool value) = 0;
    virtual void clearMeasurements() = 0;

    /**
     * @brief De-initializes the database and closes the connection
     */
    virtual void close() = 0;
    virtual ~dbinterface() = default;
};

class dbinterface_sqlite : public dbinterface {
private:
    sqlite3 *sqlitedb;

public:

    void initDB(const std::string &collection) override;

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
    std::string collectionName;
public:
    dbinterface_mongodb(const std::string &databaseName, const std::string &collectionName);

    void initDB(const std::string &bucketname) override;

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
