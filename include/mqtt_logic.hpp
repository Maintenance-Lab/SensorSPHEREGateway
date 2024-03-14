#ifndef MOSQUITTO_HPP
#define MOSQUITTO_HPP

#include <thread>

#include "dbinterface.hpp"
#include "mqtt/client.h"

void helloMqtt();

class mqtt_logic {
private:
    std::string host;
    std::string client_id;
    const std::vector<std::string> TOPICS{"data/#", "ctrl/command"};
    const std::vector<int> QOS{0, 0};
    mqtt::client* cli = nullptr;
    mqtt::connect_options conn_opts;
    dbinterface *dbinterface1{};
    bool stay_connected = false;
    std::jthread thread;

    // Main logic for handling the messages
    void handle_messages(std::stop_token stoken);

public:
    void set_options(
        std::string user_name,
        std::string password
        );
    void set_client(mqtt::client *client);
    void set_db(dbinterface *dbinterface);
    void connect();

    // Start the thread for handling the messages (calls handle_messages() )
    void start();

    void stop();
    mqtt_logic(mqtt::client *client);
};

#endif  // MOSQUITTO_HPP
