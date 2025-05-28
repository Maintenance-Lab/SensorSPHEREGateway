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
