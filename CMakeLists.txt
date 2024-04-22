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
include(FetchContent)

FetchContent_Declare(
	googletest
	GIT_REPOSITORY https://github.com/google/googletest.git
	GIT_TAG        release-1.11.0
)

FetchContent_Declare(
	fmt
	GIT_REPOSITORY https://github.com/fmtlib/fmt.git
	GIT_TAG master
)

FetchContent_Declare(
	tomlplusplus
	GIT_REPOSITORY https://github.com/marzer/tomlplusplus.git
	GIT_TAG        v3.4.0
)

FetchContent_MakeAvailable(googletest fmt tomlplusplus)

find_package(PahoMqttCpp REQUIRED)

add_subdirectory(test/)
add_subdirectory(apps/)
add_subdirectory(src/)
