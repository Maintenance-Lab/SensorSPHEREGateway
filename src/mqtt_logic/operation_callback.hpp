#include "mqtt_logic.hpp"
#include <mqtt/callback.h>

namespace ssphere::mqtt_logic {

class operation_callback : public virtual mqtt::callback,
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

    // (Re)connection success on Operation Topic
    void connected(const std::string &cause) override;

    // Re-connection failure
    void on_failure(const mqtt::token &tok) override;

    // (Re)connection success
    // Either this or connected() can be used for callbacks.
    void on_success(const mqtt::token &tok) override {}

    /**
     * @brief Callback function that handles incoming messages on Operation Topic
     *        and published it to the right Portal Topic
     * @param msg
     */
    void message_arrived(mqtt::const_message_ptr msg) override;

public:
    /**
     * @brief Create callback for the Operation MQTT client
     * @param cli MQTT asynchronous client
     * @param connOpts MQTT connect options
     */
    operation_callback(
        mqtt::async_client &cli,
        mqtt::connect_options &connOpts
    ) :
        nretry_(0), cli_(cli), connOpts_(connOpts),
        subListener_("Subscription"),
        dbmanager_(db::dbmanager::get_instance()) {}
};

}// namespace ssphere::mqtt_logic
