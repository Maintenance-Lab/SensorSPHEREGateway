#include <cctype>
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <thread>

#include "mqtt/client.h"

using namespace std;
using namespace std::chrono;

const std::string DFLT_ADDRESS{"mqtt://localhost:1883"};
const std::string CLIENT_ID{"paho-cpp-data-publish"};

int main() {
    std::cout << "Hello, DSphereGatherer!" << std::endl;
    mqtt::client cli(DFLT_ADDRESS, CLIENT_ID);

    auto connOpts = mqtt::connect_options_builder()
                        .user_name("admin")
                        .password("coolrobot")
                        .keep_alive_interval(seconds(20))
                        .automatic_reconnect(seconds(2), seconds(30))
                        .clean_session(false)
                        .finalize();

    mqtt::client::update_connection_handler cb =
        [](mqtt::connect_data& connData) {
            connData.set_user_name("admin");
            connData.set_password("coolrobot");

            return true;
        };

    cli.set_update_connection_handler(cb);

    const vector<string> TOPICS{"data/#", "command"};
    const vector<int> QOS{0, 1};

    try {
        cout << "Connecting to the MQTT server..." << flush;
        mqtt::connect_response rsp = cli.connect(connOpts);
        cout << "OK" << endl;
        if (!rsp.is_session_present()) {
            cout << "Subscribing to topics..." << flush;
            cli.subscribe(TOPICS, QOS);
            cout << "OK" << endl;
        } else {
            cout << "Session already present" << endl;
        }

        while (true) {
            auto msg = cli.consume_message();
            if (msg) {
                if (msg->get_topic() == "command" &&
                    msg->to_string() == "exit") {
                    cout << "Exit command received" << endl;
                    break;
                }

                // Echo all incoming messages on data/#
                cout << msg->get_topic() << ": " << msg->to_string() << endl;
            }
        }

        cout << "Bridge disconnectiing from mqtt client" << endl;
        cli.disconnect();
        cout << "OK" << endl;

    } catch (const mqtt::exception& e) {
        std::cerr << e.what() << endl;
        return 1;
    }

    return 0;
}