#include <chrono>
#include <iostream>
#include <thread>

#include "mqtt/client.h"

#include "mqtt_logic.hpp"

using namespace std;
using namespace std::chrono;

const std::string DFLT_ADDRESS{"mqtt://localhost:1883"};
const std::string CLIENT_ID{"paho-cpp-data-publish"};

int main() {
    mqtt::client client(DFLT_ADDRESS, CLIENT_ID);
    mqtt_logic mqttLogic{&client};
    mqttLogic.set_options("admin", "coolrobot");
    mqttLogic.connect();
//    mqttLogic.start();
    std::thread thread(&mqtt_logic::handle_messages, &mqttLogic);
    thread.join();
    return 0;
}