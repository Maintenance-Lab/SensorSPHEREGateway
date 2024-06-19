import sys
import getopt
import json
from paho.mqtt import client as mqtt

argument_list = sys.argv[1:]

options = "d:p:H:"
options_long = ["device=", "parameters=", "host="]

device = ""
sensors = []
host = ""

try:
    arguments, values = getopt.getopt(argument_list, options, options_long)
    for current_argument, current_value in arguments:
        if current_argument in ("-d", "--device"):
            device = current_value

        elif current_argument in ("-p", "--parameters"):
            arg_value = current_value.split(":")
            sensor_unit = arg_value[0]
            sensor_params = arg_value[1].split(",")
            sensors.append({"unit": sensor_unit, "sensors": sensor_params})

        elif current_argument in ("-H", "--host"):
            host = current_value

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

print("JSON message:")
print(json_data)

topic = f"data/{device}/cfg"
print("publishing on topic:", topic)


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
client.username_pw_set("admin", "coolrobot")
client.on_connect = on_connect
client.connect(host, 1883, 60)
client.publish(topic=topic, payload=json_data, qos=0, retain=False)

client.disconnect()

print("")
