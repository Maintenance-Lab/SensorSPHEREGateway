#!/usr/bin/env bash

if [ `id -u` -ne 0 ]; then
    echo "run this script with sudo"
    exit 1
fi

mkdir -p external/libs
pushd external/libs || exit

# Install paho.mqtt.cpp mqtt library
# git clone https://github.com/eclipse/paho.mqtt.cpp
# pushd paho.mqtt.cpp || echo "Could not enter ~/paho.mqtt.cpp"
# git checkout v1.3.x
# git submodule update --init --recursive
# cmake -Bbuild -H. -DPAHO_BUILD_STATIC=ON -DPAHO_WITH_MQTT_C=ON
# cmake --build build/ --target install -j3
# ldconfig
# popd || exit

# Install mongodb C++ driver
git clone https://github.com/mongodb/mongo-cxx-driver.git
pushd mongo-cxx-driver || echo "Could not enter ~/mongo-cxx-driver"
git checkout releases/v3.10
mkdir -p build
cmake -S. -B build  -DCMAKE_BUILD_TYPE=Release -DMONGOCXX_OVERRIDE_DEFAULT_INSTALL_PREFIX=OFF -DCMAKE_CXX_STANDARD=17 -DENABLE_TESTS=OFF
cmake --build build -j3
cmake --build build --target install
ldconfig
popd || exit

# Install spdlog logging library
git clone https://github.com/gabime/spdlog.git
pushd spdlog || echo "Could not enter ~/spdlog"
cmake -S . -B build
cmake --build build -j3
cmake --build build --target install
ldconfig
popd || exit

popd || exit

