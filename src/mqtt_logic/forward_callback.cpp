#include "forward_callback.hpp"

#include "spdlog/spdlog.h"

namespace ssphere::mqtt_logic {

void forward_callback::delivery_complete(mqtt::delivery_token_ptr token) {
    spdlog::debug(
        "Delivery complete: | topic: {}, payload: {}",
        token->get_message()->get_topic().c_str(),
        token->get_message()->get_payload_str().c_str()
    );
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
    spdlog::debug(
        "Subscribing to topic '{}', with clientid '{}'",
        CONNECT_TOPIC,
        client_.get_client_id()
    );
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

forward_callback::forward_callback(
    mqtt::async_client &client,
    mqtt::connect_options &connectOptions,
    std::shared_ptr<db::dbinterface> dbinterface,
    utils::forward_context_t &forwardContext
) :
    client_(client), connectOptions_(connectOptions),
    forwardContext_(forwardContext), db(dbinterface) {}

}// namespace ssphere::mqtt_logic
