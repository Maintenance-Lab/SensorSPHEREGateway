
include(FetchContent)

add_subdirectory(googletest)
add_subdirectory(fmt)
add_subdirectory(tomlplusplus)

set(CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/paho.mqtt.cpp/cmake")

set(PAHO_BUILD_STATIC TRUE)
set(PAHO_BUILD_SHARED FALSE)
set(PAHO_WITH_SSL TRUE)
set(PAHO_ENABLE_TESTING FALSE)
set(PAHO_MQTT_C_LIBRARIES "${PROJECT_SOURCE_DIR}/build/paho.mqtt.c/src")
set(PAHO_MQTT_C_INCLUDE_DIRS "${PROJECT_SOURCE_DIR}/paho.mqtt.c/src")

include_directories("paho.mqtt.c/src" "paho.mqtt.cpp/src")

link_directories(   "${PROJECT_SOURCE_DIR}/build/paho.mqtt.cpp/src"
                    "${PROJECT_SOURCE_DIR}/build/paho.mqtt.c/src"
                    "${PROJECT_SOURCE_DIR}/build/paho.mqtt.c/src/CMakeFiles/*"
                    "${PROJECT_SOURCE_DIR}/build/paho.mqtt.cpp/src/CMakeFiles/*")


add_subdirectory(paho.mqtt.c)
add_subdirectory(paho.mqtt.cpp)
