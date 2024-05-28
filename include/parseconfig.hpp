#ifndef PARSECONFIG_HPP
#define PARSECONFIG_HPP

#include <string>

typedef enum DB_TYPE {
    DB_TYPE_SQLITE,
    DB_TYPE_MONGODB,
} DB_TYPE_E;

class config {
    DB_TYPE_E db_type = DB_TYPE_MONGODB;
    std::optional<std::string> cloud_host_opt;
    int sync_interval;
public:
    explicit config(const std::string &config_filepath);

    DB_TYPE_E get_db_type() { return db_type; }

    std::string get_cloud_host() {
        if (cloud_host_opt.has_value())
            return cloud_host_opt.value();
        else
            return "";
    }

    int get_sync_interval() { return sync_interval; };
};


#endif
