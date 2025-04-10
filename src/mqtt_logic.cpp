#include "mqtt_logic.hpp"

#include <exception>
#include <spdlog/spdlog.h>

#include "nlohmann/json.hpp"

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

mqtt::message_ptr handshake_ack(const std::string &topic, const std::string &in_payload) {
    spdlog::debug("Sending handshake ack");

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

        return handshake_ack_message_pointer;
}

void operation_callback::message_arrived(mqtt::const_message_ptr msg) {
    spdlog::debug("Message arrived | topic: '{}' payload: '{}'",
                  msg->get_topic(),
                  msg->to_string());
    std::string topic = msg->get_topic();
    std::string payload = msg->get_payload_str();

    // send handshake ack to the unit
    if (topic.find("/handshake/hello") != std::string::npos) {

        // Create outgoing MQTT handshake ack message
        mqtt::message_ptr handshake_ack_message_pointer = handshake_ack(topic, payload);
        // Send handshakeack mqtt message
        cli_.publish(handshake_ack_message_pointer);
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
