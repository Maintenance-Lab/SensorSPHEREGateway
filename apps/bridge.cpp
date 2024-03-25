#include <chrono>
#include <iostream>
#include <thread>

#include "mqtt/client.h"

#include "dbinterface.hpp"
#include "mqtt_logic.hpp"

using namespace std;
using namespace std::chrono;

const std::string DFLT_ADDRESS{"mqtt://localhost:1883"};
const std::string CLIENT_ID{"admin"};

int main() {
    dbinterface_sqlite dbinterface{};
    dbinterface.initDB();

    // Create ASYNC client
    mqtt::async_client asyncClient(DFLT_ADDRESS, CLIENT_ID);
    mqtt_logic_async mqttLogicAsync("admin", "coolrobot", dbinterface, asyncClient);

    while (int c = getchar()) {
        if (c == 'l') {
            dbinterface.getAllMeasurements();
        } else if (c == 'q') {
            break;
        }
    }
    std::cout << "EXIT" << std::endl;
    return 0;
}