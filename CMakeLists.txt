cmake_minimum_required(VERSION 3.12)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(sensorshpheregateway VERSION 1)

set(GATHERER "dspheregatherer")

find_package(Threads REQUIRED)

include_directories(include/)


enable_testing()
include(FetchContent)

FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        release-1.11.0
)

FetchContent_Declare(
        pahomqttcpp
        GIT_REPOSITORY      https://github.com/eclipse/paho.mqtt.cpp.git
        GIT_TAG       v1.3.x
)

FetchContent_MakeAvailable(googletest)
FetchContent_GetProperties(pahomqttcpp)
if(NOT pahomqttcpp_POPULATED)
    # Fetch the content using previously declared details
    FetchContent_Populate(pahomqttcpp)

    # Set custom variables, policies, etc.
    message(STATUS "PAHO C++ BUILD DIR: ${pahomqttcpp_BINARY_DIR}")
    message(STATUS "PAHO C++ SRC DIR: ${pahomqttcpp_BINARY_DIR}")

    set(PahoMqttCpp_DIR "${pahomqttcpp_BINARY_DIR}/cmake/")
    set(PahoMqttCpp_DIR "${PROJECT_SOURCE_DIR}/build/_deps/pa")

    # Bring the populated content into the build
    add_subdirectory(${pahomqttcpp_SOURCE_DIR} ${pahomqttcpp_BINARY_DIR})
endif()

set(PAHO_WITH_MQTT_C ON)

find_package(PahoMqttCpp REQUIRED)

add_subdirectory(test/)
add_subdirectory(apps/)
add_subdirectory(src/)