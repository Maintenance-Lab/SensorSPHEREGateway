add_executable(${GATHERER} bridge.cpp)
target_link_libraries(
        ${GATHERER} PUBLIC
        ${PAHO_CPP_LIB}
        pthread
        mqtt_logic
        sqlite3
        dbinterface
)

add_executable(async_test async_test.cpp)
target_link_libraries(
        async_test PUBLIC
        ${PAHO_CPP_LIB}
        mqtt_logic
)