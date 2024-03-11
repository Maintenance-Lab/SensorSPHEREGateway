#include <chrono>
#include <iostream>
#include <thread>

#include "mqtt/client.h"

#include "mqtt_logic.hpp"
#include "dbinterface.hpp"

using namespace std;
using namespace std::chrono;

const std::string DFLT_ADDRESS{"mqtt://localhost:1883"};
const std::string CLIENT_ID{"paho-cpp-data-publish"};

int main() {
    dbinterface dbinterface{};
    dbinterface.initDB();
    mqtt::client client(DFLT_ADDRESS, CLIENT_ID);
    mqtt_logic mqttLogic{&client};
    mqttLogic.set_options("admin", "coolrobot");
    mqttLogic.set_db(&dbinterface);
    mqttLogic.connect();
    dbinterface.getAllMeasurements();

    std::jthread thread(&mqtt_logic::handle_messages, std::ref(mqttLogic));
    while (int c = getchar()) {
        if (c == 'l') {
            dbinterface.getAllMeasurements();
        } else if (c == 'q') {
            thread.request_stop();
            thread.join();
        }
    }
    std::cout << "EXIT" << std::endl;
    return 0;
}