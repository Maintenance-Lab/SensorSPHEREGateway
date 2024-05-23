#include <iostream>
#include <string>

#include "toml++/toml.hpp"

#include "parseconfig.hpp"

config::config(const std::string &config_filepath) {
    auto config = toml::parse_file(config_filepath);

    auto bridge_table = config["bridge"];
    // Get DB type
    auto db_type_str = bridge_table["database"].value<std::string>();
    if (db_type_str.has_value()) {
        if (db_type_str.value() == "mongodb") {
            std::printf("database: mongodb\n");
            db_type = DB_TYPE_MONGODB;
        } else if (db_type_str.value() == "sqlite") {
            std::printf("database: sqlite\n");
            db_type = DB_TYPE_SQLITE;
        }
    } else {
        std::printf("database: none configured, using default mongodb\n");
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
        this->sync_interval = sync_interval_seconds.value();
    } else {
        this->sync_interval = 10;
    }
}
