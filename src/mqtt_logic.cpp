#include "mqtt_logic.hpp"

#include <iostream>
#include <spdlog/spdlog.h>

using namespace ssphere;

void mqtt_logic::set_options(std::string user_name, std::string password) {
    this->conn_opts = mqtt::connect_options_builder()
                              .user_name(user_name)
                              .password(password)
                              .keep_alive_interval(std::chrono::seconds(20))
                              .automatic_reconnect(std::chrono::seconds(2), std::chrono::seconds(30))
                              .clean_session(false)
                              .finalize();
}

void mqtt_logic::connect() {
    if (cli == nullptr) {
        spdlog::error("No client set, call `set_client()` before calling connect");
        return;
    }
    this->stay_connected = true;
    try {
        std::cout << "Connecting to the MQTT server..." << std::endl;
        mqtt::connect_response rsp = cli->connect(this->conn_opts);
        std::cout << "OK" << std::endl;
        cli->subscribe(TOPICS, QOS);
        if (!rsp.is_session_present()) {
            std::cout << "Subscribing to topics..." << std::endl;
            std::cout << "OK" << std::endl;
        } else {
            std::cout << "Session already present" << std::endl;
        }
    } catch (const mqtt::exception &e) {
        std::cerr << e.what() << std::endl;
    }
}

void mqtt_logic::handle_messages(std::stop_token stoken) {
    std::cout << "Starting mqtt_log::handle_messages" << std::endl;
    while (this->stay_connected) {
        if (stoken.stop_requested()) {
            std::cout << "Stop requested for handle_messages" << std::endl;
            break;
        }

        // auto msg = cli->consume_message();
        mqtt::const_message_ptr msg;

        if (cli->try_consume_message_for(&msg, std::chrono::seconds(1))) {
            if (msg->get_topic() == "ctrl/command" &&
                msg->to_string() == "exit") {
                std::cout << "Exit command received" << std::endl;
                break;
            }

            // Echo all incoming messages on data/#
            std::cout << msg->get_topic() << ": " << msg->to_string() << std::endl;
            dbinterface1->add_data(msg->get_topic(), msg->to_string());
        }
    }
    std::cout << "Stopped mqtt_log::handle_messages" << std::endl;
}

void mqtt_logic::stop() {
    this->stay_connected = false;
    thread.request_stop();
    std::cout << "Bridge disconnectiing from mqtt client" << std::endl;
    cli->disconnect();
    thread.join();
    std::cout << "OK" << std::endl;
}

void mqtt_logic::set_client(mqtt::client *client) {
    this->cli = client;
}

mqtt_logic::mqtt_logic(mqtt::client *client) {
    this->set_client(client);
}

void mqtt_logic::set_db(db::dbinterface *dbinterface) {
    this->dbinterface1 = dbinterface;
}

void mqtt_logic::start() {
    this->thread = std::jthread(&mqtt_logic::handle_messages, this, std::stop_token());
}

mqtt_logic_async::mqtt_logic_async(const std::string &user, const std::string &passwd,
                                   db::dbinterface_sqlite *dbinterface,
                                   mqtt::async_client &cli) : cli(cli),
                                                              dbinterface1(dbinterface) {
    connOpts.set_clean_session(false);
    connOpts.set_user_name(user);
    connOpts.set_password(passwd);
    callback cb(cli, connOpts);
    cli.set_callback(cb);
    try {
        std::cout << "Connecting to the MQTT server..." << std::flush;
        cli.connect(connOpts, nullptr, cb);
    } catch (const mqtt::exception &exc) {
        std::cerr << "\nERROR: Unable to connect to MQTT server: '"
                  << "localhost"
                  << "'" << exc << std::endl;
    }
}

void mqtt_logic_async::start() {
    try {
        std::cout << "Connecting to the MQTT server..." << std::flush;
        //cli.connect(connOpts, nullptr, cb);
    } catch (const mqtt::exception &exc) {
        std::cout << "Could not connect to server: " << exc << std::endl;
    }
}

void action_listener::on_failure(const mqtt::token &asyncActionToken) {
    spdlog::info("{} failure", name_);
}

void action_listener::on_success(const mqtt::token &asyncActionToken) {
    spdlog::info("{} success", name_);
    auto top = asyncActionToken.get_topics();
    if (top && !top->empty())
        spdlog::info("\ttoken topic: '{}'", (*top)[0]);
}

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
    cli_.subscribe(TOPIC, QOS, nullptr, subListener_);
}

void callback::message_arrived(mqtt::const_message_ptr msg) {
    spdlog::debug("Message arrived | topic: '{}' payload: '{}'",
                  msg->get_topic(),
                  msg->to_string());
    if (db != nullptr) {
        db->add_data(msg->get_topic(), msg->to_string());
    } else {
        spdlog::error("No db, not updating db");
    }
}
