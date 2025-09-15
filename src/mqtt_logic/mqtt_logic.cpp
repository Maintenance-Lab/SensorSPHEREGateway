#include "mqtt_logic.hpp"

#include <cstring>
#include <exception>
#include <spdlog/spdlog.h>
#include <string>

#include "nlohmann/json.hpp"
#include "unitmanager.hpp"
#include "utils.hpp"
#include "mqtt_logic/operation_callback.hpp"

#include "dbinterface/dbmanager.hpp"

using namespace ssphere;
using json = nlohmann::json;
namespace ssphere::mqtt_logic {

void action_listener::on_failure(const mqtt::token &asyncActionToken) {
    spdlog::info("{} failure", name_);
}

void action_listener::on_success(const mqtt::token &asyncActionToken) {
    spdlog::info("{} success", name_);
    auto top = asyncActionToken.get_topics();
    if (top && !top->empty()) spdlog::info("\ttoken topic: '{}'", (*top)[0]);
}

void send_batch_to_units(std::string in_payload, mqtt::async_client &cli_, std::string topic_suffix) {
    json new_payload = {{"action", topic_suffix}};
        std::string string_new_payload = new_payload.dump();
    json units_json = json::parse(in_payload);
    spdlog::info(units_json["units"].dump());
    std::vector units_list =
        units_json["units"].template get<std::vector<std::string>>();
    spdlog::info(
        "units: {}",
        ssphere::utils::vec_to_string(units_list)
    );
    
    for (auto mac: units_list) {
        std::string parsed_topic = "op/" + mac + topic_suffix;
        mqtt::message_ptr mqtt_message_pointer = mqtt::make_message(parsed_topic, string_new_payload);

        spdlog::debug("Sending message to unit on topic: {}", 
            parsed_topic.c_str());
        spdlog::debug("Sending message to unit with payload: {}",
            string_new_payload.c_str());

        cli_.publish(mqtt_message_pointer);
    }
}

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

mqtt::message_ptr make_list_units_result(db::dbmanager *dbmanager_, unitmanager::unitmanager *um) {
    // Make json from incoming units
    json out_payload_json;
    json units = json::array();
    std::vector<unit::unit> *units_p;
    units_p = um->get_all_units();

    // Parse units to outgoing json
    for (const auto &unit : *units_p) {
        // Query unit data from database
        std::string unit_mac = unit.mac;
        
        auto [last_seen, battery, firmware] = dbmanager_->db->get_unit_data(unit_mac);
        // unit::unit unit_data = um->get_data(dbmanager_, unit_mac);
        // unit::unit unit = get_data(*dbmanager_, &mac);

        spdlog::debug("batteryLevel: {}", battery);
        spdlog::debug("firmware: {}", firmware);
        spdlog::debug("lastSeen: {}", std::chrono::duration_cast<std::chrono::milliseconds>(last_seen.time_since_epoch()).count());

        json unit_json;
        unit_json["mac"] = unit.mac;
        unit_json["firmware"] = firmware;
        unit_json["battery"] = battery;

        // Convert the timepoint to time_since_epoch(can be nanoseconds on many platforms)
        // to milliseconds via duration_cast and lastly using .count (milliseconds) into a time_point.
        unit_json["lastSeen"] = std::chrono::duration_cast<std::chrono::milliseconds>(last_seen.time_since_epoch()).count();
        units.push_back(unit_json);
    }
    out_payload_json["units"] = units;

    // Make new mqtt message
    std::string out_payload = out_payload_json.dump();
    mqtt::message_ptr list_units_result_message_pointer = mqtt::make_message(INTERFACE_LISTUNITS_RESULT, out_payload);
    list_units_result_message_pointer->set_qos(2);
    spdlog::debug("Sending list units result to topic: {}", INTERFACE_LISTUNITS_RESULT.c_str());
    spdlog::debug("Sending list units result payload: {}", out_payload.c_str());
    return list_units_result_message_pointer;
}
}
