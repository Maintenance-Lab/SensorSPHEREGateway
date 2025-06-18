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

mqtt::message_ptr make_list_units_result(unitmanager::unitmanager *um) {
    // Make json from incoming units
    json out_payload_json;
    json units = json::array();
    std::vector<unit::unit> *units_p;
    units_p = um->get_all_units();

    // Parse units to outgoing json
    for (const auto &unit : *units_p) {
        spdlog::debug("unit: {}", unit.mac);
        spdlog::debug("last_seen: {}", unit.last_seen.time_since_epoch().count());
        json unit_json;
        unit_json["mac"] = unit.mac;
        // unit_json["firmware"] = unit.firmware;
        // unit_json["battery"] = unit.battery;

        // Need change (chatgpt for now)->
        std::time_t last_seen_time_t = std::chrono::system_clock::to_time_t(unit.last_seen);
        std::stringstream ss;
        ss << std::put_time(std::gmtime(&last_seen_time_t), "%FT%TZ"); // ISO 8600 in UTC
        unit_json["last_seen"] = ss.str();
        units.push_back(unit_json);
    }
    out_payload_json["units"] = units;

    // Make new mqtt message
    mqtt::message_ptr list_units_result_message_pointer = mqtt::make_message(INTERFACE_LISTUNITS_RESULT, "");
    std::string out_payload = out_payload_json.dump();
    list_units_result_message_pointer->set_payload(out_payload);
    list_units_result_message_pointer->set_qos(1);
    spdlog::debug("Sending list units result to topic: {}", INTERFACE_LISTUNITS_RESULT.c_str());
    spdlog::debug("Sending list units result payload: {}", out_payload.c_str());
    return list_units_result_message_pointer;
}

