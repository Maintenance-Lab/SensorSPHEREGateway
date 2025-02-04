## MQTT topic structure and data flow

With an MQTT broker as the basis for the project, a certain MQTT topic structure is agreed upon.
The devices are differentiated by their MAC address, which should be used as the MQTT client-id.
The broker is configured to use the client-id as a way to control the write-access on the broker.
The topic the client can write on has `data/` as a prefix and `/msg` as postfix.
The topic for sending a configuration uses the `/cfg` postfix,
thus, the topics follow the following pattern:

```
data/<MAC-ADDRESS>/msg
data/<MAC-ADDRESS>/cfg
```

### Data messages

Expected format for Units:

```json 
{
  "MAC": "<MAC-ADDRESS>",
  "data": {
    "sensor": "ENV3",
    "d": {
      "t": 33333,
      "aX": 0.0023121,
      "aY": 0.0023122,
      "aZ": 0.0023123,
      "gX": 0.0023124,
      "gY": 0.0023125,
      "gZ": 0.0023126,
      "tmp": 40.12345
    }
  }
}
```

### Discover messages

The microcontrollers need to send a message to the Gateway to make the available sensors known.
This message should contain all the connected sensors, and their sample rates.
The message is sent by the microcontroller, and parsed by the Gateway.

```json
{
  "MAC": "<MAC-ADDRESS>",
  "connected": [
    {
      "unit": "ENV3",
      "variables": [
        "t",
        "hu",
        "te"
      ]
    },
    {
      "unit": "IMU",
      "variables": [
        "accX",
        "accY",
        "accZ",
        "gyroX",
        "gyroY",
        "gyroZ",
        "temp"
      ]
    },
    ...
  ]
}
```

### Configuration messages

The Gateway sends a message on the configuration topic.
Based on this message, the microcontrollers start sampling and sending the data over mqtt.

```json
{
  "read": [
    {
      "unit": "ENV3",
      "variables": [
        "t",
        "hu"
      ]
    },
    {
      "unit": "IMU",
      "variables": [
        "accX",
        "accY",
        "accZ",
        "temp"
      ]
    },
    ...
  ]
}
```