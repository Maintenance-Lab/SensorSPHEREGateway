import sys
import getopt

argument_list = sys.argv[1:]

options = "d:p:h:"
options_long = ["device=", "parameters=", "host="]

n = len(sys.argv)

try:
    arguments, values = getopt.getopt(argument_list, options, options_long)
    for current_argument, current_value in arguments:
        if current_argument in ("-d", "--device"):
            print("Device =", current_value)

        elif current_argument in ("-p", "--parameters"):
            print("Requested Parameters =")
            params = current_value.split(",")
            for i in params:
                print(i)

        elif current_argument in ("-H", "--host"):
            print("Host =", current_value)

except getopt.error as err:
    print(str(err))

print("")
