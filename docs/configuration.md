## Configuration file format

The Gateway is configured with a file in the [TOML](https://toml.io/en/) format.
An example can be found at [`config/examples/sensorsphere.conf`](../config/examples/sensorsphere.conf),
and the Docker deployment uses [`config/docker/sensorsphere.conf`](../config/docker/sensorsphere.conf).

The file path is passed to the `cache` and `forward` binaries as their single
command-line argument, for example:

```bash
./build/apps/cache ./config/docker/sensorsphere.conf
```

The configuration is parsed by the `config` class (see
[`src/parseconfig.hpp`](../src/parseconfig.hpp) and
[`src/parseconfig.cpp`](../src/parseconfig.cpp)), using the
[toml++ library](https://marzer.github.io/tomlplusplus/).

### Options

| Key | Type | Default | Used by | Description |
|-----|------|---------|---------|-------------|
| `database` | string | `"mongodb"` | cache, forward | Database backend. `"mongodb"` or `"sqlite"`. Note: SQLite is not supported at runtime anymore and both services exit with an error when selected. |
| `database.mongodb.uri` | string | `"localhost"` | cache, forward | MongoDB connection string, e.g. `"mongodb://localhost:27017/"`. |
| `mqtt.mosquitto_host` | string | `"localhost"` | cache | URI of the local Mosquitto broker, e.g. `"mqtt://mosquitto:1883/"`. |
| `bridge.cloud_host` | string | `""` | forward | Host of the cloud/remote broker to which the `forward` service publishes data, e.g. `"test.mosquitto.org"`. Empty means no forwarding. |
| `cloudsync.sync_interval_seconds` | integer | `1` | forward | Interval in seconds at which the database is checked for new (unsynced) data. |
| `cloudsync.batch_size` | integer | `1000` | forward | How many measurements are read from the database per sync. |

### Example

```toml
[bridge]
cloud_host = "test.mosquitto.org"
database = "mongodb"

[mqtt]
mosquitto_host = "mqtt://mosquitto:1883/"

[cloudsync]
sync_interval_seconds = 5
batch_size = 1000

[database.mongodb]
uri = "mongodb://localhost:27017/"
```