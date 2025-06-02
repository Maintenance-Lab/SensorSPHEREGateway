/**
 * @file mqtt_logic.hpp
 * @author Simon Zweers
 * @brief MQTT callbacks and logic
 */
#ifndef MOSQUITTO_HPP
#define MOSQUITTO_HPP

#include <utils.hpp>

#include "dbinterface/dbmanager.hpp"
#include <mqtt/client.h>


using namespace ssphere;

const std::string DATA_SINGLE_TOPIC{"data/+/msg"};
const std::string DATA_BATCH_TOPIC{"data/+/sendBatch"};
const std::string HANDSHAKE_HELLO_TOPIC{"op/+/handshake/hello"};
const std::string HANDSHAKE_ACK_TOPIC{"/handshake/ack"};
const std::string HEARTBEAT_TOPIC{"op/+/heartbeat"};

// NOTE: These constants are all separately defined, becausesome are subscribed on, and some are published on
const std::string INTERFACE_LISTUNITS{"interface/listUnits"};
const std::string INTERFACE_LISTUNITS_RESULT{"interface/listUnitsResult"};
const std::string INTERFACE_REQUEST_STATUS{"interface/handshake/requestStatus"};
const std::string INTERFACE_REQUEST_STATUS_RESULT{
    "interface/handshake/requestStatusResult"
};
const int QOS = 0;
const std::string batch_key = "batch";

const std::string CONNECT_TOPIC{"$SYS/broker/connection/#"};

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
    db::dbmanager *dbmanager_;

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
    callback(mqtt::async_client &cli, mqtt::connect_options &connOpts) :
        nretry_(0), cli_(cli), connOpts_(connOpts),
        subListener_("Subscription"),
        dbmanager_(db::dbmanager::get_instance()) {}
};

class operation_callback : public virtual mqtt::callback,
                           public virtual mqtt::iaction_listener {
    // Counter for the number of connection retries
    int nretry_;
    // The MQTT client
    mqtt::async_client &cli_;
    // Options to use if we need to reconnect
    mqtt::connect_options &connOpts_;
    // An action listener to display the result of actions.
    action_listener subListener_;
    db::dbmanager *dbmanager_;

    void reconnect();

    // (Re)connection success on Operation Topic
    void connected(const std::string &cause) override;

    // Re-connection failure
    void on_failure(const mqtt::token &tok) override;

    // (Re)connection success
    // Either this or connected() can be used for callbacks.
    void on_success(const mqtt::token &tok) override {}

    /**
     * @brief Callback function that handles incoming messages on Operation Topic
     *        and published it to the right Portal Topic
     * @param msg
     */
    void message_arrived(mqtt::const_message_ptr msg) override;

public:
    /**
     * @brief Create callback for the Operation MQTT client
     * @param cli MQTT asynchronous client
     * @param connOpts MQTT connect options
     */
    operation_callback(
        mqtt::async_client &cli,
        mqtt::connect_options &connOpts
    ) :
        nretry_(0), cli_(cli), connOpts_(connOpts),
        subListener_("Subscription"),
        dbmanager_(db::dbmanager::get_instance()) {}
};

class forward_callback : public virtual mqtt::callback,
                         public virtual mqtt::iaction_listener {
    mqtt::async_client &client_;
    mqtt::connect_options &connectOptions_;
    utils::forward_context_t &forwardContext_;
    std::shared_ptr<db::dbinterface> db;
    db::dbentry_t *entry_cursor = nullptr;

    void delivery_complete(mqtt::delivery_token_ptr token) override;

    void message_arrived(mqtt::const_message_ptr token) override;

    void connected(const mqtt::string &cause) override;

    void connection_lost(const std::string &cause) override;

    void on_success(const mqtt::token &asyncActionToken) override;

    void on_failure(const mqtt::token &asyncActionToken) override;

public:
    forward_callback(
        mqtt::async_client &client,
        mqtt::connect_options &connectOptions,
        std::shared_ptr<db::dbinterface> dbinterface,
        utils::forward_context_t &forwardContext
    );

    ~forward_callback() = default;

    void setDbEntry(db::dbentry_t *dbentry) { this->entry_cursor = dbentry; }
};

#endif// MOSQUITTO_HPP
