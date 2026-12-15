## MQTT credentials (per Unit)

The Mosquitto broker on the Gateway only accepts clients that log in with their
own username and password. Anonymous access is disabled. Every SensorSPHERE
Unit has its **own** credentials. If one Unit is lost or compromised, only its
account is revoked and all other Units keep working.

### Accounts and permissions

| Account | Used by | Allowed topics (ACL) |
|---------|---------|----------------------|
| `gateway` | Gateway services (`cache`, `gatewaycli.py`) | `#` (read/write everything) |
| `portal` | SensorSPHERE Portal backend | `interface/#` |
| `unit-<mac>` | one SensorSPHERE Unit, e.g. `unit-a04e37112233` | `op/<MAC>/#` (read/write), `data/<MAC>/#` (write) |

`<mac>` in the username is the Unit's MAC address in lowercase without colons.
`<MAC>` in the topics is the MAC address as the Unit uses it in topics:
uppercase with colons, e.g. `A0:4E:37:11:22:33`. The Unit firmware uses the same
default username, so normally only the password has to be entered on the Unit.

Because of the ACL, a Unit can only publish and subscribe on its own topics. It
can't send data on behalf of another Unit, even if it changes its client ID.

### Files

| File | Committed | Contents |
|------|-----------|----------|
| `config/docker/mosquitto.conf` | yes | `allow_anonymous false`, points to the files below |
| `config/docker/mosquitto-auth/passwd` | **no** | hashed passwords (PBKDF2-SHA512, `mosquitto_passwd`) |
| `config/docker/mosquitto-auth/acl` | **no** | topic permissions per account |
| `.env` | **no** | `SENSORSPHERE_MQTT_USERNAME/PASSWORD` for the Gateway services |

All of these files are created and maintained by `scripts/mqtt_credentials.sh`.
The script needs Docker. It runs every file operation in a temporary
`eclipse-mosquitto:2` container, so the files get the owner (uid 1883) and
permissions (0700) Mosquitto expects.

### First-time setup (or migrating from `admin`/`coolrobot`)

```bash
scripts/mqtt_credentials.sh init        # creates gateway + portal accounts and .env
docker compose up -d                     # restart so cache uses the new password
```

`init` prints the Portal's connection string. Put it in the Portal's `.env`:

```
MQTT_URI=mqtt://portal:<password>@<gateway-ip>:1883
```

The Portal uses mqtt.js, which reads the username and password from the URI, so
no Portal code changes are needed.

> The old shared account `admin` / `coolrobot` no longer exists after `init`.
> Units with old firmware can no longer connect. Flash them with firmware that
> supports per-Unit credentials and give them an account (see below).

### Adding a Unit

1. Look up the Unit's MAC address. It is in the Unit's Info screen and in the
   Gateway log (`handshake/hello`).
2. Create the credentials:

   ```bash
   scripts/mqtt_credentials.sh add-unit A0:4E:37:11:22:33
   ```

   The script prints the username and a random 24-character password. The
   password is shown **only once**; only its hash is stored.
3. On the Unit, open the online mode. The WiFi setup portal opens automatically
   while no MQTT credentials are stored. Connect to the Unit's access point
   (`SensorSPHERE_XXXX`), choose the Gateway WiFi, and fill in **MQTT username**
   (pre-filled) and **MQTT password**.

Running `add-unit` again for the same MAC generates a new password. Enter the new
password on the Unit.

### Revoking a Unit

```bash
scripts/mqtt_credentials.sh revoke-unit A0:4E:37:11:22:33
```

This removes the account and its ACL block and **restarts** the broker, so an
existing connection of that Unit is dropped immediately. Other clients reconnect
automatically within a few seconds. From then on the broker refuses the Unit's
connection (CONNACK "not authorized"). The Unit shows **LOGIN REJECTED** on its
Connecting screen. A Unit that was Idle when it was revoked keeps showing the
Idle screen, but it can't send or receive anything.

