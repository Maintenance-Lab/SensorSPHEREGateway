#include "toml++/toml.hpp"
#include <iostream>
#include <ostream>
#include <string>
#include "parseconfig.hpp"

int main() {

    auto config = toml::parse_file("config/examples/sensorshpere.conf");

    auto value = config["gateway"]["test"].value<std::string>();
    auto value_cloud_host = config["gateway"]["cloud_host"].value<std::string>();

    std::cout << value.value() << std::endl;
    std::cout << value_cloud_host.value() << std::endl;

    std::cout << config << std::endl;
	
	return 0;
}
