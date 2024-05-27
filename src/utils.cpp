#include <string>
#include <iostream>

#include "utils.hpp"

std::string getMACFromTopic(const std::string &topic) {
    uint32_t first = topic.find('/');
    uint32_t second = topic.find('/', first + 1);
    std::string mac = topic.substr(first + 1, (second - first) - 1);
    return mac;
}

std::string getBridgeTopic(const std::string &baseTopic) {
    uint32_t first_slash = baseTopic.find('/');
    return std::string{"bridge" + baseTopic.substr(first_slash, baseTopic.length() - first_slash)};
}
