/**
 * @file utils.hpp
 * @author Simon Zweers
 * @brief Utility functions which are separate from other internal logic.
 */
#ifndef UTILS_HPP
#define UTILS_HPP

#include <atomic>
#include <fcntl.h>
#include <semaphore.h>
#include <string>
#include <sys/stat.h>
#include <vector>

namespace ssphere::utils {

typedef struct {
    std::atomic<bool> is_connected = true;
} forward_context_t;

class unique_process {
    // https://cplusplus.com/forum/unices/16162/
    sem_t *sem_ = nullptr;
    std::string semName_;

    void release();

public:
    unique_process(std::string name);
    ~unique_process();
    bool get();
};

std::string get_mac_from_topic(const std::string &topic);

std::string get_bridge_topic(const std::string &baseTopic);

std::vector<std::string> split(const std::string &str, char delimiter);

}// namespace ssphere::utils

#endif//UTILS_HPP
