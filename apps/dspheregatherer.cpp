#include <chrono>
#include <iostream>
#include <thread>

#include "mqtt/client.h"
#include "sqlite3.h"

#include "mqtt_logic.hpp"

using namespace std;
using namespace std::chrono;

const std::string DFLT_ADDRESS{"mqtt://localhost:1883"};
const std::string CLIENT_ID{"paho-cpp-data-publish"};

int main() {
    sqlite3 *sqlitedb;
    if (sqlite3_open("cache.db", &sqlitedb) != 0) {
        cerr << "Opening database failed" << endl;
        return 1;
    } else {
        cout << "DB opened" << endl;
    }
    mqtt::client client(DFLT_ADDRESS, CLIENT_ID);
    mqtt_logic mqttLogic{&client};
    mqttLogic.set_options("admin", "coolrobot");
    mqttLogic.connect();

    std::thread thread(&mqtt_logic::handle_messages, &mqttLogic);
    thread.join();
    return 0;
}