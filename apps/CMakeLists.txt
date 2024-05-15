add_executable(bridge bridge.cpp)
target_link_libraries(
        bridge PUBLIC
        ${PAHO_CPP_LIB}
        pthread
        mqtt_logic
        sqlite3
        dbinterface
		parseconfig
)

add_executable(gatewaycli gatewaycli.cpp)
target_link_libraries(
        gatewaycli PUBLIC
        paho-mqttpp3
        paho-mqtt3as
        sqlite3
        dbinterface
)

add_executable(async_test async_test.cpp)
target_link_libraries(
        async_test PUBLIC
        ${PAHO_CPP_LIB}
        mqtt_logic
)

add_executable(cloudsync cloudsync.cpp)
target_link_libraries(
        cloudsync PUBLIC
        ${PAHO_CPP_LIB}
        paho-mqttpp3
        paho-mqtt3as
		dbinterface
		parseconfig
)
add_executable(readconfig readconfig.cpp)
target_link_libraries(
	readconfig PUBLIC
	tomlplusplus::tomlplusplus
)

