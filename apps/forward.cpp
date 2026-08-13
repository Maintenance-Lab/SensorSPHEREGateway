/**
 * @file forward.cpp
 * @author Simon Zweers
 * @brief Entrypoint of the forward service.
 *
 * forward is the part of the SensorSPHERE that reads saved messages stored by the cache program.
 * forward is not required for using the base functionality of the SensorSPHERE.
 */

#include "dbinterface/dbinterface.hpp"
#include "dbinterface/dbinterface_mongodb.hpp"
#include "log_setup.hpp"
#include "mqtt_logic/forward_callback.hpp"
#include "parseconfig.hpp"
#include "spdlog/spdlog.h"
#include "utils.hpp"
#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdlib>
#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>
#include <mqtt/async_client.h>
#include <spdlog/common.h>
#include <thread>
#include <vector>

#include "config.h"

//Ad $SYS/broker/connection
using namespace ssphere;

const std::string CLIENT_ID{"forward"};
const std::string TEST_TOPIC{"test/msg"};

std::atomic loop = true;

void sig_handler(int sig) {
    spdlog::info("Signal received: {}", sig);
    loop = false;
}

void forward_messages(
    mqtt::async_client &asyncClient,
    std::shared_ptr<db::dbinterface> db,
    std::vector<db::dbentry_t> &entries
) {
    for (auto &entry: entries) {
        if (!loop) break;
        mqtt::message_ptr pubmsg = mqtt::make_message(
            utils::get_bridge_topic(entry.topic),
            entry.data,
            1,
            false
        );
        spdlog::debug("client is connected {}", asyncClient.is_connected());
        try {
            asyncClient.publish(pubmsg)->wait();
            db->set_synced_flag(entry.id, true);
        } catch (std::exception &e) {
            spdlog::error("Could not publish: {}", e.what());
        }
    }
}

int main(int argc, char *argv[]) {

    // Make sure forward is a unique process (only one forward can be active at the same time)
    utils::unique_process p{"sensorsphere_forward"};
    if (!p.get()) {
        spdlog::error("forward app already active");
        return EXIT_FAILURE;
    }

    // Register signal handlers for SIGINT and SIGTERM (Ctrl-C and systemd stop)
    std::signal(SIGINT, sig_handler);
    std::signal(SIGTERM, sig_handler);

    // Configure spdlog: colored console with forced ANSI colors
    spdlog::set_level(spdlog::level::debug);
    log::setup_console_logger();

    spdlog::info("Version: {}", PROJECT_VER);

    utils::forward_context_t ctxt{};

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
    std::shared_ptr<db::dbinterface> db;
    mongocxx::instance instance{};
    // HERE TO PREVENT IT GOING OUT OF SCOPE; Cause segfaults if placed anywhere else for some reason
    switch (cfg.get_db_type()) {
        case config::DB_TYPE_SQLITE:
            spdlog::error("SQLite is not supported anymore as a database");
            return EXIT_FAILURE;
            break;
        case config::DB_TYPE_MONGODB:
            db = std::make_shared<db::dbinterface_mongodb>(
                cfg.get_mongodb_connstr(),
                "sensorspheresensordata",
                "measurements"
            );
            break;
    }
    db->init_db();

    // Initialize MQTT connections
    mqtt::async_client asyncClient{cfg.get_forward_host(), CLIENT_ID};
    mqtt::connect_options connOpts;
    connOpts.set_clean_session(true);
    connOpts.set_user_name("admin");
    connOpts.set_password("coolrobot");
    connOpts.set_automatic_reconnect(true);
    connOpts.set_clean_session(true);
    mqtt_logic::forward_callback callback{asyncClient, connOpts, db, ctxt};
    asyncClient.set_callback(callback);
    try {
        asyncClient.connect(connOpts, nullptr, callback)->wait();
        spdlog::info("Connect succeeded");
    } catch (const mqtt::exception &exception) {
        spdlog::error("Initial connect Failed: {}", exception.what());
        return EXIT_FAILURE;
    }

    // Handle incoming entries
    int counter = 0;
    std::vector<db::dbentry_t> entries;
    std::chrono::time_point<std::chrono::system_clock> delay_timepoint =
        std::chrono::system_clock::now();
    delay_timepoint += std::chrono::seconds(cfg.get_sync_interval());
    while (loop) {
        spdlog::debug("Starting Loop");
        int entries_sent = 0;
        while (loop) {
            if (!ctxt.is_connected) {
                std::this_thread::sleep_for(std::chrono::seconds(20));
                continue;
            }
            entries.clear();
            db->get_measurement_batch(entries, cfg.get_sync_batch_size(), true);
            if (entries.empty()) { break; }
            forward_messages(asyncClient, db, entries);
            spdlog::debug("Batch received, handling now");
            entries.clear();
        }
        entries.clear();
        counter++;
        delay_timepoint += std::chrono::seconds(cfg.get_sync_interval());
        std::this_thread::sleep_until(delay_timepoint);
        spdlog::info("Entries handled this interval: {}", entries_sent);
        spdlog::debug("Starting Loop");
    }
    asyncClient.disconnect()->wait();
    return EXIT_SUCCESS;
}
