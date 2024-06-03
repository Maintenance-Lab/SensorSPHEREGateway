cmake_minimum_required(VERSION 3.12)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(sensorshpheregateway VERSION 1)

include_directories(
		include/
		/usr/local/include/
		/usr/local/include/bsoncxx/v_noabi/
		/usr/local/include/mongocxx/v_noabi/
)

enable_testing()

add_subdirectory(external/)

find_package(PahoMqttCpp REQUIRED)

add_subdirectory(test/)
add_subdirectory(apps/)
add_subdirectory(src/)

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
install(CODE "message(\"-- Running `${CMAKE_CURRENT_SOURCE_DIR}install_project.sh`\")")
install(CODE "execute_process(COMMAND ${CMAKE_CURRENT_SOURCE_DIR}/install_project.sh)")

