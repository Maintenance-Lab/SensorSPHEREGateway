#ifndef _DBMANAGER_HPP_
#define _DBMANAGER_HPP_

#include "dbinterface/dbinterface.hpp"
#include <condition_variable>
#include <deque>
#include <functional>
#include <memory>

namespace ssphere::db {

class dbmanager {

public:
    std::shared_ptr<db::dbinterface> db;

    static void set_dbinterface(std::unique_ptr<db::dbinterface> db);
    static dbmanager *get_instance();

    /**
    * @brief Add one data-entry to the database
    *
    * // TODO: Rewrite this function signature to use a json object too
    *
    * @param topic The topic the data was published on as std::string&
    * @param data The raw data that was published on the topic as std::string&
    */
    void add_data(const std::string &topic, const std::string &data);

    /**
    * @brief Add one data-entry to the database
    *
    * @param topic The topic the data was published on as std::string&
    * @param data The raw data that was published on the topic as std::string&
    */
    void add_batch_data(const std::string &topic, const json &data);

    /**
	 * Start the worker thread
	 */
    void start();

    /**
	 * Stop the worker thread
	 */
    void stop();

private:
    std::deque<std::function<void()>> queue;
    std::mutex mutex_;
    std::condition_variable cv_;
    bool stopping_ = false;
    // static dbmanager *_instance;
    std::thread worker_;

    dbmanager() = default;
    dbmanager(dbmanager &&) = delete;
    dbmanager(const dbmanager &) = delete;
    dbmanager &operator=(dbmanager &&) = delete;
    dbmanager &operator=(const dbmanager &) = delete;
    ~dbmanager() = default;

    /**
	 * Push a database call to the queue
	 */
    void push(std::function<void()> function_call);

    /**
	 * Pop a database call from the queue
	 */
    bool pop(std::function<void()> &function_call);
};

}// namespace ssphere::db

#endif// _DBMANAGER_HPP_