### Listing accounts

```bash
scripts/mqtt_credentials.sh list
```

### Lost a password?

Passwords can't be looked up afterwards. Mosquitto only stores a hash, on purpose.

| Account | What to do |
|---------|------------|
| `unit-<mac>` | Run `add-unit <MAC>` again. It prints a **new** password, and the old one stops working. On the Unit, press **A (RE-ENTER)** on the LOGIN REJECTED screen, or use RESET WI-FI, and enter the new password in the setup portal. |
| `gateway` | Stored in plain text in `.env` (`SENSORSPHERE_MQTT_PASSWORD`) in the repository root. |
| `portal` | Stored in the Portal's own `.env` (`MQTT_URI=mqtt://portal:<password>@...`). If that is lost too, run `init --force`. This creates new `gateway` and `portal` passwords but **removes all Unit accounts**, so run `add-unit` again for every Unit afterwards. |

### Running the script on Windows

The script is a bash script and needs Docker Desktop to be running. Use
**Git Bash** (installed with Git for Windows). Right-click in the repository
folder and choose *Open Git Bash here*:

```bash
bash scripts/mqtt_credentials.sh add-unit 1C:8F:57:BC:D7:BC
```

From PowerShell, call Git's bash explicitly:

```powershell
& "C:\Program Files\Git\bin\bash.exe" scripts/mqtt_credentials.sh add-unit 1C:8F:57:BC:D7:BC
```

The script detects Git Bash and converts the paths for Docker itself. Warnings
about file owner or permissions (`world readable`, `owner is not root`) are
expected on Windows, because NTFS folders shared with Docker don't support Linux
file ownership. Mosquitto still loads the files.

### Native (non-Docker) Mosquitto

See `config/examples/mosquitto.conf`. Create the files by hand:

```bash
sudo mkdir -p /etc/mosquitto/sensorsphere
sudo mosquitto_passwd -c /etc/mosquitto/sensorsphere/passwd gateway
sudo mosquitto_passwd    /etc/mosquitto/sensorsphere/passwd unit-a04e37112233
sudoedit /etc/mosquitto/sensorsphere/acl     # same format as below
sudo chown -R mosquitto:mosquitto /etc/mosquitto/sensorsphere
sudo chmod 0700 /etc/mosquitto/sensorsphere/*
sudo systemctl reload mosquitto
```

ACL format:

```
user gateway
topic readwrite #

user portal
topic readwrite interface/#

user unit-a04e37112233
topic readwrite op/A0:4E:37:11:22:33/#
topic write data/A0:4E:37:11:22:33/#
```

### Testing

Use `mosquitto_pub` / `mosquitto_sub` from any machine on the Gateway network
(`-h <gateway-ip>`):

```bash
# 1. Anonymous is refused                          -> "Connection Refused: not authorised"
mosquitto_pub -h <gw> -t test -m x

# 2. Wrong password is refused                     -> "not authorised"
mosquitto_pub -h <gw> -u unit-a04e37112233 -P wrong -t op/A0:4E:37:11:22:33/heartbeat -m '{}'

# 3. Correct credentials on own topic work         -> message arrives at the gateway subscriber
mosquitto_sub -h <gw> -u gateway -P <gw-pass> -t 'op/#' -v &
mosquitto_pub -h <gw> -u unit-a04e37112233 -P <pass> -t op/A0:4E:37:11:22:33/heartbeat -m '{}'

# 4. Publishing on another Unit's topic is dropped -> nothing arrives at the subscriber
mosquitto_pub -h <gw> -u unit-a04e37112233 -P <pass> -t op/A0:4E:37:99:99:99/heartbeat -m '{}'

# 5. After revoke-unit the credentials are refused -> "not authorised"
```

With MQTT 3.1.1, Mosquitto drops a publish that the ACL denies without telling
the client. That is why test 4 checks on the subscriber side.
