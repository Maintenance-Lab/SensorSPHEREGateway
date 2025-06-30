/**
 * @file mqtt_logic.hpp
 * @author Simon Zweers
 * @brief MQTT callbacks and logic
 */
#ifndef MOSQUITTO_HPP
#define MOSQUITTO_HPP

#include <utils.hpp>

#include "dbinterface/dbmanager.hpp"
#include "unitmanager.hpp"
#include <mqtt/client.h>

using namespace ssphere;

namespace ssphere::mqtt_logic {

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
const std::string INTERFACE_START_BATCH{"interface/startBatch"};
const std::string INTERFACE_STOP_BATCH{"interface/stopBatch"};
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

void send_batch_to_units(std::string in_payload, mqtt::async_client &cli_, std::string topic_suffix);

}
#endif// MOSQUITTO_HPP
