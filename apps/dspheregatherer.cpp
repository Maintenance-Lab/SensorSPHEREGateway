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
    std::cout << "DB initted" << std::endl;
    std::cout << "3 Entries added" << std::endl;
    mqtt::client client(DFLT_ADDRESS, CLIENT_ID);
    mqtt_logic mqttLogic{&client};
    mqttLogic.set_options("admin", "coolrobot");
    mqttLogic.set_db(&dbinterface);
    mqttLogic.connect();

    std::thread thread(&mqtt_logic::handle_messages, &mqttLogic);
    thread.join();
    return 0;
}