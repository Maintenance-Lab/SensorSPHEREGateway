## Database structure
There are implementations available for two databases: MongoDB and SQLite.

### MongoDB

The database for the data is called `sensorspheresensordata`.
This database stores everything to do with the SensorSPHEREGateway.
All the measurements are stored in the `measurements` collection.
Every measurement is stored in a separate document.
The documents are structured like this:

```json
{
  "_id": "<ObjectID>",
  "topic": "data/<MAC-ADDRESS>/msg",
  "synced": false,
  "timestamp": "<datetime>",
  "data": [
    {
      "sensor": "ENV3",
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
