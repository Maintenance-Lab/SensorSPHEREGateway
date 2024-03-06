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
sudo apt install cmake build-essential gcc g++ make rsync libssl-dev git
```

The project is built on top of the Paho MQTT C++ library.
To install it, the Paho MQTT C library is needed.
For further reference, check the [Paho MQTT C++ Github page](https://github.com/eclipse/paho.mqtt.cpp/tree/master).

```bash
git clone https://github.com/eclipse/paho.mqtt.c.git
cd paho.mqtt.c
git checkout v1.3.13

cmake -Bbuild -H. -DPAHO_ENABLE_TESTING=OFF -DPAHO_BUILD_STATIC=ON -DPAHO_WITH_SSL=ON -DPAHO_HIGH_PERFORMANCE=ON
sudo cmake --build build/ --target install
sudo ldconfig
```

After installing the C library, the C++ library can be installed

```bash
git clone https://github.com/eclipse/paho.mqtt.cpp
cd paho.mqtt.cpp

cmake -Bbuild -H. -DPAHO_BUILD_STATIC=ON -DPAHO_BUILD_DOCUMENTATION=ON -DPAHO_BUILD_SAMPLES=ON
sudo cmake --build build/ --target install
sudo ldconfig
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

To install and compile the project, run the following commands:
```bash
git clone git@github.com:Maintenance-Lab/SensorSPHEREGateway.git
cd SensorSPHEREGateway
cmake -S . -B build
cmake --build build
```
