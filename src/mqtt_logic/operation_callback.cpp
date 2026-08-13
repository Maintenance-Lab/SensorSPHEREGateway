#include "operation_callback.hpp"
#include "log_card.hpp"
#include "mqtt_logic.hpp"
#include "spdlog/spdlog.h"
#include "unitmanager.hpp"
#include "utils.hpp"
#include <mqtt/message.h>
#include <chrono>
#include <string>
#include <unordered_map>

namespace ssphere::mqtt_logic {

// Per-mac last heartbeat timestamp for the missed-heartbeat watchdog
static std::unordered_map<std::string, std::chrono::steady_clock::time_point>
    s_last_heartbeat;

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
    spdlog::trace(
        "Operation arrived | topic: '{}' payload: '{}'",
        msg->get_topic(),
        msg->to_string()
    );
    std::string topic = msg->get_topic();
    std::string payload = msg->get_payload_str();

    // Obtain all of the subtopics for determining command type
    std::vector<std::string> sub_topics = utils::split(topic, '/');

    unitmanager::unitmanager *um = unitmanager::unitmanager::get_instance();

    // Messages from Unit
    if (sub_topics[0] == "op") {
        std::string mac = sub_topics[1];
        unit::unit *unit_p = um->get_unit_from_mapping(mac);
        // Create unit if it does not exist
        bool is_new = (unit_p == nullptr);
        if (unit_p == nullptr) { unit_p = um->add_unit(mac); }

        if (topic.find("/handshake/hello") != std::string::npos) {
            auto hello = json::parse(payload);
            std::string model = hello.value("model", "unknown");
            std::string firmware = hello.value("firmware", "unknown");
            std::string summary = mac + (is_new ? "  • NEW unit" : "") +
                                  "  • " + model + " v" + firmware;
            spdlog::info(log::card(log::unit_to_gw(), "hello", summary));

            mqtt::message_ptr handshake_hello_message_pointer =
                mqtt::make_message(INTERFACE_REQUEST_STATUS, payload);
            spdlog::info(
                log::card(log::gw_to_portal(), "requestStatus", mac));
            cli_.publish(handshake_hello_message_pointer);

            assert(dbmanager_ != nullptr);
            assert(unit_p != nullptr);
            // Update unit with new timestamp and battery percentage
            try {
                int battery_percentage = payload.find("batteryLevel") != std::string::npos ? json::parse(payload)["batteryLevel"].get<int>() : -1;
                std::string firmware = payload.find("firmware") != std::string::npos ? json::parse(payload)["firmware"].get<std::string>() : "unknown";
                um->update_unit(dbmanager_, unit_p, battery_percentage, firmware);
            } catch (const json::exception &e) {
                spdlog::error("JSON parsing error: {}", e.what());
            }
        } else if (topic.find("/heartbeat") != std::string::npos) {
            auto hb = json::parse(payload);

            // Missed-heartbeat watchdog: warn when gap > 2x the interval (10s)
            auto now = std::chrono::steady_clock::now();
            auto it = s_last_heartbeat.find(mac);
            if (it != s_last_heartbeat.end()) {
                auto gap = std::chrono::duration_cast<std::chrono::seconds>(
                               now - it->second)
                               .count();
                if (gap > 25) {
                    spdlog::warn(log::card(
                        log::unit_to_gw(), "heartbeat",
                        mac + "  • MISSING (last " + std::to_string(gap) +
                            "s ago)"));
                }
            }
            s_last_heartbeat[mac] = now;

            std::string summary = mac + "  • up=" +
                                  std::to_string(hb.value("uptime", 0)) + "s";
            // Cable-powered units omit batteryLevel entirely
            if (hb.contains("batteryLevel")) {
                summary += "  • battery=" +
                           std::to_string(hb.value("batteryLevel", -1)) + "%";
            } else {
                summary += "  • cable";
            }
            summary += "  • fw v" + hb.value("firmware", "?");
            summary += "  • " + hb.value("ipAddress", "?");
            spdlog::info(log::card(log::unit_to_gw(), "heartbeat", summary));

            assert(dbmanager_ != nullptr);
            assert(unit_p != nullptr);
            // Update unit with new timestamp and battery percentage
            try {
                int battery_percentage = payload.find("batteryLevel") != std::string::npos ? json::parse(payload)["batteryLevel"].get<int>() : -1;
                std::string firmware = payload.find("firmware") != std::string::npos ? json::parse(payload)["firmware"].get<std::string>() : "unknown";
                um->update_unit(dbmanager_, unit_p, battery_percentage, firmware);
            } catch (const json::exception &e) {
                spdlog::error("JSON parsing error: {}", e.what());
            }
        } else if (topic.find("/validateConfigurationResult") !=
                   std::string::npos) {
            auto res = json::parse(payload);
            std::string summary = mac + "  • sampleRate=" +
                                  std::to_string(res.value("sampleRate", 0)) +
                                  "Hz";
            spdlog::info(log::card(log::unit_to_gw(), "configResult", summary));
            // Create outgoing MQTT handshake hello message with passthrough of config payload
            mqtt::message_ptr config_result_message_pointer = mqtt::make_message(INTERFACE_VALIDATE_CONFIGURATION_RESULT, payload);
            spdlog::info(
                log::card(log::gw_to_portal(), "configResult", mac));
            cli_.publish(config_result_message_pointer);
        }

    // Messages from Portal
    } else if (sub_topics[0] == "interface") {
        if (topic.find("/handshake/requestStatusResult") != std::string::npos) {
            auto res = json::parse(payload);
            std::string mac = res.value("mac", "");
            std::string status = res.value("status", "?");
            spdlog::info(log::card(
                log::portal_to_gw(), "requestStatusResult",
                mac + "  • status=" + status));
            // Create outgoing MQTT handshake hello message with passthrough of config payload
            mqtt::message_ptr handshake_hello_message_pointer = make_message_to_unit("/handshake/ack", payload);
            spdlog::info(log::card(
                log::gw_to_unit(), "handshakeAck", mac + "  • status=" + status));
            cli_.publish(handshake_hello_message_pointer);
        } else if (topic.find("/listUnits") != std::string::npos) {
            spdlog::info(log::card(log::portal_to_gw(), "listUnits", ""));
            // Create outgoing MQTT list units result message
            mqtt::message_ptr list_units_result_message_pointer = make_list_units_result(dbmanager_, um);
            // Send list units result mqtt message
            cli_.publish(list_units_result_message_pointer);
        } else if (topic.find("/validateConfiguration") != std::string::npos) {
            auto res = json::parse(payload);
            std::string mac = res.value("mac", "");
            spdlog::info(
                log::card(log::portal_to_gw(), "validateConfiguration", mac));
            // Create outgoing MQTT handshake hello message with passthrough of config payload
            mqtt::message_ptr validate_config_message_pointer = make_message_to_unit("/validateConfiguration", payload);
            spdlog::info(
                log::card(log::gw_to_unit(), "validateConfiguration", mac));
            cli_.publish(validate_config_message_pointer);
        } else if (topic.find("/startBatch") != std::string::npos) {
            auto res = json::parse(payload);
            std::string units = res.contains("units")
                                    ? utils::vec_to_string(
                                          res["units"].get<std::vector<std::string>>())
                                    : "";
            spdlog::info(log::card(log::portal_to_gw(), "startBatch",
                                   units.empty() ? "" : "units=[" + units + "]"));
            send_batch_to_units(payload, cli_, "/start");
        } else if (topic.find("/stopBatch") != std::string::npos) {
            auto res = json::parse(payload);
            std::string units = res.contains("units")
                                    ? utils::vec_to_string(
                                          res["units"].get<std::vector<std::string>>())
                                    : "";
            spdlog::info(log::card(log::portal_to_gw(), "stopBatch",
                                   units.empty() ? "" : "units=[" + units + "]"));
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
