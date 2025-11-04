#ifndef _DBMANAGER_HPP_
#define _DBMANAGER_HPP_

#include "dbinterface/dbinterface.hpp"
#include <condition_variable>
#include <deque>
#include <functional>
#include <memory>

namespace ssphere::db {

/**
 * @brief Database interface manager class for the database.
 *
 * This class should prevent race conditions regarding the database transacions.
 * It puts every database command in a queue, which it executes in a separate thread.
 */
class dbmanager {

public:
    // TODO: The dbinterface is still public for compatibility, but should
    // become private in the future
    std::shared_ptr<db::dbinterface> db;

    /**
	 * @brief Set the active dbinterface
	 *
	 * Sets the active reference to dbinterface
	 *
	 * @param db std::unique_ptr with base type ssphere::db::dbinterface
	 *
	 * @note db object is moved when passed into this function
	 */
    static void set_dbinterface(std::unique_ptr<db::dbinterface> db);

    /**
	 * @brief Get the dbmanager instance
	 *
	 * Returns a pointer to the dbmanager singleton instance of the dbmanager class
	 * The singleton is implemented by a static local variable inside of this method.
	 *
	 * @return dbmanager* Pointer to dbmanager instance
	 *
	 */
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
	 * @brief Start the worker thread
	 *
	 * This function starts the worker thread that handles all of the queued database transactions.
	 * The thread inside this function is only stopped by calling the stop() function.
	 *
	 * @note See pop() for conditions on when the worker thread will stop
	 */
    void start();

    /**
	 * @brief Stop the worker thread
	 *
	 * Signals the worker thread to stop.
	 * This function only sets the stopping_ variable to true.
	 * This function will block until all of the queued database transactions are executed.
	 */
    void stop();

private:
    // Double Ended Queue that stores all of the function object
    std::deque<std::function<void()>> queue;

    // Mutex, contidion variable and bool are varaibles that control threads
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
	 * @brief Push a database call to the queue
	 *
	 * Locks until a function is successfully pushed onto the function queue 
	 * This is a helper method for all of the public member functions that wrap dbinterface.
	 *
	 * @param function_call Function lambda to be added to the queue
	 *
	 * @note This method is thread-safe
	 * @see pop() for retrieving functions from the queue
	 */
    void push(std::function<void()> function_call);

    /**
	 * @brief Pop a database call from the queue
	 * 
	 * This method blocks until a function is available in the queue or the 
	 * manager is in the process of stopping.
	 *
	 *
	 * @param[out] function_call Reference to std::function object to place the popped function into
	 * @return true if a function was successfully retrieved, false if the queue is empty and stopping.
	 *
	 * @note This method is thread-safe and may block the calling thread
	 * @see push() for adding functions to the queue
	 */
    bool pop(std::function<void()> &function_call);
};

}// namespace ssphere::db

#endif// _DBMANAGER_HPP_
