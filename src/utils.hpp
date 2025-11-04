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

/**
 * @brief Context struct to keep track of connection state
 */
typedef struct {
    std::atomic<bool> is_connected = true;
} forward_context_t;

/**
 * @brief Class to make sure sensorsphere apps are unique processes
 */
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

/**
 * @brief Get the MAC address from the full topic.
 */
std::string get_mac_from_topic(const std::string &topic);

/**
 * @brief Get the mqtt bridge topic from the original data topic.
 */
std::string get_bridge_topic(const std::string &baseTopic);

/**
 * @brief Simple function to split a string based on a delimiter.
 */
std::vector<std::string> split(const std::string &str, char delimiter);

/**
 * @brief Turn a vector and its values into a string
 */
template<typename T>
std::string vec_to_string(std::vector<T> items) {
    if (items.size() == 0) { return "[]"; }

    std::string ret = "[ ";
    for (uint32_t i = 0; i < items.size() - 1; i++) {
        ret += items[i];
        ret += ", ";
    }
    ret += items[items.size() - 1];

    ret += "]";
    return ret;
}

}// namespace ssphere::utils

#endif//UTILS_HPP
