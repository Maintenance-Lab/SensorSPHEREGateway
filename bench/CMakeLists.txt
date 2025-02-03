add_executable(bomb bomb.cpp)
target_link_libraries(
        bomb PUBLIC
        paho-mqttpp3
        paho-mqtt3as
        pthread
)