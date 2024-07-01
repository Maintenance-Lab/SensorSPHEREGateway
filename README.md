# SensorSPHEREGateway

The SensorSPHEREGateway is part of the SensorSPHERE project.

It is the part of the SensorSPHERE that communicates with the SensorSPHEREUnits. 
It gathers the sensor data from the Units, and stores it locally.
When an internet connection is present, the data can be sent to a cloud database.
The Gateway communicates with the Units, and tells them to start sending data.
This way students can easily gather data for research purposes.

## Installation

A few steps need to be taken to install all the dependencies, and install the project.
The application is built to run on an ubuntu system, so the installation guide is written based on the assumption it will.

### Installing dependencies

Use apt (or another package manager) to install the necessary dependencies.
```bash
sudo apt install -y cmake build-essential gcc g++ make rsync libssl-dev git libsqlite3-0 libsqlite3-dev
```

For convenience, an install script exists.
It automatically downloads, compiles and installs the needed libraries to the system.
To use:
```bash
sudo ./install_deps.sh
```

To do it manually, take the following steps:

The project is built on top of the Paho MQTT C++ library.
To install it, the Paho MQTT C library is needed.
For further reference, check the [Paho MQTT C++ Github page](https://github.com/eclipse/paho.mqtt.cpp/tree/master).

After installing the C library, the C++ library can be installed

```bash
git clone https://github.com/eclipse/paho.mqtt.cpp
cd paho.mqtt.cpp
git checkout v1.3.x
git submodule update --init --recursive
cmake -Bbuild -H. -DPAHO_BUILD_STATIC=ON -DPAHO_WITH_MQTT_C=ON
sudo cmake --build build/ --target install
sudo ldconfig
```

When using the mongodb database, the mongocxx driver should be installed:
```bash
git clone https://github.com/mongodb/mongo-cxx-driver.git && cd mongo-cxx-driver
git checkout releases/v3.10
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release -DMONGOCXX_OVERRIDE_DEFAULT_INSTALL_PREFIX=OFF -DCMAKE_CXX_STANDARD=17 -DENABLE_TESTS=OFF
cmake --build . -j3
sudo cmake --build . --target install
```

The project uses the spdlog library for logging:
```bash 
git clone https://github.com/gabime/spdlog.git
cd spdlog && mkdir build && cd build
cmake .. && make -j && sudo make install
```

The device the app runs on should also run the Mosquitto MQTT broker.
For installing it on a ubuntu system, run the following commands:

```bash
sudo apt-add-repository ppa:mosquitto-dev/mosquitto-ppa
sudo apt-get update
sudo apt install mosquitto

# optional
sudo apt install mosquitto-clients
```

### Installing the project

To install and compile the project, run the following commands on the target machine:
```bash
git clone git@github.com:Maintenance-Lab/SensorSPHEREGateway.git ~/sensorspheregateway
cd sensorspheregateway
cmake -S . -B build
cmake --build build -j
sudo ./install_project.sh
sudo systemctl enable cache.service
sudo systemctl enable forward.service
```

To build the project with unit-tests:
```bash
cmake -S . -B build -DENABLE_TESTS=ON
```

To check if the project ran correctly:
``` bash
sudo systemctl status cache
sudo systemctl status forward
```

To check the output logs:
```bash
journalctl -u cache -f
journalctl -u forward -f
```

### Technical documentation

See the [docs](./docs) folder for technical details.
