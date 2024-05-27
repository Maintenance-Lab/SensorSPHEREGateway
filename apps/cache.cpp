#include <chrono>
#include <iostream>
#include <thread>
#include <csignal>

#include "mqtt/client.h"

#include "dbinterface.hpp"
#include "mqtt_logic.hpp"

using namespace std;
using namespace std::chrono;

const std::string DFLT_ADDRESS{"mqtt://localhost:1883"};
const std::string CLIENT_ID{"gateway"};
atomic loop = true;

void sig_handler(int sig) {
    loop = false;
}

int main() {
    std::signal(SIGINT, sig_handler);

    // dbinterface_sqlite dbinterface{};
    mongocxx::instance instance{};
//    mongocxx::client client(mongocxx::uri{});
//    mongocxx::database database1(client.database("sensorspheresensordata"));
    dbinterface_mongodb dbinterface{};
    dbinterface.initDB();

    // Create ASYNC client
    mqtt::async_client asyncClient(DFLT_ADDRESS, CLIENT_ID);
    mqtt::connect_options connOpts;
    connOpts.set_clean_session(true);
    connOpts.set_user_name("admin");
    connOpts.set_password("coolrobot");
    callback callback{asyncClient, connOpts};
    asyncClient.set_callback(callback);
    callback.setDBInterface(&dbinterface);
    //mqtt_logic_async mqttLogicAsync("admin", "coolrobot", &dbinterface, asyncClient);
    try {
        std::cout << "Connecting to the MQTT server..." << std::flush;
        asyncClient.connect(connOpts, nullptr, callback);
    } catch (const mqtt::exception &exc) {
        std::cerr << "\nERROR: Unable to connect to MQTT server: '"
                << DFLT_ADDRESS << "'" << exc << std::endl;
        return 1;
    }
    std::vector<dbentry_t> entries;
    while (loop) {
        int c = getchar();
        switch (c) {
            case 'l':
                dbinterface.getAllMeasurements(entries, true);
                for (auto &entry : entries) {
                    std::printf("top: %.20s... | data: %.20s...\n", entry.topic.c_str(), entry.data.c_str());
                }
                entries.clear();
                break;
            case 'q':
                loop = false;
                break;
            default:
                break;
        }
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    std::cout << "EXIT" << std::endl;
    return 0;
}
