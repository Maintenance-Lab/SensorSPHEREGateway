#ifndef _DBMANAGER_HPP_
#define _DBMANAGER_HPP_

#include "dbinterface/dbinterface.hpp"
#include <memory>
namespace ssphere::db {

class dbmanager {

public:
    static void set_dbinterface(std::unique_ptr<db::dbinterface> db);
    static dbmanager *get_instance();

private:
    dbmanager() = default;
    dbmanager(dbmanager &&) = delete;
    dbmanager(const dbmanager &) = delete;
    dbmanager &operator=(dbmanager &&) = delete;
    dbmanager &operator=(const dbmanager &) = delete;
    ~dbmanager();
    static dbmanager *_instance;
    std::unique_ptr<db::dbinterface> db;
};

}// namespace ssphere::db

#endif// _DBMANAGER_HPP_
