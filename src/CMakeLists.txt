
# Define all source files
list(
		APPEND sources
		"mqtt_logic/mqtt_logic.cpp"
		"mqtt_logic/data_callback.cpp"
		"mqtt_logic/forward_callback.cpp"
		"mqtt_logic/operation_callback.cpp"
		"dbinterface/dbinterface_sqlite.cpp"
		"dbinterface/dbinterface_mongodb.cpp"
		"dbinterface/dbmanager.cpp"
		"utils.cpp"
		"parseconfig.cpp"
		"unit.cpp"
		"unitmanager.cpp"
)

# Define sensorsphere library
add_library(sensorsphere SHARED
		${sources}
)

# Link all needed libraries
target_link_libraries(
		sensorsphere PUBLIC
		paho-mqttpp3
		paho-mqtt3as
		pthread
		fmt::fmt
		mongocxx
		bsoncxx
		tomlplusplus::tomlplusplus
		nlohmann_json::nlohmann_json
)

