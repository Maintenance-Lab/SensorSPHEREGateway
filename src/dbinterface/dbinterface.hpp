/**
* @file dbinterface.hpp
* @author Simon Zweers
* @brief Base class for database interfaces.
*/

#ifndef DATABASE_HPP
#define DATABASE_HPP

#include "nlohmann/json.hpp"
#include <chrono>
#include <cstdint>
#include <string>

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
    virtual void
    add_data(const std::string &topic, const std::string &data) = 0;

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
    virtual void get_all_measurements(
        std::vector<dbentry_t> &entries,
        bool only_unsynced) = 0;

    /**
    * @brief gets a batch of measurements from the database
    */
    virtual void get_measurement_batch(
        std::vector<dbentry_t> &entries,
        int batch_size,
        bool only_unsynced) = 0;

    /**
    * @brief clears all of the measurements from the database
    */
    virtual void set_synced_flag(const std::string &objid, bool value) = 0;

    virtual void create_unit(const std::string &mac) = 0;

    virtual void update_unit_data(const std::string &mac, const uint32_t percentage, const std::chrono::system_clock::time_point last_seen, const std::string firmware) = 0;

    virtual std::tuple<std::chrono::time_point<std::chrono::system_clock>, int, std::string> get_unit_data(const std::string &mac) = 0;

    virtual void clear_measurements() = 0;

    /**
    * @brief De-initializes the database and closes the connection
    */
    virtual void close() = 0;
    virtual ~dbinterface() = default;
};
}// namespace ssphere::db
#endif// DATABASE_HPP
