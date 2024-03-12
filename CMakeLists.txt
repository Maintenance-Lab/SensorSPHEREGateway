cmake_minimum_required(VERSION 3.12)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(sensorshpheregateway)

set(GATHERER "dspheregatherer")

find_package(Threads REQUIRED)
find_package(PahoMqttCpp REQUIRED)

include_directories(include/)

add_subdirectory(apps/)
add_subdirectory(src/)

enable_testing()
include(FetchContent)

FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        release-1.11.0
)

FetchContent_MakeAvailable(googletest)

add_subdirectory(test/)
