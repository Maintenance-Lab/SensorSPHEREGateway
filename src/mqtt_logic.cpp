#include "mqtt_logic.hpp"

#include <cstring>
#include <exception>
#include <spdlog/spdlog.h>
#include <string>

#include "nlohmann/json.hpp"
#include "unitmanager.hpp"
#include "utils.hpp"

using namespace ssphere;
using json = nlohmann::json;

void action_listener::on_failure(const mqtt::token &asyncActionToken) {
    spdlog::info("{} failure", name_);
}

void action_listener::on_success(const mqtt::token &asyncActionToken) {
    spdlog::info("{} success", name_);
    auto top = asyncActionToken.get_topics();
    if (top && !top->empty()) spdlog::info("\ttoken topic: '{}'", (*top)[0]);
}

void callback::reconnect() {
    std::this_thread::sleep_for(std::chrono::milliseconds(2500));
    try {
        cli_.connect(connOpts_, nullptr, *this);
    } catch (const mqtt::exception &exc) {
        spdlog::error("Reconnecting failed {}", exc.what());
    }
}

void callback::on_failure(const mqtt::token &tok) {
    spdlog::error("Connection attempt failed, reconnecting");
    if (++nretry_ > 5) {
        spdlog::error("All connection attempts failed, exiting");
        exit(1);
    }
    reconnect();
}

void callback::connected(const std::string &cause) {
    spdlog::info("Connection success");
    cli_.subscribe(DATA_SINGLE_TOPIC, QOS, nullptr, subListener_);
    cli_.subscribe(DATA_BATCH_TOPIC, QOS, nullptr, subListener_);
}

void callback::message_arrived(mqtt::const_message_ptr msg) {
    // spdlog::debug("Message arrived | topic: '{}' payload: '{}'",
    //               msg->get_topic(),
    //               msg->to_string());
    json message;
    try {
        message = json::parse(msg->to_string());
    } catch (std::exception &e) {
        spdlog::error("parse error: {}", msg->to_string());
        return;
    }

    std::string topic = msg->get_topic();
    std::vector<std::string> sub_topics = utils::split(topic, '/');

    // Check if message is a batch message
    // example topic: data/<mac>/sendBatch
    std::string &data_type = sub_topics[2];
    if (strcmp(data_type.c_str(), "sendBatch") == 0) {
        // data is sent on data/<mac>/sendBatch

        // Check if batch key exists
        if (bool res = message.contains(batch_key); res == false) {
            spdlog::error(
                "message is sent on {}, but does not contain \"batch\" key",
                topic
            );
            return;
        }
        if (bool res = message[batch_key].is_array(); res == false) {
            spdlog::error(
                "message contains \"batch\" key, but it is not an array"
            );
            return;
        }
        spdlog::debug("batch: {}", message.dump());
        dbmanager_->add_batch_data(msg->get_topic(), message);

    } else if (strcmp(data_type.c_str(), "msg") == 0) {
        // data is sent on data/<mac>/msg

        // data contains data key
        if (int res = message.contains("data"); res == true) {
            spdlog::debug("single msg: {}", message.dump());
            dbmanager_->add_data(msg->get_topic(), msg->to_string());
        }
    } else {
        spdlog::error(
            "data is not being sent on the correct topic",
            message.dump()
        );
    }
}

void operation_callback::connected(const std::string &cause) {
    spdlog::info("Operations client connection success");
    cli_.subscribe(HANDSHAKE_HELLO_TOPIC, QOS, nullptr, subListener_);
    cli_.subscribe(HEARTBEAT_TOPIC, QOS, nullptr, subListener_);
    cli_.subscribe(INTERFACE_REQUEST_STATUS_RESULT, QOS, nullptr, subListener_);
}

