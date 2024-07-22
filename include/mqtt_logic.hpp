#ifndef MOSQUITTO_HPP
#define MOSQUITTO_HPP

#include <thread>

#include "dbinterface.hpp"
#include "mqtt/client.h"

using namespace ssphere;

void helloMqtt();

const std::string TOPIC{"data/#"};
const int QOS = 0;

class mqtt_logic {
private:
    std::string host;
    std::string client_id;
    const std::vector<std::string> TOPICS{"data/#", "ctrl/command"};
    const std::vector<int> QOS{0, 0};
    mqtt::client *cli = nullptr;
    mqtt::connect_options conn_opts;
    db::dbinterface *dbinterface1{};
    bool stay_connected = false;
    std::jthread thread;

    // Main logic for handling the messages
    void handle_messages(std::stop_token stoken);

public:
    void set_options(
            std::string user_name,
            std::string password);

    void set_client(mqtt::client *client);

    void set_db(db::dbinterface *dbinterface);

    void connect();

    // Start the thread for handling the messages (calls handle_messages() )
    void start();

    void stop();

    mqtt_logic(mqtt::client *client);
};

class action_listener : public virtual mqtt::iaction_listener {
    std::string name_;

    void on_failure(const mqtt::token &asyncActionToken) override;

    void on_success(const mqtt::token &asyncActionToken) override;

public:
    action_listener(const std::string &name) : name_(name) {}
};

/**
 * MQTT callback class for the mqtt callbackes used in `cache` app
 */
class callback : public virtual mqtt::callback,
                 public virtual mqtt::iaction_listener {
    // Counter for the number of connection retries
    int nretry_;
    // The MQTT client
    mqtt::async_client &cli_;
    // Options to use if we need to reconnect
    mqtt::connect_options &connOpts_;
    // An action listener to display the result of actions.
    action_listener subListener_;
    std::shared_ptr<db::dbinterface> db;

    void reconnect();

    // Re-connection failure
    void on_failure(const mqtt::token &tok) override;

    // (Re)connection success
    // Either this or connected() can be used for callbacks.
    void on_success(const mqtt::token &tok) override {}

    // (Re)connection success
    void connected(const std::string &cause) override;

    /**
     * @brief Callback function that handles incoming messages and writing it to the database
     * @param msg
     */
    void message_arrived(mqtt::const_message_ptr msg) override;

public:
    /**
     * @brief Create callback for the MQTT client
     * @param cli MQTT asynchronous client
     * @param connOpts MQTT connect options
     */
    callback(mqtt::async_client &cli, mqtt::connect_options &connOpts)
        : nretry_(0), cli_(cli), connOpts_(connOpts), subListener_("Subscription") {}

    /**
     * @brief Set the database interface
     * @param dbinterface pointer to a object of a subclass of dbinterface
     */
    void setDBInterface(std::shared_ptr<db::dbinterface> ptr) {
        this->db = ptr;
    }
};

class mqtt_logic_async {
private:
    mqtt::async_client &cli;
    mqtt::connect_options connOpts;
    db::dbinterface_sqlite *dbinterface1 = nullptr;

public:
    mqtt_logic_async(const std::string &user, const std::string &passwd,
                     db::dbinterface_sqlite *dbinterface, mqtt::async_client &cli);

    void start();
};

#endif// MOSQUITTO_HPP
