/**
 * @file cache.cpp
 * @author Simon Zweers
 * @brief Entrypoint of the cache service.
 *
 * cache is responsible for saving every message sent by the units.
 * The cache can be run as a standalone app, so no forwarding to the cloud is required for the sensorsphere to run.
 */

#include <chrono>
#include <csignal>
#include <cstdlib>
#include <memory>
#include <thread>

#include "dbinterface/dbmanager.hpp"
#include "spdlog/spdlog.h"

#include "config.h"
#include "dbinterface/dbinterface_mongodb.hpp"
#include "log_setup.hpp"
#include "mqtt_logic/data_callback.hpp"
#include "mqtt_logic/operation_callback.hpp"
#include "parseconfig.hpp"
#include "utils.hpp"

using namespace std;
using namespace std::chrono;
using namespace ssphere;

const std::string CLIENT_ID{"cache"};
const std::string OP_CLIENT_ID{"operation"};
atomic loop = true;

std::mutex mut;
std::condition_variable v;

void sig_handler(int sig) {
    spdlog::info("Signal received: {}", sig);
    loop = false;
    v.notify_all();
}

int main(int argc, char *argv[]) {

    // Make sure cache is a unique process (only one cache can be active at the same time)
    utils::unique_process p{"sensorsphere_cache"};
    if (!p.get()) {
        spdlog::error("cache app already active");
        return EXIT_FAILURE;
    }

    // Register signal handlers for SIGINT and SIGTERM (Ctrl-C and systemd stop)
    std::signal(SIGINT, sig_handler);
    std::signal(SIGTERM, sig_handler);

    // Configure spdlog: colored console with forced ANSI colors
    spdlog::set_level(spdlog::level::debug);
    log::setup_console_logger();

    spdlog::info("Version: {}", PROJECT_VER);

    // Parse CLI arguments
    std::string cfg_filepath;
    if (argc == 1) {
        cfg_filepath = std::string{"/etc/sensorsphere/sensorsphere.conf"};
        spdlog::warn("No config file given, using default {}", cfg_filepath);
    } else if (argc == 2) {
        cfg_filepath = std::string{argv[1]};
        spdlog::info("Using config file {}", cfg_filepath);
    } else {
        spdlog::error("Too many arguments");
        return EXIT_FAILURE;
    }

    // Parse configurations
    config::config cfg(cfg_filepath);
    cfg.parse();

    // Initialize Database connections
    // TODO: Maybe move initialization inside dbmanager
    std::unique_ptr<db::dbinterface> db;
    mongocxx::instance
        instance{};// HERE TO PREVENT IT GOING OUT OF SCOPE; Cause segfaults if placed anywhere else for some reason
    switch (cfg.get_db_type()) {
        case config::DB_TYPE_SQLITE:
            spdlog::error("SQLite is not supported anymore as a database");
            return EXIT_FAILURE;
            break;
        case config::DB_TYPE_MONGODB:
            db = std::make_unique<db::dbinterface_mongodb>(
                cfg.get_mongodb_connstr(),
                "sensorspheresensordata",
                "measurements"
            );
            break;
    }

    if (const bool ret = db->init_db(); !ret) {
        spdlog::error("Failed to initialize database");
        return EXIT_FAILURE;
    }

    // Change internal logic to use unique_ptr instead and rest of the code to use dbmanager
    db::dbmanager::set_dbinterface(std::move(db));
    db::dbmanager *dbmanager = db::dbmanager::get_instance();
    dbmanager->start();

    // Initialize MQTT connections
    mqtt::async_client async_client(cfg.get_mosquitto_host(), CLIENT_ID);
    mqtt::connect_options conn_opts;
    conn_opts.set_clean_session(true);
    // Credentials come from the config / environment (see docs/mqtt-credentials.md)
    conn_opts.set_user_name(cfg.get_mosquitto_username());
    conn_opts.set_password(cfg.get_mosquitto_password());
    conn_opts.set_clean_session(true);
    conn_opts.set_automatic_reconnect(true);
    mqtt_logic::callback callback{async_client, conn_opts};
    async_client.set_callback(callback);
    // callback.setDBInterface(db); // SHOULD BE REMOVED IN THE FUTURE

    try {
        async_client.connect(conn_opts, nullptr, callback)->wait();
    } catch (const mqtt::exception &exc) {
        spdlog::error("Unable to connect to MQTT server {}", exc.what());
        return 1;
    }

    // Initializes operations MQTT client
    mqtt::async_client operation_client(cfg.get_mosquitto_host(), OP_CLIENT_ID);
    mqtt_logic::operation_callback op_callback{operation_client, conn_opts};
    operation_client.set_callback(op_callback);
    try {
        operation_client.connect(conn_opts, nullptr, callback)->wait();
    } catch (const mqtt::exception &exc) {
        spdlog::error("Unable to connect to MQTT server {}", exc.what());
        return 1;
    }

    // Keep program active
    std::vector<db::dbentry_t> entries;

    {
        std::unique_lock lm(mut);

        v.wait(lm, [] { return !loop; });
    }
    async_client.disconnect()->wait();
    // NEEDED?>
    // operation_client.disconnect()->wait();
    dbmanager->stop();
    spdlog::info("EXITING");
    return EXIT_SUCCESS;
}
