add_executable(${GATHERER} bridge.cpp)
target_link_libraries(
        ${GATHERER} PUBLIC
        paho-mqttpp3
        paho-mqtt3as
        pthread
        mqtt_logic
        sqlite3
        dbinterface
)

add_executable(gatewaycli gatewaycli.cpp)
target_link_libraries(
        gatewaycli PUBLIC
        paho-mqttpp3
        paho-mqtt3as
        sqlite3
        dbinterface
)