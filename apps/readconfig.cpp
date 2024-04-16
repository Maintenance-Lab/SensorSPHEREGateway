#include "toml++/toml.hpp"

int main() {
	auto config = toml::parse_file("config/examples/sensorshpere.conf");
	
	return 0;
}
