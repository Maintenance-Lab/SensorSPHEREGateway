add_executable(${GATHERER} dspheregatherer.cpp)
target_link_libraries(
        ${GATHERER} PUBLIC
        paho-mqttpp3
        paho-mqtt3as
        pthread
        mqtt_logic
        sqlite3
        dbinterface
)