#include "operation_callback.hpp"
#include "mqtt_logic.hpp"
#include "spdlog/spdlog.h"
#include "unitmanager.hpp"
#include "utils.hpp"
#include <mqtt/message.h>

namespace ssphere::mqtt_logic {

void operation_callback::connected(const std::string &cause) {
    spdlog::info("Operations client connection success");
    cli_.subscribe(HANDSHAKE_HELLO_TOPIC, QOS, nullptr, subListener_);
    cli_.subscribe(HEARTBEAT_TOPIC, QOS, nullptr, subListener_);
    cli_.subscribe(INTERFACE_REQUEST_STATUS_RESULT, QOS, nullptr, subListener_);
    cli_.subscribe(INTERFACE_STARTBATCH, QOS, nullptr, subListener_);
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
            spdlog::info(
                "command: /interface/startBatch, sending start command to units"
            );
            json units_json = json::parse(payload);
            spdlog::info(units_json["units"].dump());
            std::vector units_list =
                units_json["units"].template get<std::vector<std::string>>();
            spdlog::info(
                "units: {}",
                ssphere::utils::vec_to_string(units_list)
            );
            for (auto mac: units_list) {
                std::string topic = "op/" + mac + "/start";
                mqtt::message_ptr msg = mqtt::make_message(topic, "OK");
                cli_.publish(msg);
            }
        } else if (topic.find("/stopBatch") != std::string::npos) {
            spdlog::info("command: /interface/stopBatch");
            spdlog::warn("not implemented yet!");
        }
    }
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

}// namespace ssphere::mqtt_logic
