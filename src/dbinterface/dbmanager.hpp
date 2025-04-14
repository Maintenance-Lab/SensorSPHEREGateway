#ifndef _DBMANAGER_HPP_
#define _DBMANAGER_HPP_

#include "dbinterface/dbinterface.hpp"
namespace ssphere::db {

template<typename D>
class dbmanager {
    static_assert(std::is_base_of<db::dbinterface, D>::value,
                  "D must inherit from db::dbinterface");

public:
    static dbmanager<D> *get_instance();

private:
    dbmanager() = default;
    dbmanager(dbmanager &&) = delete;
    dbmanager(const dbmanager &) = delete;
    dbmanager &operator=(dbmanager &&) = delete;
    dbmanager &operator=(const dbmanager &) = delete;
    ~dbmanager();
    static dbmanager *_instance;
    db::dbinterface *db;
};
#include "dbmanager.tpp"

}// namespace ssphere::db

#endif// _DBMANAGER_HPP_
