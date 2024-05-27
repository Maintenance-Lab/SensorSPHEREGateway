#include <iostream>
#include <string>

#include "toml++/toml.hpp"
#include "spdlog/spdlog.h"

#include "parseconfig.hpp"

config::config(const std::string &config_filepath) {
    auto config = toml::parse_file(config_filepath);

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
        db_type = DB_TYPE_MONGODB;
    }

    // Get cloud host
    auto cloud_host = bridge_table["cloud_host"].value<std::string>();
    if (cloud_host.has_value()) {
        this->cloud_host_opt = cloud_host.value();
    } else {
        this->cloud_host_opt.reset();
    }

    auto cloudsync_table = config["cloudsync"];
    // Get synchronization interval
    auto sync_interval_seconds = cloudsync_table["sync_interval_seconds"].value<int>();
    if (sync_interval_seconds.has_value()) {
        spdlog::info("configuration | sync interval: {}", sync_interval_seconds.value());
        this->sync_interval = sync_interval_seconds.value();
    } else {
        this->sync_interval = 10;
    }
}
