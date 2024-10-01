#include <chrono>
#include <csignal>
#include <cstdlib>
#include <thread>

#include "spdlog/spdlog.h"

#include "dbinterface.hpp"
#include "mqtt_logic.hpp"
#include "parseconfig.hpp"
#include "utils.hpp"

using namespace std;
using namespace std::chrono;
using namespace ssphere;

const std::string DFLT_ADDRESS{"mqtt://localhost:1883"};
const std::string CLIENT_ID{"cache"};
atomic loop = true;

void sig_handler(int sig) {
    spdlog::info("Signal received: {}", sig);
    loop = false;
}

int main(int argc, char *argv[]) {
    utils::unique_process p{"sensorsphere_cache"};
    if (!p.get()) {
        spdlog::error("cache app already active");
        return EXIT_FAILURE;
    }

    std::signal(SIGINT, sig_handler);
    std::signal(SIGTERM, sig_handler);
    std::string cfg_filepath;
    spdlog::set_level(spdlog::level::debug);
    spdlog::set_pattern("[%H:%M:%S.%e] [%^%l%$] %v");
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
    config::config cfg(cfg_filepath);
    cfg.parse();

    std::shared_ptr<db::dbinterface> db;
    mongocxx::instance instance{};// HERE TO PREVENT IT GOING OUT OF SCOPE; Cause segfaults if placed anywhere else for some reason
    switch (cfg.get_db_type()) {
        case config::DB_TYPE_SQLITE:
            db = std::make_shared<db::dbinterface_sqlite>();
            break;
        case config::DB_TYPE_MONGODB:
            db = std::make_shared<db::dbinterface_mongodb>(cfg.get_mongodb_connstr(), "sensorspheresensordata", "measurements");
            break;
    }
    db->init_db();

    // Create ASYNC client
    mqtt::async_client async_client(DFLT_ADDRESS, CLIENT_ID);
    mqtt::connect_options conn_opts;
    conn_opts.set_clean_session(true);
    conn_opts.set_user_name("admin");
    conn_opts.set_password("coolrobot");
    conn_opts.set_clean_session(true);
    conn_opts.set_automatic_reconnect(true);
    callback callback{async_client, conn_opts};
    async_client.set_callback(callback);
    callback.setDBInterface(db);
    //mqtt_logic_async mqttLogicAsync("admin", "coolrobot", &dbinterface, asyncClient);
    try {
        async_client.connect(conn_opts, nullptr, callback)->wait();
    } catch (const mqtt::exception &exc) {
        spdlog::error("Unable to connect to MQTT server {}", exc.what());
        return 1;
    }
    std::vector<db::dbentry_t> entries;
    while (loop) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    async_client.disconnect()->wait();
    spdlog::info("EXITING");
    return 0;
}
