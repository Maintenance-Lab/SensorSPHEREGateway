# SensorSPHEREGateway technical documentation

## MQTT topic structure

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

## Database structure
There are implementations available for two databases: MongoDB and SQLite.

### MongoDB

The database for the data is called `sensorspheresensordata`.
This database stores everything to do with the SensorSPHEREGateway.
All of the measurements are stored in the `measurements` collection.
Every measurement is stored in a separate document.
The documents are structured like this:

```json
{
  "_id": "<ObjectID>",
  "topic": "data/<MAC-ADDRESS>/msg",
  "data": [
    {
      "sensor": "ENVIII SHT30",
      "channel": 0,
      "data": {
        "t": 123456789,
        "hu": 30.31323334,
        "te": 24.69420
      }
    },
    ...
  ]
}
```

