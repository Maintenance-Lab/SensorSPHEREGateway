add_executable(cache cache.cpp)
target_link_libraries(
        cache PUBLIC
        ${PAHO_CPP_LIB}
        pthread
        mqtt_logic
        sqlite3
        dbinterface
		parseconfig
)


add_executable(forward forward.cpp)
target_link_libraries(
        forward PUBLIC
        ${PAHO_CPP_LIB}
        paho-mqttpp3
        paho-mqtt3as
		dbinterface
		parseconfig
)

