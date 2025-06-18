#include "data_callback.hpp"

#include "mqtt_logic.hpp"

namespace ssphere::mqtt_logic {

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
    cli_.subscribe(DATA_SINGLE_TOPIC, QOS, nullptr, subListener_);
    cli_.subscribe(DATA_BATCH_TOPIC, QOS, nullptr, subListener_);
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

    std::string topic = msg->get_topic();
    std::vector<std::string> sub_topics = utils::split(topic, '/');

    // Check if message is a batch message
    // example topic: data/<mac>/sendBatch
    std::string &data_type = sub_topics[2];
    if (strcmp(data_type.c_str(), "sendBatch") == 0) {
        // data is sent on data/<mac>/sendBatch

        // Check if batch key exists
        if (bool res = message.contains(batch_key); res == false) {
            spdlog::error(
                "message is sent on {}, but does not contain \"batch\" key",
                topic
            );
            return;
        }
        if (bool res = message[batch_key].is_array(); res == false) {
            spdlog::error(
                "message contains \"batch\" key, but it is not an array"
            );
            return;
        }
        spdlog::debug("batch: {}", message.dump());
        dbmanager_->add_batch_data(msg->get_topic(), message);

    } else if (strcmp(data_type.c_str(), "msg") == 0) {
        // data is sent on data/<mac>/msg

        // data contains data key
        if (int res = message.contains("data"); res == true) {
            spdlog::debug("single msg: {}", message.dump());
            dbmanager_->add_data(msg->get_topic(), msg->to_string());
        }
    } else {
        spdlog::error(
            "data is not being sent on the correct topic",
            message.dump()
        );
    }
}

}// namespace ssphere::mqtt_logic
