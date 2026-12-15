#include <cstdint>
#include <cstdlib>
#include <string>
#include <toml++/impl/parse_error.hpp>
#include <toml++/impl/table.hpp>

#include "spdlog/spdlog.h"
#include "toml++/toml.hpp"

#include "parseconfig.hpp"

namespace ssphere::config {

config::config(const std::string &config_filepath) : config_filepath{config_filepath} {}

void config::apply_mqtt_env_overrides() {
    if (const char *user = std::getenv("SENSORSPHERE_MQTT_USERNAME"); user && *user) {
        this->mosquitto_username = user;
    }
    if (const char *pass = std::getenv("SENSORSPHERE_MQTT_PASSWORD"); pass && *pass) {
        this->mosquitto_password = pass;
    }
}

void config::parse() {
    toml::table config;
    try {
        config = toml::parse_file(config_filepath);
    } catch (toml::parse_error &e) {
        spdlog::error("configuration | Could not parse config: {}. Using defaults", e.what());
        this->mosquitto_username = "gateway";
        apply_mqtt_env_overrides();
        return;
    }

    // Get DB type
    auto db_type_str = parse<std::string>(config, "database", "mongodb");
    if (db_type_str == "mongodb") {
        db_type = DB_TYPE_MONGODB;
    } else if (db_type_str == "sqlite") {
        db_type = DB_TYPE_SQLITE;
    } else {
        spdlog::info("configuration | database: none configured, using default mongodb");
    }
    spdlog::info("configuration | db type: {}", db_type_str);

    this->sync_interval = parse<uint64_t>(config, "cloudsync.sync_interval_seconds", 1u);
    spdlog::info("configuration | sync interval: {}", this->sync_interval);

    // Get synchronization batch size
    this->sync_batch_size = parse<int>(config, "cloudsync.batch_size", DEFAULT_BATCH_SIZE);
    spdlog::info("configuration | sync batch size: {}", this->sync_batch_size);

    // Get MONGODB Config TABLE
    this->mongodb_conn_str = parse<std::string>(config, "database.mongodb.uri", "localhost");
    spdlog::info("configuration | mongodb connection uri: {}", this->mongodb_conn_str);

    // Get MQTT Config TABLE
    this->mosquitto_host = parse<std::string>(config, "mqtt.mosquitto_host", "localhost");
    spdlog::info("configuration | mosquitto host: {}", this->mosquitto_host);

    // MQTT credentials of the Gateway services. Environment variables win, so
    // the password can stay out of the (committed) config file.
    this->mosquitto_username = parse<std::string>(config, "mqtt.username", "gateway");
    this->mosquitto_password = parse<std::string>(config, "mqtt.password", "");
    apply_mqtt_env_overrides();
    spdlog::info("configuration | mosquitto username: {}", this->mosquitto_username);
    if (this->mosquitto_password.empty()) {
        spdlog::warn("configuration | no MQTT password set (mqtt.password / SENSORSPHERE_MQTT_PASSWORD)");
    }

	// Get forward host
	this->forward_host = parse<std::string>(config, "bridge.cloud_host", "");
    spdlog::info("configuration | forward host: {}", this->forward_host);
}

}// namespace ssphere::config
