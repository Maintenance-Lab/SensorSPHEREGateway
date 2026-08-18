# Software architecture

## Overview

The **SensorSPHERE Gateway** is the central hub of the SensorSPHERE ecosystem. It
runs on the gateway device (e.g. a Raspberry Pi 5) and provides the following
services:

* an **MQTT broker** (Mosquitto) to which all Units connect,
* a **MongoDB** database in which all measurement data is stored,
* the **`cache`** service that saves Unit data and relays Portal commands,
* the **`forward`** service that syncs cached data to a cloud broker,
* a **Wi-Fi hotspot** script so Units can connect without an existing network.

```mermaid
flowchart LR
    subgraph Gateway device
        MQTT[Mosquitto broker :1883]
        CACHE[cache service]
        FORWARD[forward service]
        DB[(MongoDB :27017)]
        CACHE <--> MQTT
        CACHE --> DB
        FORWARD --> DB
    end

    UNIT[SensorSPHERE Unit] -->|MQTT| MQTT
    PORTAL[Portal] -->|MQTT| MQTT
    FORWARD -->|MQTT uplink| CLOUD[(Cloud broker)]
    PORTAL --- CLOUD
```

Communication between the three parts of the SensorSPHERE system (Unit, Gateway,
Portal) happens entirely over MQTT; see [MQTT topic structure and data flow](./mqtt.md).

## Components

### Mosquitto broker

Local MQTT broker (port 1883) that all Units and the Portal connect to. In the
Docker deployment it is the `mosquitto` service (`compose.yaml`). All Units
connect to this broker to send data and receive instructions.

### MongoDB

Local database (port 27017) in which the `cache` service stores every received
measurement. See [Database structure](./databases.md). In the Docker deployment
it is the `mongodb` service and its data is persisted in `./db`.

### `cache` service

The main service. It connects to the local broker with two MQTT clients
(`apps/cache.cpp`):

* a **data client** that subscribes to `data/+/msg` and `data/+/sendBatch` and
  writes every measurement to MongoDB,
* an **operation client** that handles `op/` and `interface/` topics: it
  registers Units (handshake), tracks their status (heartbeat), relays Portal
  commands to the Units, and answers Portal requests.

The `cache` service is the only component that talks to both the Units and the
Portal, which makes the Gateway the bridge between the two.

### `forward` service

Optional cloud-sync service (`apps/forward.cpp`). It periodically reads
unsynced measurements from MongoDB and publishes them (QoS 1) on the
`bridge/...` topics of a remote broker configured with `bridge.cloud_host`. It
monitors its connection to the cloud broker via `$SYS/broker/connection/#` and
stops forwarding while offline. The `forward` service is optional; the base
functionality of the Gateway works without it.

### Hotspot

The `scripts/hotspot.sh` script turns the gateway device into a Wi-Fi hotspot so
Units can connect even when no external network is present. In the Docker/systemd
deployment it can be started automatically on boot.

## Deployment

The preferred deployment is via Docker Compose (`compose.yaml`), which starts
`mosquitto`, `mongodb`, `cache` and (with the `forward` profile) `forward`. The
project can also be installed directly on the system (see the README), in which
case `cache`, `forward` and the hotspot are managed by the provided systemd units
(`systemd/`).

## Configuration

All services read the TOML configuration file passed on the command line (see
`docs/configuration.md`).