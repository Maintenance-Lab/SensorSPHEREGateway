#include <iostream>

#include <getopt.h>

#include <mqtt/client.h>

static const char short_options[] = "H:lhc:d:";

static struct option long_options[] = {
    {"host", required_argument, nullptr, 'H'},
    {"list", no_argument, nullptr, 'l'},
    {"help", no_argument, nullptr, 'h'},
    {"config", required_argument, nullptr, 'c'},
    {"device", required_argument, nullptr, 'd'},
    {nullptr, 0, nullptr, 0},
};

typedef enum COMMANDS {
    NOOP = 0,
    LIST = 1,
    SEND_CONFIG,
} COMMANDS_T;

typedef struct cli_parse_results {
    std::string host = "localhost";
    std::string config;
    std::string device;
    COMMANDS_T command = NOOP;
} cli_parse_results_t;

static int opts_parse(int argc, char *argv[], cli_parse_results_t &cli_parse_results);

std::string get_full_URI(std::string &host);

const std::string CMD_TOPIC{"data/system/cmd"};

void cmd_list(mqtt::client &cli) {
    cli.subscribe("data/system/devicelist", 0);
    const auto request_msg = mqtt::make_message(CMD_TOPIC, "list");
    cli.publish(request_msg);
    auto return_msg = cli.consume_message();
    printf("List: %s", return_msg->get_payload_str().c_str());
}


void printhelp(char *argv[]) {
    std::cout << "Usage: " << argv[0] << " [Options] " << std::endl
            << "Options: " << std::endl
            << "-H | --host <ip address>\t the IP address" << std::endl
            << "-l | --list \t List all connected Units" << std::endl
            << "-h | --help \t Display this help message" << std::endl;
}

int main(const int argc, char *argv[]) {
    cli_parse_results_t cli_parse_results;
    opts_parse(argc, argv, cli_parse_results);

    std::string full_URI = get_full_URI(cli_parse_results.host);
    std::cout << full_URI << std::endl;
    mqtt::client client(full_URI, "cli");
    mqtt::connect_options connOpts;
    connOpts.set_clean_start(true);
    connOpts.set_user_name("admin");
    connOpts.set_password("coolrobot");
    try {
        mqtt::connect_response connect_response = client.connect(connOpts);
        if (!connect_response.is_session_present()) {
            std::cout << "No MQTT session present";
            exit(1);
        }
    } catch (mqtt::exception &exception) {
        std::cerr << exception.get_message() << std::endl;
    }


    if (cli_parse_results.command == NOOP) {
        std::cout << "No command given... " << std::endl;
        printhelp(argv);
    } else if (cli_parse_results.command == LIST) {
        std::cout << "Listing all devices of host " << cli_parse_results.host << ": " << std::endl;
    } else if (cli_parse_results.command == SEND_CONFIG) {
        std::cout << "Sending configuratio to device: " << std::endl;
    }

    return 0;
}

int opts_parse(const int argc, char *argv[], cli_parse_results_t &cli_parse_results) {
    int opt;
    while ((opt = getopt_long(argc, argv, short_options, long_options, nullptr)) != -1) {
        switch (opt) {
            case 'h':
                printhelp(argv);
                exit(0);
            case 'l':
                cli_parse_results.command = LIST;
                break;
            case 'c':
                cli_parse_results.command = SEND_CONFIG;
                cli_parse_results.config = std::string(optarg);
                break;
            case 'H':
                cli_parse_results.host = std::string(optarg);
                break;
            case 'd':
                cli_parse_results.device = std::string(optarg);
                break;
            default:
                std::cout << "Arguments not recognized" << std::endl;
                exit(0);
        }
    }
    return optind;
}

std::string get_full_URI(std::string &host) {
    std::string ret;
    ret += std::string("mqtt://") + host + std::string(":1883");
    return ret;
}
