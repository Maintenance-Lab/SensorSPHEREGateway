#include "mqtt_logic.hpp"

#include <mqtt/callback.h>

namespace ssphere::mqtt_logic {

class forward_callback : public virtual mqtt::callback,
                         public virtual mqtt::iaction_listener {
    mqtt::async_client &client_;
    mqtt::connect_options &connectOptions_;
    utils::forward_context_t &forwardContext_;
    std::shared_ptr<db::dbinterface> db;
    db::dbentry_t *entry_cursor = nullptr;

    void delivery_complete(mqtt::delivery_token_ptr token) override;

    void message_arrived(mqtt::const_message_ptr token) override;

    void connected(const mqtt::string &cause) override;

    void connection_lost(const std::string &cause) override;

    void on_success(const mqtt::token &asyncActionToken) override;

    void on_failure(const mqtt::token &asyncActionToken) override;

public:
    forward_callback(
        mqtt::async_client &client,
        mqtt::connect_options &connectOptions,
        std::shared_ptr<db::dbinterface> dbinterface,
        utils::forward_context_t &forwardContext
    );

    ~forward_callback() = default;

    void setDbEntry(db::dbentry_t *dbentry) { this->entry_cursor = dbentry; }
};

}// namespace ssphere::mqtt_logic
