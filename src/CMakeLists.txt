add_library(mqtt_logic STATIC mqtt_logic.cpp)
target_link_libraries(
        mqtt_logic PUBLIC
        paho-mqttpp3
        paho-mqtt3as
        pthread
)
