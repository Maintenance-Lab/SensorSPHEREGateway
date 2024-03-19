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

add_executable(async_test async_test.cpp)
target_link_libraries(
        async_test PUBLIC
        paho-mqttpp3
        paho-mqtt3as
        mqtt_logic
)