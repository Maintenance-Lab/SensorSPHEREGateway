# SensorSPHEREGateway

The SensorSPHEREGateway is part of the SensorSPHERE project.
The SensorSPHERE is a project that automates data gathering, caching an synchronisation.  
The SensorSPHERE consists of 3 main parts:
* [SensorSPHERE Units](https://github.com/Maintenance-Lab/SensorSPHEREUnit)
* SensorSPHERE Gateway
* [SensorSPHERE Portal](https://github.com/Maintenance-Lab/SensorSPHEREPortal)

The Gateway is the part of the SensorSPHERE that communicates with the SensorSPHEREUnits. 
It gathers the sensor data from the Units, and caches it locally.
When an internet connection is present, the data can be sent to a cloud database.
The Gateway communicates with the Units, and tells them to start sending data.
This way students can easily gather data for research purposes.

## Installation

A few steps need to be taken to install all the dependencies, and install the project.
The application is built to run on an ubuntu system, so the installation guide is written based on the assumption it will.

To get the source code:

```bash
git clone git@github.com:Maintenance-Lab/SensorSPHEREGateway.git ~/sensorspheregateway --recursive
cd ~/sensorspheregateway
```

If you already cloned the repository without `--recursive`, you need to initialize the submodules separately.
```bash
git submodule update --init --recursive
```

### Running with Docker

For easy of use and development, a docker compose deployment was also created.
As a prerequisite, Docker and docker compose need to be installed.
Check the [installation guide](https://docs.docker.com/engine/install/) on the Docker website.
After Docker is installed, start the docker engine.

```bash
sudo systemctl restart docker
```

To build and start the project:

```bash
docker compose build
docker compose up -d
```

To view the logs:

```bash
docker compose logs -f
```

One-liner:

```bash
docker compose up --build -d && docker compose logs -f
```

To stop:

```bash
docker compose down
```

### Running on the system

Use apt (or another package manager) to install the necessary dependencies.
```bash
sudo apt install -y cmake build-essential gcc g++ make rsync libssl-dev git libsqlite3-0 libsqlite3-dev
```

For convenience, an install script exists.
It automatically downloads, compiles and installs the needed libraries to the system.
To use:
```bash
sudo ./scripts/install_deps.sh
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

The Gateway also uses MongoDB as the database for storing the data:

```bash
wget -qO - https://www.mongodb.org/static/pgp/server-4.4.asc | gpg --dearmor | sudo tee /etc/apt/trusted.gpg.d/mongodb.gpg
echo "deb [ arch=amd64,arm64 ] https://repo.mongodb.org/apt/ubuntu focal/mongodb-org/4.4 multiverse" | sudo tee /etc/apt/sources.list.d/mongodb-org-4.4.list
sudo apt-get update
sudo apt-get install -y mongodb-org
```

### Installing the project

To install and compile the project, run the following commands on the target machine:
```bash
git clone git@github.com:Maintenance-Lab/SensorSPHEREGateway.git ~/sensorspheregateway
cd ~/sensorspheregateway
cmake -S . -B build
cmake --build build -j
sudo cmake --build build --target install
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

### Running the software without external network

The Sensorsphere Gateway can be made to run without an existing network.
This means it can also be used by hosting a hostpot on the device the gateway is run on.
To initialize the network, a [bash script](./scripts/hotspot.sh) exists.
This script can be used regardless of the way the gateway software is run,
meaning it can be used both with docker compose, and without.

To run the script:

```bash 
chmod +x srcipts/hotspot.sh
sudo ./scripts/hotspot.sh
```

### Technical documentation

See the [docs](./docs) folder for technical details.
