## Configuration file format

Configurations for the sensorsphere are put in the sensorsphere.conf file.
The configuration follows the [toml](https://toml.io/en/) file format.
An example configuration can be found [here](../config/examples/sensorshpere.conf).
The parsing of the config file is done using the [toml++ library](https://marzer.github.io/tomlplusplus/).
For the implementation, please see the parseconfig [header](../include/parseconfig.hpp) and [source](../src/parseconfig.cpp) files.
