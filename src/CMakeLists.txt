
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
		fmt::fmt
		mongocxx
		bsoncxx
		tomlplusplus::tomlplusplus
)

# https://riptutorial.com/cmake/example/32603/using-cmake-to-define-the-version-number-for-cplusplus-usage
# https://cmake.org/cmake/help/v3.12/command/configure_file.html#command:configure_file
configure_file(config.in.h config.h)
include_directories(${CMAKE_CURRENT_BINARY_DIR})

