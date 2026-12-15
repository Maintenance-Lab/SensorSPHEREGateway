/**
 * @file parseconfig.hpp
 * @author Simon Zweers
 * @brief Parsing the SensorSPHERE configuration file
 */
#ifndef PARSECONFIG_HPP
#define PARSECONFIG_HPP

#include "toml++/toml.hpp"
#include <optional>
#include <string>

namespace ssphere::config {

typedef enum DB_TYPE {
    DB_TYPE_SQLITE,
    DB_TYPE_MONGODB,
} DB_TYPE_E;

const DB_TYPE_E DEFAULT_DB = DB_TYPE_MONGODB;
const int DEFAULT_SYNC_INTERVAL = 10;
const int DEFAULT_BATCH_SIZE = 1000;

/**
 * @brief Config options class
 *
 * This class contains all of the logic for parsing the config file, and its default values.
 * This class parses the config file according to the sensorsphere file format specification.
 */
class config {
	/**
	 * @brief Filepath of the config file
	 */
    const std::string config_filepath;

	/**
	 * @brief Database backend type (should always be mongodb)
	 */
    DB_TYPE_E db_type = DEFAULT_DB;

	/**
	 * @brief Cloud host to which the data will be forwarded
	 */
    std::optional<std::string> cloud_host_opt;

	/**
	 * @brief Interval at which the database is checked for new data
	 */
    int sync_interval = DEFAULT_SYNC_INTERVAL;

	/**
	 * @brief How many values are read from the database
	 */
    int sync_batch_size = DEFAULT_BATCH_SIZE;

	/**
	 * @brief Mongodb connection string
	 */
    std::string mongodb_conn_str;

	/**
	 * @brief Mosquitto connection host
	 */
    std::string mosquitto_host;

	/**
	 * @brief Username the Gateway services use to log in on the local broker.
	 *
	 * Read from `mqtt.username`, overridden by the SENSORSPHERE_MQTT_USERNAME
	 * environment variable. Defaults to "gateway".
	 */
    std::string mosquitto_username;

	/**
	 * @brief Password for mosquitto_username.
	 *
	 * Read from `mqtt.password`, overridden by the SENSORSPHERE_MQTT_PASSWORD
	 * environment variable (preferred, so it is not stored in the repository).
	 */
    std::string mosquitto_password;

	/**
	 * @brief Host for the forward app
	 */
	std::string forward_host;

    /**
	 * @brief parse a single value from the toml table
	 */
    /**
	 * @brief Override MQTT username/password with environment variables, if set
	 */
    void apply_mqtt_env_overrides();

    template<typename T>
    T parse(const toml::table &root, const std::string &path, T def) {
        const toml::node *node = &root;
        std::istringstream iss(path);
        std::string segment;

        while (std::getline(iss, segment, '.')) {
            if (!node->is_table() || !(node = node->as_table()->get(segment)))
                return def;
        }

        auto val = node->value<T>();
        return val ? *val : def;
    }

public:
    explicit config(const std::string &config_filepath);

	/**
	 * @brief Parse the config
	 *
	 * Get all of the possible values from the config file, and load them in.
	 */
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
    std::string get_mosquitto_username() { return mosquitto_username; };
    std::string get_mosquitto_password() { return mosquitto_password; };
	std::string get_forward_host() { return forward_host; }

};
}// namespace ssphere::config
#endif
