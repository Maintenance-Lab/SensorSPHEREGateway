cmake_minimum_required(VERSION 3.12)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_FLAGS "-Wall")
project(sensorspheregateway VERSION 0.2.1)

link_directories(/usr/local/lib64/ /usr/local/lib/ /lib64/)
link_directories(
	"${CMAKE_BINARY_DIR}/external/paho.mqtt.cpp/src/"
	"${CMAKE_BINARY_DIR}/external/paho.mqtt.cpp/externals/paho-mqtt-c/src"
)

include_directories(
		src/
		/usr/local/include/
		/usr/local/include/bsoncxx/v_noabi/
		/usr/local/include/mongocxx/v_noabi/
		external/spdlog/include/
)

find_package(Git)
include("cmake/git-utils.cmake")
git_get_submodules()
git_get_branch(GIT_BRANCH)
# https://riptutorial.com/cmake/example/32603/using-cmake-to-define-the-version-number-for-cplusplus-usage
# https://cmake.org/cmake/help/v3.12/command/configure_file.html#command:configure_file
configure_file("config.h.in" "config.h")
message(STATUS "CMAKE_CURRENT_BINARY_DIR: ${CMAKE_CURRENT_BINARY_DIR}")
include_directories(BEFORE "${CMAKE_CURRENT_BINARY_DIR}")

enable_testing()

add_subdirectory(external/)

add_subdirectory(src/)
add_subdirectory(apps/)

option(ENABLE_TESTS "Compile unit-tests" OFF)
message(STATUS "Compiling unit-tests: ${ENABLE_TESTS}")
if (${ENABLE_TESTS})
	add_subdirectory(test/)
endif()

option(ENABLE_BENCHMARKS "Compile benchmarks" ON)
message(STATUS "Compiling benchmarks: ${ENABLE_BENCHMARKS}")
if (${ENABLE_BENCHMARKS})
	add_subdirectory(bench/)
endif()

message(STATUS "CMAKE_BINARY_DIR: ${CMAKE_BINARY_DIR}")

include(GNUInstallDirs)

install(
	TARGETS cache forward
	DESTINATION "${CMAKE_INSTALL_BINDIR}"
)

install(
		TARGETS sensorsphere
		DESTINATION "${CMAKE_INSTALL_LIBDIR}"
)

install(FILES systemd/cache.service systemd/forward.service systemd/hotspot.service
	DESTINATION "/etc/systemd/system/"
)
install(FILES config/examples/sensorsphere.conf
	DESTINATION "/etc/sensorsphere/"
)
install(FILES scripts/hotspot.sh
	DESTINATION "/etc/sensorsphere/"
	PERMISSIONS OWNER_EXECUTE GROUP_EXECUTE OWNER_READ GROUP_READ
)
