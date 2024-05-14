#include <iostream>
#include <string>

#include "toml++/toml.hpp"

#include "parseconfig.hpp"

config::config(const std::string& config_filepath) {
    auto config = toml::parse_file(config_filepath);

    // Get DB type
    auto db_type_str= config["gateway"]["databasetype"].value<std::string>();
    if (db_type_str.has_value()) {
        if (db_type_str.value() == "mongodb") {
            db_type = DB_TYPE_MONGODB;
        } else if (db_type_str.value() == "sqlite") {
            db_type = DB_TYPE_SQLITE;
        }
    }
}
