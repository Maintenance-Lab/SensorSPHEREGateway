#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <iostream>
#include <sqlite3.h>
#include <string>

#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>
#include <mongocxx/stdx.hpp>
#include <mongocxx/uri.hpp>

class dbinterface {
private:
public:
    /**
     * @brief Initialize the database and opens a connection
     */
    virtual void initDB() = 0;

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
    virtual void getAllMeasurements() = 0;

    /**
     * @brief clears all of the measurements from the database
     */
    virtual void clearMeasurements() = 0;

    /**
     * @brief De-initializes the database and closes the connection
     */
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
private:
    mongocxx::database &database1;

public:
    dbinterface_mongodb(mongocxx::database &database) : database1(database) {};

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
