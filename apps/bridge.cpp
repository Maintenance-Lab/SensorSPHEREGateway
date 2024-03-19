#include <chrono>
#include <iostream>
#include <thread>

#include "mqtt/client.h"

#include "dbinterface.hpp"
#include "mqtt_logic.hpp"

using namespace std;
using namespace std::chrono;

const std::string DFLT_ADDRESS{"mqtt://localhost:1883"};
const std::string CLIENT_ID{"paho-cpp-data-publish"};

int main() {
    dbinterface_sqlite dbinterface{};
    dbinterface.initDB();

    // Create SYNC client
    mqtt::client client(DFLT_ADDRESS, CLIENT_ID);
    mqtt_logic mqttLogic{&client};

    // Create ASYNC client
    mqtt::async_client asyncClient(DFLT_ADDRESS, CLIENT_ID);
    mqtt_logic_async mqttLogicAsync("admin", "coolrobot", dbinterface, asyncClient);

    mqttLogic.set_options("admin", "coolrobot");
    mqttLogic.set_db(&dbinterface);
    mqttLogic.connect();
    dbinterface.getAllMeasurements();

    mqttLogic.start();
    while (int c = getchar()) {
        if (c == 'l') {
            dbinterface.getAllMeasurements();
        } else if (c == 'q') {
            mqttLogic.stop();
            break;
        }
    }
    std::cout << "EXIT" << std::endl;
    return 0;
}