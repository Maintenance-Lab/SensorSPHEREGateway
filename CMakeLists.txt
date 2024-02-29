cmake_minimum_required(VERSION 3.12)

project(datashpheregateway)

set(GATHERER "dspheregatherer")

find_package(Threads REQUIRED)
find_package(PahoMqttCpp REQUIRED)

include_directories(include/)

add_subdirectory(apps/)
add_subdirectory(src/)
add_subdirectory(test/)
