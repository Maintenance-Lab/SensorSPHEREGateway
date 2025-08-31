#!/usr/bin/env bash

if [ `id -u` -ne 0 ]; then
    echo "run this script with sudo"
    exit 1
fi

mkdir -p external/libs
pushd external || exit

# Install paho.mqtt.cpp mqtt library
pushd paho.mqtt.cpp || echo "Could not enter ~/paho.mqtt.cpp"
# git checkout v1.3.x
# git submodule update --init --recursive
cmake -Bbuild -H. -DPAHO_BUILD_STATIC=ON -DPAHO_WITH_MQTT_C=ON || echo "PAHO.MQTT.CPP BUILD FAILED" || exit 1
cmake --build build/ --target install -j || echo "COULD NOT INSTALL PAHO.MQTT.CPP " || exit 1
ldconfig
popd || exit

# Install mongodb C++ driver
pushd mongo-cxx-driver || echo "Could not enter ~/mongo-cxx-driver"
# git checkout releases/v3.10
mkdir -p build
# BUILD_VERSION needs to be set if the dir is not a git repo (like when it is a submodule) to r.3.x.x or something
cmake -S. -B build  -DCMAKE_BUILD_TYPE=Release -DMONGOCXX_OVERRIDE_DEFAULT_INSTALL_PREFIX=OFF -DCMAKE_CXX_STANDARD=17 -DENABLE_TESTS=OFF -DBUILD_VERSION=r3.10.0 || exit 1
cmake --build build -j || exit 1
cmake --build build --target install || exit 1
ldconfig
popd || exit

# Install spdlog logging library
# git clone https://github.com/gabime/spdlog.git
# pushd spdlog || echo "Could not enter ~/spdlog"
# cmake -S . -B build
# cmake --build build -j
# cmake --build build --target install
# ldconfig
# popd || exit

popd || exit

