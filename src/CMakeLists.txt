
# Define all source files
list(
		APPEND sources
		"mqtt_logic.cpp"
		"dbinterface_sqlite.cpp"
		"dbinterface_mongodb.cpp"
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

