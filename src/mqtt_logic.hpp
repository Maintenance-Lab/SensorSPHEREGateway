/**
 * @file mqtt_logic.hpp
 * @author Simon Zweers
 * @brief MQTT callbacks and logic
 */
#ifndef MOSQUITTO_HPP
#define MOSQUITTO_HPP

#include <thread>
#include <utils.hpp>

#include "dbinterface/dbinterface_mongodb.hpp"
#include "mqtt/client.h"

using namespace ssphere;

const std::string TOPIC{"data/+/msg"};
const std::string HANDSHAKEHELLOTOPIC{"op/+/handshake/hello"};
const std::string HANDSHAKEACKTOPIC{"/handshake/ack"};
const std::string HEARTBEATTOPIC{"op/+/heartbeat"};
const std::string INTERFACELISTUNITS{"interface/listUnits"};
const std::string INTERFACELISTUNITSRESULT{"interface/listUnitsResult"};
const int QOS = 0;
const std::string batch_key = "batch";

const std::string CONNECT_TOPIC{"$SYS/broker/connection/#"};

class action_listener : public virtual mqtt::iaction_listener {
    std::string name_;

    void on_failure(const mqtt::token &asyncActionToken) override;

    void on_success(const mqtt::token &asyncActionToken) override;

public:
    action_listener(const std::string &name) : name_(name) {
    }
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
    void on_success(const mqtt::token &tok) override {
    }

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
        : nretry_(0), cli_(cli), connOpts_(connOpts), subListener_("Subscription") {
    }

    /**
     * @brief Set the database interface
     * @param dbinterface pointer to a object of a subclass of dbinterface
     */
    void setDBInterface(std::shared_ptr<db::dbinterface> ptr) {
        this->db = ptr;
    }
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
    std::shared_ptr<db::dbinterface> unit_db;

    void reconnect();

    // (Re)connection success on Operation Topic
    void connected(const std::string &cause) override;

    // Re-connection failure
    void on_failure(const mqtt::token &tok) override;

    // (Re)connection success
    // Either this or connected() can be used for callbacks.
    void on_success(const mqtt::token &tok) override {
    }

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
    operation_callback(mqtt::async_client &cli, mqtt::connect_options &connOpts)
        : nretry_(0), cli_(cli), connOpts_(connOpts), subListener_("Subscription") {
    }

    /**
     * @brief Set the database interface for Operation MQTT client
     * @param dbinterface pointer to a object of a subclass of dbinterface
     */
    void setDBInterface(std::shared_ptr<db::dbinterface> ptr) {
        this->unit_db = ptr;
    }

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
    forward_callback(mqtt::async_client &client, mqtt::connect_options &connectOptions,
                     std::shared_ptr<db::dbinterface> dbinterface, utils::forward_context_t &forwardContext);

    ~forward_callback() = default;

    void setDbEntry(db::dbentry_t *dbentry) {
        this->entry_cursor = dbentry;
    }
};

#endif// MOSQUITTO_HPP
