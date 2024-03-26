add_executable(${GATHERER} bridge.cpp)
target_link_libraries(
        ${GATHERER} PUBLIC
        ${PAHO_CPP_LIB}
        pthread
        mqtt_logic
        sqlite3
        dbinterface
)

#add_executable(async_test async_test.cpp)
#target_link_libraries(
#        async_test PUBLIC
#        paho-mqttpp3
#        paho-mqtt3as
#        mqtt_logic
#)