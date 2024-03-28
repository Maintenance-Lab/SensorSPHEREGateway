#include <iostream>

#include <getopt.h>

static const char short_options[] = "H:lh";

static struct option long_options[] = {
    {"host", required_argument, nullptr, 'H'},
    {"list", no_argument, nullptr, 'l'},
    {"help", no_argument, nullptr, 'h'},
    {nullptr, 0, nullptr, 0},
};

static int opts_parse(int argc, char *argv[], int *num, int *up);

void printhelp(char *argv[]) {
    std::cout << "Usage: " << argv[0] << " [Options] " << std::endl
            << "Options: " << std::endl
            << "-H | --host <ip address>\t the IP address" << std::endl
            << "-l | --list \t List all connected Units" << std::endl
            << "-h | --help \t Display this help message" << std::endl;
}

int main(const int argc, char *argv[]) {
    int number = 1;
    int until = 10;
    opts_parse(argc, argv, &number, &until);
    for (int i = 1; i <= until; i++)
        printf("%d x %d = %d\n", number, i, number * i);

    return 0;
}

int opts_parse(int argc, char *argv[], int *num, int *up) {
    int opt;
    while ((opt = getopt_long(argc, argv, short_options, long_options, nullptr)) != 1) {
        switch (opt) {
            case 'h':
                printhelp(argv);
                exit(0);
            default:
                std::cout << "Arguments not recognized" << std::endl;
                exit(0);
        }
    }
    return opt;
}