void operation_callback::message_arrived(mqtt::const_message_ptr msg) {
    spdlog::debug(
        "Operation arrived | topic: '{}' payload: '{}'",
        msg->get_topic(),
        msg->to_string()
    );
    std::string topic = msg->get_topic();
    std::string payload = msg->get_payload_str();

    // Obtain all of the subtopics for determining command type
    std::vector<std::string> sub_topics = utils::split(topic, '/');

    unitmanager::unitmanager *um = unitmanager::unitmanager::get_instance();
    // FIXME: NEEDS TO BE CHANGED, NOT ALWAYS THE CASE(IF MESSAGE IS FROM PORTAL) >
    std::string mac = sub_topics[1];

    spdlog::debug("mac: {}", mac);
    unit::unit *unit_p = um->get_unit(mac);
    if (unit_p == nullptr) { unit_p = um->add_unit(mac); }

    // Workflow:
    // 1. Get unit from unitmanager (see above)
    // 2. Parse message to determine msg type/command, (TODO)
    // 3. Update unit class with new data, (TODO)
    // 4. Write to database (TODO)

    // Messages from Unit
    if (sub_topics[0] == "op") {
        if (topic.find("/handshake/hello") != std::string::npos) {
            // Create outgoing MQTT handshake hello message with passthrough of config payload
            mqtt::message_ptr handshake_hello_message_pointer =
                mqtt::make_message(INTERFACE_REQUEST_STATUS, payload);
            spdlog::debug(
                "Sending handshake hello to topic: {}",
                INTERFACE_REQUEST_STATUS.c_str()
            );
            spdlog::debug(
                "Sending handshake hello payload: {}",
                payload.c_str()
            );
            cli_.publish(handshake_hello_message_pointer);
            spdlog::info("command: /handshake/hello received");
        } else if (topic.find("/heartbeat") != std::string::npos) {
            spdlog::info("command: heartbeat received");
        } else if (topic.find("/validateConfigurationResult") !=
                   std::string::npos) {
            spdlog::info("command: validateConfigurationResult received");
            spdlog::warn("not implemented yet!");
        }
        assert(dbmanager_ != nullptr);
        assert(unit_p != nullptr);
        um->update_unit(dbmanager_, unit_p);
        // Messages from Portal
    } else if (sub_topics[0] == "interface") {
        if (topic.find("/handshake/requestStatusResult") != std::string::npos) {
            spdlog::info("command: /handshake/requestStatusResult");
            // Create outgoing MQTT handshake hello ack message,
            // with passthrough of status from the portal
            json incomingJson = json::parse(payload);
            std::string unit_id = incomingJson["mac"];
            // Add unit MAC to Handshakeack topic
            std::string parsed_handshake_ack_topic =
                "op/" + unit_id + HANDSHAKE_ACK_TOPIC;
            mqtt::message_ptr handshake_hello_message_pointer =
                mqtt::make_message(parsed_handshake_ack_topic, payload);
            spdlog::debug(
                "Sending handshake ack to topic: {}",
                parsed_handshake_ack_topic.c_str()
            );
            spdlog::debug("Sending handshake ack payload: {}", payload.c_str());
            cli_.publish(handshake_hello_message_pointer);
        } else if (topic.find("/listUnits") != std::string::npos) {
            spdlog::info("command: interface/listUnits");
            spdlog::warn("not implemented yet!");
        } else if (topic.find("/validateConfiguration") != std::string::npos) {
            spdlog::info("command: /validateConfiguration");
            spdlog::warn("not implemented yet!");
        } else if (topic.find("/startBatch") != std::string::npos) {
            spdlog::info("command: /interface/startBatch");
            spdlog::warn("not implemented yet!");
        } else if (topic.find("/stopBatch") != std::string::npos) {
            spdlog::info("command: /interface/stopBatch");
            spdlog::warn("not implemented yet!");
        }
    }

    um->update_unit(dbmanager_->db.get(), unit_p);
}


void operation_callback::reconnect() {
    std::this_thread::sleep_for(std::chrono::milliseconds(2500));
    try {
        cli_.connect(connOpts_, nullptr, *this);
    } catch (const mqtt::exception &exc) {
        spdlog::error("Reconnecting failed {}", exc.what());
    }
}

void operation_callback::on_failure(const mqtt::token &tok) {
    spdlog::error("Operation Connection attempt failed, reconnecting");
    if (++nretry_ > 5) {
        spdlog::error("All connection attempts failed, exiting");
        exit(1);
    }
    reconnect();
}

void forward_callback::delivery_complete(mqtt::delivery_token_ptr token) {
    spdlog::debug("Delivery complete: | topic: {}, payload: {}",
                  token->get_message()->get_topic().c_str(),
                  token->get_message()->get_payload_str().c_str());
}

void forward_callback::message_arrived(mqtt::const_message_ptr token) {
    spdlog::debug("MSG arrived");
    spdlog::debug("\t Topic: {}", token->get_topic().c_str());
    spdlog::debug("\t Payload: {}", token->get_payload_str().c_str());
    if (strcmp(token->get_payload().c_str(), "1") == 0) {
        forwardContext_.is_connected = true;
    } else {
        forwardContext_.is_connected = false;
    }
}

void forward_callback::connected(const mqtt::string &cause) {
    spdlog::debug("Connection success");
    spdlog::debug("Subscribing to topic '{}', with clientid '{}'", CONNECT_TOPIC, client_.get_client_id());
    try {
        client_.subscribe(CONNECT_TOPIC, 0);
    } catch (const mqtt::exception &exception) {
        spdlog::error("subscribe Failed: {}", exception.what());
    }
}

void forward_callback::connection_lost(const std::string &cause) {
    spdlog::debug("Connection LOST {}", cause);
    client_.connect(connectOptions_);
}

void forward_callback::on_success(const mqtt::token &asyncActionToken) {
    spdlog::info("Success:");
}

void forward_callback::on_failure(const mqtt::token &asyncActionToken) {
    spdlog::error("Failed:");
}

forward_callback::forward_callback(mqtt::async_client &client, mqtt::connect_options &connectOptions,
                                   std::shared_ptr<db::dbinterface> dbinterface, utils::forward_context_t &forwardContext)
    : client_(client),
      connectOptions_(connectOptions),
      forwardContext_(forwardContext),
      db(dbinterface) {
}
