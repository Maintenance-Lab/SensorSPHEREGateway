## MQTT topic structure and data flow

The SensorSPHERE system communicates over MQTT. The **Gateway runs an MQTT broker
(Mosquitto)** on which all messages between the Gateway, the Units and the Portal
are exchanged. Units and the Portal connect to this broker as clients, while the
Gateway itself runs the broker and subscribes/publishes on it.

The topics are grouped into three namespaces:

| Namespace | Participants | Purpose |
|-----------|--------------|---------|
| `data/<MAC>/...` | Unit → Gateway | Measurement data |
| `op/<MAC>/...`   | Unit ↔ Gateway | Unit operations (handshake, heartbeat, start/stop, config validation) |
| `interface/...`  | Gateway ↔ Portal | Portal commands and results |

A full, cross-repository description of the protocol (payload structures and
workflows) can be found in the centralized
[SensorSPHERE communication protocol (V2)](https://github.com/Maintenance-Lab/SensorSPHEREDocs/blob/main/V2_SensorSPHERE_communication_protocol.md).
The Gateway is the single source of truth for the `data/` and `interface/` topics
below; where the centralized documentation disagrees, the code in this repository
wins.

### Data topics (Unit → Gateway)

The Gateway subscribes to these topics in the `cache` service
(`src/mqtt_logic/data_callback.cpp`):

| Topic | Payload | Gateway action |
|-------|---------|----------------|
| `data/<MAC>/msg` | A single measurement as JSON | Stored in MongoDB as one document |
| `data/<MAC>/sendBatch` | `{ "mac": "...", "data": [ ...measurements ] }` | Each measurement stored as a separate document |

The Gateway does not validate the measurement structure; it parses the JSON,
writes it to MongoDB and logs the MAC address.

### Operation topics (Unit ↔ Gateway)

The Gateway subscribes to the following `op/` topics in the `cache` service
(`src/mqtt_logic/operation_callback.cpp`) and responds to them:

| Topic | Direction | Gateway action |
|-------|-----------|----------------|
| `op/<MAC>/handshake/hello` | Unit → Gateway | Registers the unit (new units are added to the unit registry and database) and forwards the payload to the Portal on `interface/handshake/requestStatus`. Updates battery/firmware. |
| `op/<MAC>/heartbeat` | Unit → Gateway | Logs uptime/battery/firmware/IP, updates the unit in the database, and warns when a heartbeat has been missing for more than 25 s. |
| `op/<MAC>/validateConfigurationResult` | Unit → Gateway | Logs the resulting sample rate and forwards the payload to the Portal on `interface/validateConfigurationResult`. |

The Gateway publishes the following `op/` topics to Units:

| Topic | Direction | Trigger |
|-------|-----------|---------|
| `op/<MAC>/handshake/ack` | Gateway → Unit | A `interface/handshake/requestStatusResult` message from the Portal. |
| `op/<MAC>/validateConfiguration` | Gateway → Unit | A `interface/validateConfiguration` message from the Portal. |
| `op/<MAC>/start` | Gateway → Unit | A `interface/startBatch` message from the Portal. |
| `op/<MAC>/stop` | Gateway → Unit | A `interface/stopBatch` message from the Portal. |

### Interface topics (Gateway ↔ Portal)

The Portal communicates with the Gateway through the `interface/` topics. The
Gateway subscribes to the following in the `cache` service:

| Topic | Direction | Gateway action |
|-------|-----------|----------------|
| `interface/handshake/requestStatusResult` | Portal → Gateway | Forwards the payload to the unit on `op/<MAC>/handshake/ack`. |
| `interface/listUnits` | Portal → Gateway | Responds with `interface/listUnitsResult`. |
| `interface/validateConfiguration` | Portal → Gateway | Forwards the payload to the unit on `op/<MAC>/validateConfiguration`. |
| `interface/startBatch` | Portal → Gateway | Sends `op/<MAC>/start` to every unit in the payload's `units` array. |
| `interface/stopBatch` | Portal → Gateway | Sends `op/<MAC>/stop` to every unit in the payload's `units` array. |

The Gateway publishes the following to the Portal:

| Topic | Payload |
|-------|---------|
| `interface/handshake/requestStatus` | Passthrough of the unit's `op/<MAC>/handshake/hello` payload. |
| `interface/listUnitsResult` | `{ "units": [ { "mac": ..., "firmware": ..., "batteryLevel": ..., "lastSeen": <epoch ms> } ] }` |
| `interface/validateConfigurationResult` | Passthrough of the unit's `op/<MAC>/validateConfigurationResult` payload. |

### Forwarding data to a cloud broker

The `forward` service reads unsynced measurement documents from MongoDB and
publishes them on a cloud/remote broker (`bridge.cloud_host`, see
`docs/configuration.md`). Each document is published with QoS 1 on
`bridge/<original-topic>` (e.g. `bridge/data/<MAC>/msg`) and is marked as
`synced` in the database afterwards. The `forward` service only acts as an
uplink; it does not relay Portal commands.