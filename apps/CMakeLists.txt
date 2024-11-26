add_executable(cache cache.cpp)
target_link_libraries(
        cache PUBLIC
        pthread
        mqtt_logic
        sqlite3
        dbinterface
		parseconfig

)


add_executable(forward forward.cpp)
target_link_libraries(
        forward PUBLIC
		dbinterface
		parseconfig
		mqtt_logic
        paho-mqttpp3
        paho-mqtt3a
)

