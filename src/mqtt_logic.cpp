#include "mqtt_logic.hpp"

#include <iostream>
#include <spdlog/spdlog.h>

using namespace ssphere;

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
    cli_.subscribe(TOPIC, QOS, nullptr, subListener_);
}

void callback::message_arrived(mqtt::const_message_ptr msg) {
    spdlog::debug("Message arrived | topic: '{}' payload: '{}'",
                  msg->get_topic(),
                  msg->to_string());
    if (db != nullptr) {
        db->add_data(msg->get_topic(), msg->to_string());
    } else {
        spdlog::error("No db, not updating db");
    }
}
