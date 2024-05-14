#ifndef PARSECONFIG_HPP
#define PARSECONFIG_HPP

#include <string>

typedef enum DB_TYPE {
    DB_TYPE_SQLITE,
    DB_TYPE_MONGODB,
} DB_TYPES_T;

class config {
    DB_TYPES_T db_type = DB_TYPE_MONGODB;
public:
    config(const std::string& config_filepath);
};


#endif
