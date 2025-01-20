
# Define all source files
list(
		APPEND sources
		"mqtt_logic.cpp"
		"dbinterface_sqlite.cpp"
		"dbinterface_mongodb.cpp"
		"utils.cpp"
		"parseconfig.cpp"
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
		sqlite3
		fmt::fmt
		mongocxx
		bsoncxx
		tomlplusplus::tomlplusplus
)
