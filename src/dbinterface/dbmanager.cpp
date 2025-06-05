#include "dbmanager.hpp"
#include "spdlog/spdlog.h"
#include <exception>
#include <mutex>

namespace ssphere::db {

// dbmanager *dbmanager::_instance = nullptr;

void dbmanager::set_dbinterface(std::unique_ptr<db::dbinterface> db) {
    dbmanager *instance = get_instance();
    instance->db = std::move(db);
}

dbmanager *dbmanager::get_instance() {
    // if (_instance == nullptr) _instance = new dbmanager();
    // Stackoverflow answer on singleton implementations
    // https://stackoverflow.com/questions/33379162/singleton-class-implementation-using-shared-ptr
    static dbmanager _instance;
    return &_instance;
}


void dbmanager::add_data(const std::string &topic, const std::string &data) {
    spdlog::debug("dbmanager: add_data pushed");
    push([this, topic, data] {
        spdlog::debug("dbmanager: add_data {} {}", topic, data);
        db->add_data(topic, data);
    });
}

void dbmanager::add_batch_data(const std::string &topic, const json &data) {
    spdlog::debug("dbmanager: add_batch_data pushed");
    push([this, topic, data] {
        spdlog::debug(
                "dbmanager: add_batch_data {} {}",
                topic,
                data.dump());
        db->add_batch_data(topic, data);
    });
}

void dbmanager::start() {
    spdlog::debug("dbmanager::start started");
    worker_ = std::thread([this] {
        std::function<void()> function_call;
        while (pop(function_call)) {
            function_call();
        }
    });
}

void dbmanager::push(std::function<void()> function_call) {
    std::lock_guard<std::mutex> lock(mutex_);
    queue.push_back(function_call);
    cv_.notify_one();
}

bool dbmanager::pop(std::function<void()> &function_call) {
    spdlog::debug("dbmanager::pop called");
    std::unique_lock<std::mutex> lock(mutex_);
    cv_.wait(lock, [this] { return !queue.empty() || stopping_; });
    if (stopping_ && queue.empty()) return false;
    function_call = queue.front();
    queue.pop_front();
    return true;
}

void dbmanager::stop() {
    try {
        spdlog::debug("dbmanager::stop started");
        cv_.notify_all();
        stopping_ = true;
        worker_.join();
        spdlog::debug("dbmanager::stop finished!");
    } catch (std::exception &e) {
        spdlog::error("dbmanager::stop failed  {}", e.what());
    }
}
}// namespace ssphere::db
