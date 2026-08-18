## Database structure

The Gateway stores its data in **MongoDB**. The database and collection names are
configured in the application code (`apps/cache.cpp` and `apps/forward.cpp` both
use the database `sensorspheresensordata` and the collection `measurements`).

### `sensorspheresensordata` database

#### `measurements` collection

Every received measurement is stored as a separate document.

A single measurement published on `data/<MAC>/msg` is stored as:

```json
{
  "_id": "<ObjectID>",
  "topic": "data/<MAC-ADDRESS>/msg",
  "data": { },
  "synced": false,
  "timestamp": "<datetime>"
}
```

A batch message published on `data/<MAC>/sendBatch` is split up by the Gateway:
each element of the `data` array is inserted as its own document:

```json
{
  "_id": "<ObjectID>",
  "topic": "data/<MAC-ADDRESS>/sendBatch",
  "mac": "<MAC-ADDRESS>",
  "data": { },
  "sensorType": "<sensor-type>",
  "synced": false,
  "timestamp": "<datetime>"
}
```

The `synced` flag tracks whether the measurement has been forwarded to the cloud
broker by the `forward` service. The `forward` service reads documents where
`synced` is `false`, publishes them on `bridge/<topic>`, and sets `synced` to
`true` afterwards.

#### `sensorsphereunits` collection

The Gateway keeps track of every known Unit in the `sensorsphereunits` collection.
The `_id` of a document is the MAC address of the Unit.

```json
{
  "_id": "<MAC-ADDRESS>",
  "last_seen": "<datetime>",
  "battery": 95,
  "firmware": "1.2.2"
}
```

* `last_seen`, `battery` and `firmware` are updated whenever the Unit sends a
  handshake or a heartbeat.
* The `battery` and `firmware` values are used to build the
  `interface/listUnitsResult` response for the Portal.

### SQLite

The codebase historically supported SQLite, but this is no longer supported at
runtime: selecting `database = "sqlite"` makes both the `cache` and `forward`
services exit with an error.