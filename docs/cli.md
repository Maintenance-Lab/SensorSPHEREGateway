# Gateway CLI tools

This repository provides a few helper tools for development, testing and
troubleshooting the Gateway.

## `gatewaycli.py`

A small Python script (`apps/gatewaycli.py`) that sends a "read" configuration to
a single device over MQTT. It connects to the Gateway's broker and publishes a
configuration message on the `cmd/cfg` topic.

```bash
python3 apps/gatewaycli.py -H <host> -d <device MAC> -p <sensor>:<param>,...
```

| Option | Description |
|--------|-------------|
| `-h, --help` | Print the help message. |
| `-H, --host=<host>` | MQTT broker host (default `localhost`). |
| `-d, --device=<device>` | Device MAC address in the format `FF:FF:FF:FF:FF:FF`. |
| `-p, --parameters=<sensor>:<param>,...` | Sensor unit and parameters to read. Separate the sensor unit and its parameters with `:` and multiple parameters with `,`. |

Example:

```bash
python3 apps/gatewaycli.py -d FF:FF:FF:FF:FF:FF -p ENV3:t,hu -p IMU:accX,accY,accZ,temp
```

## `dummydata.sh`

A shell script (`scripts/dummydata.sh`) that continuously publishes dummy
measurements on the `data/<MAC>/msg` topic, simulating a Unit for development
and testing purposes.

```bash
./scripts/dummydata.sh <host>
```

It requires `mosquitto_pub` and uses the fixed MAC address `FF:FF:FF:FF:FF:FF`.

## `bomb`

A C++ stress-testing utility (`bench/bomb.cpp`) that simulates a number of Units
publishing batch messages on `data/<MAC>/sendBatch`, to test the throughput of
the Gateway. It is compiled with the `ENABLE_BENCHMARKS` option.

```bash
cmake -S . -B build -DENABLE_BENCHMARKS=ON
cmake --build build -j
./build/bench/bomb [options]
```

| Option | Description |
|--------|-------------|
| `-n <number>` | Number of units to simulate (default 1). |
| `-f <frequency>` | Frequency in Hz at which each unit publishes (default 10). |
| `-h <host>` | Host the simulated units connect to (default `localhost`). |
| `-b` | Enable batch messages. |

Example: simulate 2 units, each publishing at 5 Hz.

```bash
./build/bench/bomb -n 2 -f 5 -h localhost
```

Press `Ctrl-C` to stop and print the total message count.