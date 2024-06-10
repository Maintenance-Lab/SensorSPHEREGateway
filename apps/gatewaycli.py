import sys
import getopt

argument_list = sys.argv[1:]

options = "d:p:h:"
options_long = ["device=", "parameters=", "host="]

device = ""
params = []
host = "localhost"

try:
    arguments, values = getopt.getopt(argument_list, options, options_long)
    for current_argument, current_value in arguments:
        if current_argument in ("-d", "--device"):
            device = current_value

        elif current_argument in ("-p", "--parameters"):
            params = current_value.split(",")

        elif current_argument in ("-H", "--host"):
            host = current_value

except getopt.error as err:
    print(str(err))

print("Device =", device)
print("Requested Parameters =")
for i in params:
    print(i)
print("Host =", host)

print("")
