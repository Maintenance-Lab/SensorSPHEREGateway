#include <gtest/gtest.h>
#include "dbinterface.hpp"

TEST(MongoDBTest, Init) {
    mongocxx::instance instance{}; // This should be done only once.

    mongocxx::client client{mongocxx::uri{}};
    mongocxx::database database = client["sensorspheresensordata"];

    dbinterface_mongodb mongodb{database};
    mongodb.initDB();
    mongodb.addData("test/data", "{Hello Guys, Welcome To My Youtube MongoDB Tutorial, Today Im Going To Show You How To Insert Docuement}");
    mongodb.close();
}