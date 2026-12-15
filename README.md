<a id="readme-top"></a>

<!-- Linkedin not yet implemented.
ISsues and Contributors don't work as it can't find the repo -->
<!-- [![Contributors][contributors-shield]][contributors-url]
[![Open Issues][issues-shield]][issues-url]
[![License][license-shield]][license-url] -->
<!-- [![LinkedIn][linkedin-shield]][linkedin-url] -->

<br />
<div align="center">
  <a>
    <img src="images/icon.png" alt="Logo" width="180" height="180" style="border-radius: 50%" >
  </a>

  <h3 align="center">SensorSPHERE Gateway</h3>

  <p align="center">
    A gateway system that communicates with the SensorSPHEREPortal and SensorSPHEREUnits. 
    <br /><br />
    <a href="https://github.com/Maintenance-Lab/SensorSPHEREGateway/tree/development/docs">View Documentation</a>
    &middot;
    <a href="https://github.com/Maintenance-Lab/SensorSPHEREPortal">Reference SensorSPHERE Portal</a>
    &middot;
    <a href="https://github.com/Maintenance-Lab/SensorSPHEREUnit">Reference SensorSPHERE Unit</a>
  </p>

[![Cpp][Cpp]][Cpp-url] [![MQTT][MQTT]][MQTT-url] [![SQLite][SQLite]][SQLite-url] [![Mongodb][Mongodb]][Mongodb-url][![Bash][Bash]][Bash-url]
</div>

<details>
  <summary>Table of Contents</summary>
  <ul>
    <li><a href="#about-the-gateway">About the Gateway</a></li>
    <li><a href="#getting-started">Getting Started</a></li>
    <ul>
      <li><a href="#installation">Installation</a></li>
      <li><a href="#running-with-docker">Running with Docker</a></li>
      <li><a href="#running-on-the-system">Running on the system</a></li>
      <li><a href="#running-the-software-without-external-network">Running the software without external network</a></li>
    </ul>
    <!-- <li><a href="#getting-familiar">Getting Familiar</a></li>
    <ul>
      <li><a href="#components">Components</a></li>
      <li><a href="#database-structure">Database Structure</a></li>
    </ul> -->
    <li><a href="#technical-documentation">Technical documentation</a></li>
    <li><a href="#future-features">Future Features</a></li>
    <li><a href="#license">License</a></li>
  </ul>
</details>

# About the Gateway
The **SensorSPHERE Gateway** serves as the central management interface within the SensorSPHERE ecosystem. The Gateway is the part of the SensorSPHERE that communicates with the SensorSPHEREUnits. 

It gathers the sensor data from the Units, and caches it locally. When an internet connection is present, the data can be sent to a cloud database. The Gateway communicates with the Units, and tells them to start sending data. This way students can easily gather data for research purposes.

To get a better overview of the complete system and how the SensorSPHERE Gateway fits within that **please refer to our dedicated documentation page:** <a href="https://github.com/Maintenance-Lab/SensorSPHEREDocs"><strong>Explore the docs »</strong></a>

_Note: The current structure and features reflect an ongoing development process, and some components may not yet represent the final implementation._

<p align="right">(<a href="#readme-top">back to top</a>)</p>

# Getting Started
Follow these instructions to set up and run the SensorSPHERE Gateway on your local machine for development and testing purposes.

## Dependencies
The project was tested using a raspberry pi 5 8GB. The build in g++ compiler version 12.2.0 was used. During testing a WiFi adapter was used to host a more stable external network. Any adapter that supports Linux woud probably work, we specifically used [this adapter](https://www.brostrend.com/products/ac5l).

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

## Running with Docker

For easy of use and development, a docker compose deployment was also created.
As a prerequisite, Docker and docker compose need to be installed.
Check the [installation guide](https://docs.docker.com/engine/install/) on the Docker website.
After Docker is installed, start the docker engine.

```bash
sudo systemctl restart docker
```

The MQTT broker does not allow anonymous clients. Every client (Gateway services,
Portal and each Unit) logs in with its own account. Before the first start, create
the accounts once:

```bash
scripts/mqtt_credentials.sh init                 # gateway + portal accounts, writes .env
scripts/mqtt_credentials.sh add-unit <MAC>       # one per Unit, prints its password
```

`init` prints the `MQTT_URI` for the Portal's `.env`. Enter the Unit password in
the Unit's WiFi setup portal. On Windows, run these commands in Git Bash. See
[docs/mqtt-credentials.md](docs/mqtt-credentials.md) for details, revoking a Unit
and native (non-Docker) Mosquitto installs.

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

## Running on the system

Use apt (or another package manager) to install the necessary dependencies.
```bash
sudo apt install -y cmake build-essential gcc g++ make rsync libssl-dev git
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

<!-- ### Installing the project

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
``` -->

## Running the software without external network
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

# Technical documentation

See the [docs](./docs) folder for technical details.


<p align="right">(<a href="#readme-top">back to top</a>)</p>


# Future Features

See the [open issues](https://github.com/Maintenance-Lab/SensorSPHEREGateway/issues) for a full list of proposed features (and known issues).

<p align="right">(<a href="#readme-top">back to top</a>)</p>


# License
This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

<p align="right">(<a href="#readme-top">back to top</a>)</p>


<!-- MARKDOWN LINKS & IMAGES -->
<!-- https://www.markdownguide.org/basic-syntax/#reference-style-links -->
[Cpp]: https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white
[Cpp-url]: https://cplusplus.com
[SQLite]: https://img.shields.io/badge/SQLite-07405E?style=for-the-badge&logo=sqlite&logoColor=white
[SQLite-url]: https://www.sqlite.org/
[MQTT]: https://img.shields.io/badge/MQTT-FF6C37?style=for-the-badge&logo=mqtt&logoColor=white
[MQTT-url]: http://mqtt.org/
[Mongodb]: https://img.shields.io/badge/MongoDB-4EA94B?style=for-the-badge&logo=mongodb&logoColor=white
[Mongodb-url]: https://www.mongodb.com
[Bash]: https://img.shields.io/badge/Shell_Script-121011?style=for-the-badge&logo=gnu-bash&logoColor=white
[Bash-url]: https://en.wikipedia.org/wiki/Bash_(Unix_shell)

[contributors-shield]: https://img.shields.io/github/contributors/Maintenance-Lab/SensorSPHEREGateway.svg?style=for-the-badge
[contributors-url]: https://github.com/Maintenance-Lab/SensorSPHEREGateway/graphs/contributors
[issues-shield]: https://img.shields.io/github/issues/Maintenance-Lab/SensorSPHEREGateway/.svg?style=for-the-badge
[issues-url]: https://github.com/Maintenance-Lab/SensorSPHEREGateway/issues
[license-shield]: https://img.shields.io/badge/License-MIT-yellow.svg?style=for-the-badge
[license-url]: https://github.com/Maintenance-Lab/SensorSPHEREGateway/blob/development/LICENSE




<!-- ## Description
This repository contains the **SensorSPHERE Gateway**, part of the broader **SensorSPHERE Project** — a system that automates data gathering, caching, and synchronization across distributed sensor environments.

The SensorSPHERE is composed of three main components:
* **[SensorSPHERE Units](https://github.com/Maintenance-Lab/SensorSPHEREUnit)** - Physical or virtual devices equipped with sensors that collect environmental or experimental data.
* **[SensorSPHERE Gateway](https://github.com/Maintenance-Lab/SensorSPHEREGateway)** - Manages communication between the Units and the backend, handling data buffering and synchronization.
* **SensorSPHERE Portal** - A web-based interface that allows users to create projects and sessions, configure devices, and remotely start data collection. -->


