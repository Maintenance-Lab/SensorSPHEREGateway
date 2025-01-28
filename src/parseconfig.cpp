#include <cstdint>
#include <string>
#include <toml++/impl/parse_error.hpp>
#include <toml++/impl/table.hpp>

#include "spdlog/spdlog.h"
#include "toml++/toml.hpp"

#include "parseconfig.hpp"

namespace ssphere::config {

config::config(const std::string &config_filepath) : config_filepath{config_filepath} {}

void config::parse() {
    toml::table config;
    try {
        config = toml::parse_file(config_filepath);
    } catch (toml::parse_error &e) {
        spdlog::error("configuration | Could not parse config: {}. Using defaults", e.what());
        return;
    }

    auto bridge_table = config["bridge"];
    // Get DB type
    auto db_type_str = bridge_table["database"].value<std::string>();
    if (db_type_str.has_value()) {
        if (db_type_str.value() == "mongodb") {
            spdlog::info("configuration | database: mongodb");
            db_type = DB_TYPE_MONGODB;
        } else if (db_type_str.value() == "sqlite") {
            spdlog::info("configuration | database: sqlite");
            db_type = DB_TYPE_SQLITE;
        }
    } else {
        spdlog::info("configuration | database: none configured, using default mongodb");
    }

    this->sync_interval = parse1<uint64_t>(config, "cloudsync", "sync_interval_seconds", 1u);
    auto cloudsync_table = config["cloudsync"];
    // Get synchronization interval
    auto sync_interval_seconds = cloudsync_table["sync_interval_seconds"].value<int>();
    if (sync_interval_seconds.has_value()) {
        this->sync_interval = sync_interval_seconds.value();
    }
    spdlog::info("configuration | sync interval: {}", this->sync_interval);

    // Get synchronization batch size
    auto sync_batch_size = cloudsync_table["batch_size"].value<int>();
    if (sync_batch_size.has_value()) {
        this->sync_batch_size = sync_batch_size.value();
    }
    spdlog::info("configuration | sync batch size: {}", this->sync_batch_size);

    // Get MONGODB Config TABLE
    auto database_mongodb_table = config["database"]["mongodb"];
    auto mongdo_uri = database_mongodb_table["uri"].value<std::string>();
    if (mongdo_uri.has_value()) {
        this->mongodb_conn_str = mongdo_uri.value_or("localhost");
    }
    spdlog::info("configuration | mongodb connection uri: {}", this->mongodb_conn_str);

    // Get MQTT Config TABLE
    auto mqtt_table = config["mqtt"];
    mosquitto_host = mqtt_table["mosquitto_host"].value_or("localhost");
    spdlog::info("configuration | mosquitto host: {}", this->mosquitto_host);
}

}// namespace ssphere::config
