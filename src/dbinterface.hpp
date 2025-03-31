/**
 * @file dbinterface.hpp
 * @author Simon Zweers
 * @brief Everything relating to interfacing with databases.
 */
#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <string>

#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>
#include <mongocxx/stdx.hpp>
#include <mongocxx/uri.hpp>

#include "nlohmann/json.hpp"

using json = nlohmann::json;

namespace ssphere::db {

/**
 * @brief key-value pair for adding data to the database.
 */
typedef struct dbentry {
    std::string id;
    std::string topic;
    std::string data;
} dbentry_t;

/**
 * Base class for database interfaces
 * Contains all possible functions for interfacing with the database,
 * and all methods should be overwritten.
 */
class dbinterface {
private:
public:
    /**
     * @brief Initialize the database and opens a connection
     */
    virtual bool init_db() = 0;

    /**
     * @brief Add one data-entry to the database
     *
	 * // TODO: Rewrite this function signature to use a json object too
	 *
     * @param topic The topic the data was published on as std::string&
     * @param data The raw data that was published on the topic as std::string&
     */
    virtual void add_data(const std::string &topic, const std::string &data) = 0;

    /**
     * @brief Add one data-entry to the database
	 *
     * @param topic The topic the data was published on as std::string&
     * @param data The raw data that was published on the topic as std::string&
	 */
    virtual void add_batch_data(const std::string &topic, const json &data) = 0;

    /**
     * @brief gets all measurements from the database
     */
    virtual void get_all_measurements(std::vector<dbentry_t> &entries, bool only_unsynced) = 0;

    /**
	 * @brief gets a batch of measurements from the database
	 */
    virtual void get_measurement_batch(std::vector<dbentry_t> &entries, int batch_size, bool only_unsynced) = 0;

    /**
     * @brief clears all of the measurements from the database
     */
    virtual void set_synced_flag(const std::string &objid, bool value) = 0;
    virtual void clear_measurements() = 0;

    /**
     * @brief De-initializes the database and closes the connection
     */
    virtual void close() = 0;
    virtual ~dbinterface() = default;
};
/*
class dbinterface_sqlite : public dbinterface {
private:
    sqlite3 *sqlitedb;

public:
    bool init_db() override;

    void add_data(const std::string &topic, const std::string &data) override;

    void get_all_measurements(std::vector<dbentry_t> &entries, bool only_unsynced) override;

    void get_measurement_batch(std::vector<dbentry_t> &entries, int batch_size, bool only_unsynced) override;

    void set_synced_flag(const std::string &objid, bool value) override;

    void clear_measurements() override;

    void close() override;

    ~dbinterface_sqlite() override {
        close();
    }
};
*/

/**
 * @brief Implementation of the dbinterface class for the mongodb database
 */
class dbinterface_mongodb : public dbinterface {
private:
    mongocxx::database database1;
    mongocxx::client client;
    std::string database_name;
    std::string data_collection;
    std::string conn_str;

public:
    dbinterface_mongodb(const std::string &conn_str, const std::string &databaseName, const std::string &collectionName);

    bool init_db() override;

    void add_data(const std::string &topic, const std::string &data) override;

    void add_batch_data(const std::string &topic, const json &a) override;

    void get_all_measurements(std::vector<dbentry_t> &entries, bool only_unsynced) override;

    void get_measurement_batch(std::vector<dbentry_t> &entries, int batch_size, bool only_unsynced) override;

    void set_synced_flag(const std::string &objid, bool value) override;

    void clear_measurements() override;

    void close() override;

    ~dbinterface_mongodb() override {
        this->close();
    }
};
}// namespace ssphere::db

#endif// DATABASE_HPP
