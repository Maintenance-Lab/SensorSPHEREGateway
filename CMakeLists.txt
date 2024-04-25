cmake_minimum_required(VERSION 3.12)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(sensorshpheregateway VERSION 1)

include_directories(include/)

enable_testing()

add_subdirectory(external/)

find_package(PahoMqttCpp REQUIRED)

add_subdirectory(test/)
add_subdirectory(apps/)
add_subdirectory(src/)
