#include <iostream>
#include <atomic>

#include <cstdlib>
#include <mongocxx/instance.hpp>
#include <mongocxx/client.hpp>
#include "mqtt/async_client.h"
#include "dbinterface.hpp"
#include "parseconfig.hpp"
#include "utils.hpp"

//Ad $SYS/broker/connection

const std::string DFLT_ADDRESS{"mqtt://localhost:1883"};
const std::string CLIENT_ID{"gateway"};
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
        std::cout << "\nOnsuccess callbakc, topic; " << (*topics)[0] << std::endl;
        is_connected = true;
    }

public:
    explicit connection_sublistener(const std::string &name) : name_(name) {}
};

class syncCallback : public virtual mqtt::callback,
                     public virtual mqtt::iaction_listener {
    mqtt::async_client &client_;
    mqtt::connect_options &connectOptions_;
    connection_sublistener subListener_{"HelloWOrld"};
    std::shared_ptr<dbinterface> db;
    dbentry_t *entry_cursor;

    void delivery_complete(mqtt::delivery_token_ptr token) override {
        std::printf("MSG delivery complete\n");
        std::printf("\t Topic: %s\n", token->get_message()->get_topic().c_str());
        std::printf("\t Payload: %s\n", token->get_message()->get_payload_str().c_str());
    }

    void message_arrived(mqtt::const_message_ptr token) override {
        std::printf("MSG arrived\n");
        std::printf("\t Topic: %s\n", token->get_topic().c_str());
        std::printf("\t Payload: %s\n", token->get_payload_str().c_str());
        if (strcmp(token->get_payload().c_str(), "1") == 0) {
            is_connected = true;
        } else {
            is_connected = false;
        }
    }

    void connected(const mqtt::string &cause) override {
        std::cout << "\nConnection success" << std::endl;
        std::cout << "\nSubscribing to topic '" << CONNECT_TOPIC << "'\n"
                  << "\nSubscribing to topic '" << TEST_TOPIC << "'\n"
                  << "\tfor client " << client_.get_client_id();
        try {
            client_.subscribe(CONNECT_TOPIC, 0);
        } catch (const mqtt::exception &exception) {
            std::fprintf(stderr, "subscribe Failed: %s\n", exception.what());
        }
    }

    void on_success(const mqtt::token &asyncActionToken) override {

    }

    void on_failure(const mqtt::token &asyncActionToken) override {
        std::fprintf(stderr, "Failed to connect");
    }

public:
    syncCallback(mqtt::async_client &client, mqtt::connect_options &connectOptions,
                 std::shared_ptr<dbinterface> dbinterface)
            : client_(client),
              connectOptions_(connectOptions),
              subListener_("SubListener"), db(dbinterface) {};

    void setDbEntry(dbentry_t *dbentry) {
        this->entry_cursor = dbentry;
    }
};

int main() {
    std::string cfg_filepath{"config/examples/sensorshpere.conf"};
    config cfg(cfg_filepath);

    if (cfg.get_cloud_host().empty()) {
        std::fprintf(stderr, "Error: Cloud Sync App started, but no cloud host configured\n");
        exit(1);
    }

    std::shared_ptr<dbinterface> db;

    mongocxx::instance instance{}; // HERE TO PREVENT IT GOING OUT OF SCOPE; Cause segfaults if placed anywhere else for some reason

    switch (cfg.get_db_type()) {
        case DB_TYPE_SQLITE:
            db = std::make_shared<dbinterface_sqlite>();
            break;
        case DB_TYPE_MONGODB:
            db = std::make_shared<dbinterface_mongodb>();
            break;
    }

    mqtt::async_client asyncClient{DFLT_ADDRESS, CLIENT_ID};
    mqtt::connect_options connOpts;
    connOpts.set_clean_session(true);
    connOpts.set_user_name("admin");
    connOpts.set_password("coolrobot");
    syncCallback callback{asyncClient, connOpts, db};
    asyncClient.set_callback(callback);

    try {
        asyncClient.connect(connOpts, nullptr, callback);
    } catch (const mqtt::exception &exception) {
        std::fprintf(stderr, "connect Failed: %s", exception.what());
    }

    int counter = 0;

    std::vector<dbentry_t> entries;
    while (is_connected) {
        try {
            db->getAllMeasurements(entries, true);
            for (auto &entry: entries) {
                mqtt::message_ptr pubmsg = mqtt::make_message(getBridgeTopic(entry.topic), entry.data, 1, false);
                callback.setDbEntry(&entry);
                auto tok = asyncClient.publish(pubmsg);
                db->setSyncedFlag(entry.id, true);
            }
        } catch (std::exception &e) {
            std::printf("Error occured: ");
            std::cout << e.what() << std::endl;
        }
        std::this_thread::sleep_for(std::chrono::seconds(cfg.get_sync_interval()));
        std::printf("BRIDGE ONLINE\n");
        entries.clear();
        counter++;
    }
    asyncClient.disconnect()->wait();
}