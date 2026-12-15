import os
import sys
import getopt
import json
from paho.mqtt import client as mqtt


def print_verbose(*args, **kwargs):
    if verbose is True:
        print(*args, **kwargs)


argument_list = sys.argv[1:]

usage_msg = f"""Usage: python3 {sys.argv[0]} -H <host> -d <device MAC> -p <sensor unit>:<param>,... 

-h, --help:
    Prints this help message.
-H, --host=<host>:
    Specifies a host for the request to go to.
    Defaults to "localhost".
-d, --device=<device>:
    Specifies the device by MAC address in format FF:FF:FF:FF:FF:FF.
-p, --parameters=<sensor>:<parameter>,... :    
    Specifies which sensorunit(<sensor>) will be read out,
    Sensorunits and parameters are separated by ':'.
    when multiple parameters are needed out, they are separated by ','.
"""

options = "d:p:H:hv"
options_long = ["device=", "parameters=", "host=", "help", "verbose"]

device = ""
sensors = []
host = ""
verbose = False

try:
    arguments, values = getopt.getopt(argument_list, options, options_long)
    for current_argument, current_value in arguments:

        if current_argument in ("-h", "--help"):
            print(usage_msg)
            exit(0)

        elif current_argument in ("-d", "--device"):
            device = current_value

        elif current_argument in ("-p", "--parameters"):
            arg_value = current_value.split(":")
            sensor_unit = arg_value[0]
            sensor_params = arg_value[1].split(",")
            sensors.append({"unit": sensor_unit, "sensors": sensor_params})

        elif current_argument in ("-H", "--host"):
            host = current_value

        elif current_argument in ("-v", "--verbose"):
            verbose = True

except getopt.error as err:
    print(str(err))

print("Device =", device)
print("Sensors =")
for i in sensors:
    print("\tsensor:", i["unit"])
    for j in i["sensors"]:
        print("\t\tparameter:", j)

if not host:
    host = "localhost"

print("Host =", host)

json_data = json.dumps({"read": sensors}, indent=2)

print_verbose("JSON message:")
print_verbose(json_data)

topic = f"cmd/cfg"
print_verbose("publishing on topic:", topic)


def on_connect(client, userdata, flags, rc, properties):
    if rc == 0:
        print("Connected to MQTT Broker!")
    else:
        print("Failed to connect, return code %d\n", rc)


client = mqtt.Client(
    client_id="gatewaycli",
    callback_api_version=mqtt.CallbackAPIVersion.VERSION2,
    clean_session=True,
)
client.username_pw_set(
    os.environ.get("SENSORSPHERE_MQTT_USERNAME", "gateway"),
    os.environ.get("SENSORSPHERE_MQTT_PASSWORD", ""),
)
client.on_connect = on_connect
client.connect(host, 1883, 60)
client.publish(topic=topic, payload=json_data, qos=0, retain=False)

client.disconnect()

print("")
