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
    cli_.subscribe(VALIDATE_CONFIG_RESULT, QOS, nullptr, subListener_);

    cli_.subscribe(INTERFACE_REQUEST_STATUS_RESULT, QOS, nullptr, subListener_);
    cli_.subscribe(INTERFACE_LISTUNITS, QOS, nullptr, subListener_);
    cli_.subscribe(INTERFACE_VALIDATE_CONFIGURATION, QOS, nullptr, subListener_);
    cli_.subscribe(INTERFACE_START_BATCH, QOS, nullptr, subListener_);
    cli_.subscribe(INTERFACE_STOP_BATCH, QOS, nullptr, subListener_);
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

    // Workflow:
    // 1. Get unit from unitmanager (see above)
    // 2. Parse message to determine msg type/command, (TODO)
    // 3. Update unit class with new data, (TODO)
    // 4. Write to database (TODO)

    // Messages from Unit
    if (sub_topics[0] == "op") {
        std::string mac = sub_topics[1];
        spdlog::debug("mac: {}", mac);
        unit::unit *unit_p = um->get_unit(mac);
        // Create unit if it does not exist
        if (unit_p == nullptr) { unit_p = um->add_unit(mac); }

        if (topic.find("/handshake/hello") != std::string::npos) {
            spdlog::info("command: /handshake/hello received");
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

            assert(dbmanager_ != nullptr);
            assert(unit_p != nullptr);
            // Update unit with new timestamp and battery percentage
            int battery_percentage;
            std::string firmware;
            try {
                battery_percentage = payload.find("batteryLevel") != std::string::npos ? json::parse(payload)["batteryLevel"].get<int>() : -1;
                firmware = payload.find("firmware") != std::string::npos ? json::parse(payload)["firmware"].get<std::string>() : "unknown";
                spdlog::debug("Parsed battery percentage: {}", battery_percentage);
                spdlog::debug("Parsed firmware: {}", firmware);
            } catch (const json::exception &e) {
                spdlog::error("JSON parsing error: {}", e.what());
            }
            um->update_unit(dbmanager_, unit_p, battery_percentage, firmware);
        } else if (topic.find("/heartbeat") != std::string::npos) {
            spdlog::info("command: heartbeat received");

            assert(dbmanager_ != nullptr);
            assert(unit_p != nullptr);
            // Update unit with new timestamp and battery percentage
            int battery_percentage;
            std::string firmware;
            try {
                battery_percentage = payload.find("batteryLevel") != std::string::npos ? json::parse(payload)["batteryLevel"].get<int>() : -1;
                firmware = payload.find("firmware") != std::string::npos ? json::parse(payload)["firmware"].get<std::string>() : "unknown";
                spdlog::debug("Parsed battery percentage: {}", battery_percentage);
                spdlog::debug("Parsed firmware: {}", firmware);
            } catch (const json::exception &e) {
                spdlog::error("JSON parsing error: {}", e.what());
            }
            um->update_unit(dbmanager_, unit_p, battery_percentage, firmware);
        } else if (topic.find("/validateConfigurationResult") !=
                   std::string::npos) {
            spdlog::info("command: validateConfigurationResult received");
            // Create outgoing MQTT handshake hello message with passthrough of config payload
            mqtt::message_ptr config_result_message_pointer = mqtt::make_message(INTERFACE_VALIDATE_CONFIGURATION_RESULT, payload);
            spdlog::debug("Sending validate config result to topic: {}", INTERFACE_VALIDATE_CONFIGURATION_RESULT.c_str());
            spdlog::debug("Sending validate config result payload: {}", payload.c_str());
            cli_.publish(config_result_message_pointer);
        }

    // Messages from Portal
    } else if (sub_topics[0] == "interface") {
        if (topic.find("/handshake/requestStatusResult") != std::string::npos) {
            spdlog::info("command: /handshake/requestStatusResult");
            // Create outgoing MQTT handshake hello message with passthrough of config payload
            mqtt::message_ptr handshake_hello_message_pointer = make_message_to_unit("/handshake/ack", payload);
            spdlog::debug("Sending: /handshake/ack", payload.c_str());
            cli_.publish(handshake_hello_message_pointer);
        } else if (topic.find("/listUnits") != std::string::npos) {
            spdlog::info("command: interface/listUnits");
            // Create outgoing MQTT list units result message
            mqtt::message_ptr list_units_result_message_pointer = make_list_units_result(um);
            // Send list units result mqtt message
            cli_.publish(list_units_result_message_pointer);
        } else if (topic.find("/validateConfiguration") != std::string::npos) {
            spdlog::info("command: /validateConfiguration");
            // Create outgoing MQTT handshake hello message with passthrough of config payload
            mqtt::message_ptr validate_config_message_pointer = make_message_to_unit("/validateConfiguration", payload);
            spdlog::debug("Sending on: op/+/validateConfiguration", payload.c_str());
            cli_.publish(validate_config_message_pointer);
        } else if (topic.find("/startBatch") != std::string::npos) {
            spdlog::info("command: /interface/startBatch");
            send_batch_to_units(payload, cli_, "/start");
        } else if (topic.find("/stopBatch") != std::string::npos) {
            spdlog::info("command: /interface/stopBatch");
            send_batch_to_units(payload, cli_, "/stop");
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
