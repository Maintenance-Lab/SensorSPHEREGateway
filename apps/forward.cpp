#include "dbinterface.hpp"
#include "mqtt/async_client.h"
#include "parseconfig.hpp"
#include "spdlog/spdlog.h"
#include "utils.hpp"
#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdlib>
#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>
#include <spdlog/common.h>
#include <thread>
#include <vector>

//Ad $SYS/broker/connection
using namespace ssphere;

const std::string DFLT_ADDRESS{"mqtt://localhost:1883"};
const std::string CLIENT_ID{"forward"};
const std::string CONNECT_TOPIC{"$SYS/broker/connection/#"};
const std::string TEST_TOPIC{"test/msg"};

std::atomic<bool> is_connected = true;

class connection_sublistener : public virtual mqtt::iaction_listener {
    std::string name_;

    void on_failure(const mqtt::token &asyncActionToken) override {
        is_connected = false;
    }

    void on_success(const mqtt::token &asyncActionToken) override {
        auto topics = asyncActionToken.get_topics();
        spdlog::debug("Onsuccess callback, topic; {}", (*topics)[0]);
        is_connected = true;
    }

public:
    explicit connection_sublistener(const std::string &name) : name_(name) {
    }
};

class syncCallback : public virtual mqtt::callback,
                     public virtual mqtt::iaction_listener {
    mqtt::async_client &client_;
    mqtt::connect_options &connectOptions_;
    connection_sublistener subListener_{"HelloWOrld"};
    std::shared_ptr<db::dbinterface> db;
    db::dbentry_t *entry_cursor;

    void delivery_complete(mqtt::delivery_token_ptr token) override {
        spdlog::debug("Delivery complete: | topic: {}, payload: {}",
                      token->get_message()->get_topic().c_str(),
                      token->get_message()->get_payload_str().c_str());
    }

    void message_arrived(mqtt::const_message_ptr token) override {
        spdlog::debug("MSG arrived");
        spdlog::debug("\t Topic: {}", token->get_topic().c_str());
        spdlog::debug("\t Payload: {}", token->get_payload_str().c_str());
        if (strcmp(token->get_payload().c_str(), "1") == 0) {
            is_connected = true;
        } else {
            is_connected = false;
        }
    }

    void connected(const mqtt::string &cause) override {
        spdlog::debug("Connection success");
        spdlog::debug("Subscribing to topic '{}', with clientid '{}'", CONNECT_TOPIC, client_.get_client_id());
        try {
            client_.subscribe(CONNECT_TOPIC, 0);
        } catch (const mqtt::exception &exception) {
            spdlog::error("subscribe Failed: {}", exception.what());
        }
    }

    void connection_lost(const std::string &cause) override {
        spdlog::debug("Connection LOST {}", cause);
        client_.connect(connectOptions_);
    }

    void on_success(const mqtt::token &asyncActionToken) override {
        spdlog::info("Success:");
    }

    void on_failure(const mqtt::token &asyncActionToken) override {
        spdlog::error("Failed:");
    }

public:
    syncCallback(mqtt::async_client &client, mqtt::connect_options &connectOptions,
                 std::shared_ptr<db::dbinterface> dbinterface)
        : client_(client),
          connectOptions_(connectOptions),
          subListener_("SubListener"), db(dbinterface) {
          };

    void setDbEntry(db::dbentry_t *dbentry) {
        this->entry_cursor = dbentry;
    }
};

std::atomic loop = true;

void sig_handler(int sig) {
    spdlog::info("Signal received: {}", sig);
    loop = false;
}

void forward_messages(mqtt::async_client &asyncClient, std::shared_ptr<db::dbinterface> db, std::vector<db::dbentry_t> &entries) {
    for (auto &entry: entries) {
        if (!loop) break;
        mqtt::message_ptr pubmsg = mqtt::make_message(utils::get_bridge_topic(entry.topic), entry.data, 1, false);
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

    utils::unique_process p{"sensorsphere_forward"};
    if (!p.get()) {
        spdlog::error("forward app already active");
        return EXIT_FAILURE;
    }

    std::signal(SIGINT, sig_handler);
    std::signal(SIGTERM, sig_handler);

    spdlog::set_level(spdlog::level::debug);
    spdlog::set_pattern("[%H:%M:%S.%e] [%^%l%$] %v");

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
    config::config cfg(cfg_filepath);
    cfg.parse();

    std::shared_ptr<db::dbinterface> db;

    mongocxx::instance instance{};
    // HERE TO PREVENT IT GOING OUT OF SCOPE; Cause segfaults if placed anywhere else for some reason

    switch (cfg.get_db_type()) {
        case config::DB_TYPE_SQLITE:
            db = std::make_shared<db::dbinterface_sqlite>();
            break;
        case config::DB_TYPE_MONGODB:
            db = std::make_shared<db::dbinterface_mongodb>(cfg.get_mongodb_connstr(), "sensorspheresensordata", "measurements");
            break;
    }
    db->init_db();

    mqtt::async_client asyncClient{DFLT_ADDRESS, CLIENT_ID};
    mqtt::connect_options connOpts;
    connOpts.set_clean_session(true);
    connOpts.set_user_name("admin");
    connOpts.set_password("coolrobot");
    connOpts.set_automatic_reconnect(true);
    connOpts.set_clean_session(true);
    syncCallback callback{asyncClient, connOpts, db};
    asyncClient.set_callback(callback);

    try {
        asyncClient.connect(connOpts, nullptr, callback);
        spdlog::info("Connect succeeded");
    } catch (const mqtt::exception &exception) {
        spdlog::error("Initial connect Failed: {}", exception.what());
    }

    int counter = 0;

    std::vector<db::dbentry_t> entries;
    std::chrono::time_point<std::chrono::system_clock> delay_timepoint = std::chrono::system_clock::now();
    delay_timepoint += std::chrono::seconds(cfg.get_sync_interval());
    while (loop) {
        spdlog::debug("Starting Loop");
        int entries_sent = 0;
        while (loop) {
            if (!is_connected) {
                std::this_thread::sleep_for(std::chrono::seconds(20));
                continue;
            }
            entries.clear();
            db->get_measurement_batch(entries, cfg.get_sync_batch_size(), true);
            if (entries.empty()) {
                break;
            }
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
}
