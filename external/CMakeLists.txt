
include(FetchContent)

add_subdirectory(googletest)
add_subdirectory(fmt)
add_subdirectory(tomlplusplus)

# add_subdirectory(paho.mqtt.c)

list(APPEND CMAKE_MODULE_PATH "paho.mqtt.cpp/cmake")

set(PAHO_WITH_MQTT_C ON CACHE BOOL "Build Paho C from the internal GIT submodule." FORCE)

set(PAHO_BUILD_STATIC ON CACHE BOOL "Build paho statically" FORCE)
set(PAHO_BUILD_SHARED OFF CACHE BOOL "Build paho dynamically" FORCE)
set(PAHO_WITH_SSL OFF CACHE BOOL "Build paho with SSL" FORCE)

add_subdirectory(paho.mqtt.cpp)

