#include <cstdio>
#include <fcntl.h>
#include <semaphore.h>
#include <stdint.h>
#include <string>

#include "utils.hpp"

namespace ssphere::utils {

unique_process::unique_process(std::string name)
    : semName_(name) {
}

unique_process::~unique_process() {
    release();
}

bool unique_process::get() {
    sem_ = sem_open(semName_.c_str(), O_CREAT | O_EXCL);
    if (sem_ == nullptr)
        return false;
    else
        return true;
}

void unique_process::release() {
    sem_unlink(semName_.c_str());
    sem_close(sem_);
}


std::string get_mac_from_topic(const std::string &topic) {
    uint32_t first = topic.find('/');
    uint32_t second = topic.find('/', first + 1);
    std::string mac = topic.substr(first + 1, (second - first) - 1);
    return mac;
}

std::string get_bridge_topic(const std::string &baseTopic) {
    return std::string{"bridge/" + baseTopic};
}

std::vector<std::string> split(const std::string &str, char delimiter) {
    std::vector<std::string> parts;

    size_t start = 0;
    size_t end = str.find(delimiter);

    while (end != std::string::npos) {
        parts.push_back(str.substr(start, end - start));
        start = end + 1;
        end = str.find(delimiter, start);
    }

    parts.push_back(str.substr(start));

    return parts;
}

}// namespace ssphere::utils
