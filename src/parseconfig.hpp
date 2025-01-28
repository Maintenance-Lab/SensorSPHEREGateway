#ifndef PARSECONFIG_HPP
#define PARSECONFIG_HPP

#include <optional>
#include <string>
#include "toml++/toml.hpp"

namespace ssphere::config {

typedef enum DB_TYPE {
    DB_TYPE_SQLITE,
    DB_TYPE_MONGODB,
} DB_TYPE_E;

const DB_TYPE_E DEFAULT_DB = DB_TYPE_MONGODB;
const int DEFAULT_SYNC_INTERVAL = 10;
const int DEFAULT_BATCH_SIZE = 1000;

class config {
    const std::string config_filepath;
    DB_TYPE_E db_type = DEFAULT_DB;
    std::optional<std::string> cloud_host_opt;
    int sync_interval = DEFAULT_SYNC_INTERVAL;
    int sync_batch_size = DEFAULT_BATCH_SIZE;
    std::string mongodb_conn_str;
    std::string mosquitto_host;

public:
    explicit config(const std::string &config_filepath);

    void parse();
    DB_TYPE_E get_db_type() { return db_type; }
    std::string get_cloud_host() {
        if (cloud_host_opt.has_value())
            return cloud_host_opt.value();
        else
            return "";
    }

    int get_sync_interval() { return sync_interval; };
    int get_sync_batch_size() { return sync_batch_size; };
    std::string get_mongodb_connstr() { return mongodb_conn_str; };
    std::string get_mosquitto_host() { return mosquitto_host; };

    template<typename T>
    T parse1(toml::table table, const std::string_view& tab, const std::string_view& key, T def) {
        const auto t = table[tab];
        if (!t) return def;
        auto ret = t.value<T>();
        if (ret.has_value()) {
            return ret.value();
        }
        return def;
    }
};
}// namespace ssphere::config
#endif
