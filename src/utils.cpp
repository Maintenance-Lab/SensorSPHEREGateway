#include <stdint.h>
#include <string>

#include "utils.hpp"

namespace ssphere::utils {

std::string get_mac_from_topic(const std::string &topic) {
    uint32_t first = topic.find('/');
    uint32_t second = topic.find('/', first + 1);
    std::string mac = topic.substr(first + 1, (second - first) - 1);
    return mac;
}

std::string get_bridge_topic(const std::string &baseTopic) {
    return std::string{"bridge/" + baseTopic};
}

}// namespace ssphere::utils
