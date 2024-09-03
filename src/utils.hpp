#ifndef UTILS_HPP
#define UTILS_HPP

#include <string>

namespace ssphere::utils {

std::string get_mac_from_topic(const std::string &topic);

std::string get_bridge_topic(const std::string &baseTopic);

}// namespace ssphere::utils

#endif//UTILS_HPP
