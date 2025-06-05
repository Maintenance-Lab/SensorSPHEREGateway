#ifndef DATA_CALLBACK_HPP
#define DATA_CALLBACK_HPP

#include "mqtt_logic.hpp"

#include <mqtt/callback.h>
#include <spdlog/spdlog.h>

namespace ssphere::mqtt_logic {

/**
 * MQTT callback class for the mqtt callbackes used in `cache` app
 */
class callback : public virtual mqtt::callback,
                 public virtual mqtt::iaction_listener {
    // Counter for the number of connection retries
    int nretry_;
    // The MQTT client
    mqtt::async_client &cli_;
    // Options to use if we need to reconnect
    mqtt::connect_options &connOpts_;
    // An action listener to display the result of actions.
    action_listener subListener_;
    db::dbmanager *dbmanager_;

    void reconnect();

    // Re-connection failure
    void on_failure(const mqtt::token &tok) override;

    // (Re)connection success
    // Either this or connected() can be used for callbacks.
    void on_success(const mqtt::token &tok) override {}

    // (Re)connection success
    void connected(const std::string &cause) override;

    /**
     * @brief Callback function that handles incoming messages and writing it to the database
     * @param msg
     */
    void message_arrived(mqtt::const_message_ptr msg) override;

public:
    /**
     * @brief Create callback for the MQTT client
     * @param cli MQTT asynchronous client
     * @param connOpts MQTT connect options
     */
    callback(mqtt::async_client &cli, mqtt::connect_options &connOpts) :
        nretry_(0), cli_(cli), connOpts_(connOpts),
        subListener_("Subscription"),
        dbmanager_(db::dbmanager::get_instance()) {}
};// namespace ssphere::mqtt

}// namespace ssphere::mqtt_logic

#endif// DATA_CALLBACK_HPP
