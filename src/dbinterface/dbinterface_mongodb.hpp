/**
 * @file dbinterface_mongodb.hpp
 * @author Simon Zweers
 * @brief Interface for MongoDB
 */

#ifndef DATABASE_MONGODB_HPP
#define DATABASE_MONGODB_HPP

#include "bsoncxx/stdx/optional.hpp"
#include "dbinterface.hpp"
#include <chrono>

#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>
#include <mongocxx/stdx.hpp>
#include <mongocxx/uri.hpp>

#include "spdlog/spdlog.h"
#include <bsoncxx/builder/basic/kvp.hpp>
#include <bsoncxx/v_noabi/bsoncxx/document/value-fwd.hpp>
#include <bsoncxx/v_noabi/bsoncxx/types-fwd.hpp>
#include <bsoncxx/v_noabi/bsoncxx/types.hpp>
#include <mongocxx/collection.hpp>
#include <mongocxx/options/update.hpp>
#include <mongocxx/result/update-fwd.hpp>

#include <bsoncxx/builder/basic/document.hpp>
#include <bsoncxx/json.hpp>
#include <cassert>
#include <cstdint>
#include <exception>
#include <mongocxx/client.hpp>
#include <mongocxx/exception/exception.hpp>
#include <string>
#include <tuple>
namespace ssphere::db {

using namespace mongocxx::v_noabi;
using namespace mongocxx::options;
using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::make_document;

class dbinterface_mongodb : public dbinterface {
private:
    mongocxx::database database1;
    mongocxx::client client;
    std::string database_name;
    std::string data_collection;
    std::string unit_collection = "sensorsphereunits";
    std::string conn_str;

    template<typename T>
    stdx::optional<mongocxx::result::update> update_one(
        collection &collection,
        options::update &opts,
        const std::string &key,
        const std::string &field,
        const T value
    ) {
        auto update_result = collection.update_one(
            make_document(kvp("_id", key)),
            make_document(kvp("$set", make_document(kvp(field, value)))),
            opts
        );
        return update_result;
    }

public:
    dbinterface_mongodb(
        const std::string &conn_str,
        const std::string &databaseName,
        const std::string &collectionName
    );

    bool init_db() override;

    void add_data(const std::string &topic, const std::string &data) override;

    void add_batch_data(const std::string &topic, const json &a) override;

    void get_all_measurements(
        std::vector<dbentry_t> &entries,
        bool only_unsynced
    ) override;

    void get_measurement_batch(
        std::vector<dbentry_t> &entries,
        int batch_size,
        bool only_unsynced
    ) override;

    void set_synced_flag(const std::string &objid, bool value) override;

    void clear_measurements() override;

    void create_unit(const std::string &mac) override;

    void update_unit_data(const std::string &mac, const uint32_t percentage, const std::chrono::system_clock::time_point last_seen, const std::string firmware) override;

    std::tuple<std::chrono::time_point<std::chrono::system_clock>, int, std::string> get_unit_data(const std::string &mac) override;

    void close() override;

    ~dbinterface_mongodb() override { this->close(); }
};
}// namespace ssphere::db
#endif
