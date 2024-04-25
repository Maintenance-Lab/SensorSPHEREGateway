add_library(mqtt_logic STATIC mqtt_logic.cpp)
target_link_libraries(
        mqtt_logic PUBLIC
        paho-mqttpp3
        paho-mqtt3as
        pthread
)

add_library(
        dbinterface STATIC
        dbinterface_sqlite.cpp
        dbinterface_mongodb.cpp
)
target_link_libraries(
        dbinterface PUBLIC
        sqlite3
        fmt::fmt
        utils
		mongocxx
		bsoncxx
)
add_library(utils STATIC utils.cpp)
add_library(parseconfig STATIC parseconfig.cpp)
target_link_libraries(
		parseconfig PUBLIC
		tomlplusplus::tomlplusplus
)
