#include "mqtt_logic.hpp"

#include <cstring>
#include <exception>
#include <spdlog/spdlog.h>
#include <string>

#include "nlohmann/json.hpp"
#include "unitmanager.hpp"
#include "utils.hpp"
#include "mqtt_logic/operation_callback.hpp"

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

using namespace ssphere::mqtt_logic;

mqtt::message_ptr make_message_to_unit(
    std::string suffix_topic,
    std::string in_payload) {
    // Create outgoing MQTT message to portal,
    // with passthrough of message from the unit
    json incomingJson = json::parse(in_payload);
    std::string unit_id = incomingJson["mac"];
    // Add unit MAC to Handshakeack topic
    std::string parsed_incoming_topic = "op/" + unit_id + suffix_topic;
    mqtt::message_ptr mqtt_message_pointer =
        mqtt::make_message(parsed_incoming_topic, in_payload);

    spdlog::debug("Sending message to unit on topic: {}",
        parsed_incoming_topic.c_str());
    spdlog::debug("Sending message to unit with payload: {}",
        in_payload.c_str());
    return mqtt_message_pointer;
}