cmake_minimum_required(VERSION 3.12)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_FLAGS "-Wall")
project(sensorspheregateway VERSION 1)

link_directories(/usr/local/lib64/ /usr/local/lib/ /lib64/)
include_directories(
		include/
		/usr/local/include/
		/usr/local/include/bsoncxx/v_noabi/
		/usr/local/include/mongocxx/v_noabi/
)

enable_testing()

add_subdirectory(external/)

find_package(PahoMqttCpp REQUIRED)

add_subdirectory(apps/)
add_subdirectory(src/)

option(ENABLE_TESTS "Compile unit-tests" OFF)
message(STATUS "Compiling unit-tests: ${ENABLE_TESTS}")
if (${ENABLE_TESTS})
	add_subdirectory(test/)
endif()

include(GNUInstallDirs)

install(
	TARGETS cache forward
	DESTINATION "${CMAKE_INSTALL_BINDIR}"
)
install(FILES systemd/cache.service systemd/forward.service
	DESTINATION "/etc/systemd/system/"
)
install(FILES config/examples/sensorsphere.conf
	DESTINATION "/etc/sensorsphere/"
)

