#pragma clang diagnostic push
#pragma ide diagnostic ignored "VirtualCallInCtorOrDtor"
/**
 * @file dbinterface_mongodb.hpp
 * @author Simon Zweers
 * @brief Interface for MongoDB
 */

#include "dbinterface.hpp"

#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>
#include <mongocxx/stdx.hpp>
#include <mongocxx/uri.hpp>

#include "mqtt_logic/mqtt_logic.hpp"

#include "bsoncxx/builder/basic/kvp.hpp"
#include "bsoncxx/v_noabi/bsoncxx/document/value-fwd.hpp"
#include "bsoncxx/v_noabi/bsoncxx/types-fwd.hpp"
#include "bsoncxx/v_noabi/bsoncxx/types.hpp"
#include "spdlog/spdlog.h"

#include <bsoncxx/builder/basic/document.hpp>
#include <bsoncxx/json.hpp>
#include <cassert>
#include <cstdint>
#include <exception>
#include <mongocxx/client.hpp>
#include <mongocxx/exception/exception.hpp>


#ifndef DATABASE_MONGODB_HPP
#define DATABASE_MONGODB_HPP

namespace ssphere::db {

class dbinterface_mongodb : public dbinterface {
private:
    mongocxx::database database1;
    mongocxx::client client;
    std::string database_name;
    std::string collection_name;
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
}
#endif
#pragma clang diagnostic pop