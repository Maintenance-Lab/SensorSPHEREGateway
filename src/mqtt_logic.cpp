#include "mqtt_logic.hpp"

#include <exception>
#include <spdlog/spdlog.h>
#include <string>
#include <sstream>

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
    if (top && !top->empty())
        spdlog::info("\ttoken topic: '{}'", (*top)[0]);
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
    spdlog::info("Subscribing to topic '{}', with clientid '{}'", TOPIC, cli_.get_client_id());
    cli_.subscribe(TOPIC, QOS, nullptr, subListener_);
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

    // Check if message is a batch message
    if (int res = message.contains(batch_key); res == true) {
        if (int res = message[batch_key].is_array(); res == true) {
            spdlog::debug("batch: {}", message.dump());
            // TODO: add data batch to database
            db->add_batch_data(msg->get_topic(), message);
        } else
            spdlog::error("message contains \"batch\" key, but it is not an array");
    } else if (int res = message.contains("data"); res == true) {
        spdlog::debug("single msg: {}", message.dump());
        db->add_data(msg->get_topic(), msg->to_string());
    } else {
        spdlog::error("JSON formatted incorrectly {}", message.dump());
    }
}

void operation_callback::connected(const std::string &cause) {
    spdlog::info("Operations client connection success");
    cli_.subscribe(HANDSHAKEHELLOTOPIC, QOS, nullptr, subListener_);
    cli_.subscribe(HEARTBEATTOPIC, QOS, nullptr, subListener_);
    cli_.subscribe(INTERFACELISTUNITS, QOS, nullptr, subListener_);
}

mqtt::message_ptr handshake_ack(const std::string &in_payload) {
    // Make json from incoming payload
    json incomingJson = json::parse(in_payload);
    // Extract mac from incoming handshake
    std::string unit_id = incomingJson["mac"];
    // Add unit MAC to Handshakeack topic
    std::string parsed_handshaketopic = "op/" + unit_id + HANDSHAKEACKTOPIC;
    // Make new mqtt message
    mqtt::message_ptr handshake_ack_message_pointer = mqtt::make_message(parsed_handshaketopic, "");
    // Create handshake ack/response json
    json payloadJson = {
        {"unit_id", unit_id},
        {"status", "ok"},
        {"type", "handshake_ack"}
    };
    std::string out_payload = payloadJson.dump();
    handshake_ack_message_pointer->set_payload(out_payload);
    handshake_ack_message_pointer->set_qos(2);
    spdlog::debug("Sending handshake ack to topic: {}", parsed_handshaketopic.c_str());
    spdlog::debug("Sending handshake ack payload: {}", in_payload.c_str());
    return handshake_ack_message_pointer;
}

mqtt::message_ptr list_units_result(std::vector<unit::unit> *units_p, const bool filterActiveOnly) {
    // Make json from incoming units
    json out_payload_json;
    // Add filteractiveonly to beginning of json
    out_payload_json["filterActiveOnly"] = filterActiveOnly;
    // Add units to json
    json units = json::array();

    // Parse units to outgoing json
    for (const auto &unit : *units_p) {
        spdlog::debug("unit: {}", unit.mac);
        spdlog::debug("last_seen: {}", unit.last_seen.time_since_epoch().count());
        json unit_json;
        unit_json["mac"] = unit.mac;
        // Need change (chatgpt for now)->
        std::time_t last_seen_time_t = std::chrono::system_clock::to_time_t(unit.last_seen);
        std::stringstream ss;
        ss << std::put_time(std::gmtime(&last_seen_time_t), "%FT%TZ"); // ISO 8601 in UTC
        unit_json["last_seen"] = ss.str();
        units.push_back(unit_json);
    }
    out_payload_json["units"] = units;


    // Make new mqtt message
    mqtt::message_ptr list_units_result_message_pointer = mqtt::make_message(INTERFACELISTUNITSRESULT, "");
    // Create handshake ack/response json
    std::string out_payload = out_payload_json.dump();
    list_units_result_message_pointer->set_payload(out_payload);
    list_units_result_message_pointer->set_qos(2);
    spdlog::debug("Sending list units result to topic: {}", INTERFACELISTUNITSRESULT.c_str());
    spdlog::debug("Sending list units result payload: {}", out_payload.c_str());
    return list_units_result_message_pointer;
}

void operation_callback::message_arrived(mqtt::const_message_ptr msg) {
    spdlog::debug("Operation arrived | topic: '{}' payload: '{}'",
                  msg->get_topic(),
                  msg->to_string());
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
        if (unit_p == nullptr) {
            unit_p = um->add_unit(mac);
        }
        if (topic.find("/handshake/hello") != std::string::npos) {
            spdlog::info("command: /handshake/hello received");
            // Create outgoing MQTT handshake ack message
            mqtt::message_ptr handshake_ack_message_pointer = handshake_ack(payload);
            // Send handshakeack mqtt message
            cli_.publish(handshake_ack_message_pointer);
        } else if (topic.find("/heartbeat") != std::string::npos) {
            spdlog::info("command: heartbeat received");
        } else if (topic.find("/validateConfigurationResult") != std::string::npos) {
            spdlog::info("command: validateConfigurationResult received");
            spdlog::warn("not implemented yet!");
        } 
        um->update_unit(db, unit_p);
    // Messages from Portal
    } else if (sub_topics[0] == "interface") {
        if (topic.find("/handshake/requestStatusResult") != std::string::npos) {
            spdlog::info("command: /handshake/requestStatusResult");
            spdlog::warn("not implemented yet!");
        } else if (topic.find("/listUnits") != std::string::npos) {
            spdlog::info("command: interface/listUnits");
            spdlog::debug("listUnits received: {}", payload);
            json inPayloadJson = json::parse(payload);
            if (inPayloadJson["filterActiveOnly"]) {
                spdlog::info("payload: filterActiveOnly==True");
                spdlog::warn("not implemented yet!");
            } else {
                spdlog::info("command: filterActiveOnly==False");
                spdlog::warn("not implemented yet!");
            }
            std::vector<unit::unit> *units_p = um->get_all_units();
            // Create outgoing MQTT list units result message
            mqtt::message_ptr list_units_result_message_pointer = list_units_result(units_p, inPayloadJson["filterActiveOnly"]);
            // Send list units result mqtt message
            cli_.publish(list_units_result_message_pointer);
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
