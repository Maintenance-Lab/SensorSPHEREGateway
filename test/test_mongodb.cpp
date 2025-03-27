#include "../src/dbinterface/dbinterface.hpp"
#include <gtest/gtest.h>

class MongoDBTest : public testing::Test {
protected:
    MongoDBTest() :
            instance(mongocxx::instance()),
            client(mongocxx::client(mongocxx::uri{})),
            database1(client.database("sensorspheresensordata")),
            dbinterfaceMongodb(dbinterface_mongodb{"sensorspheresensordata", "test"}) {
        std::printf("Creating TestFixture\n");
        dbinterfaceMongodb.initDB();
    }

    mongocxx::instance instance; // This should be done only once.
    mongocxx::client client;
    mongocxx::database database1;
    dbinterface_mongodb dbinterfaceMongodb;
};


TEST_F(MongoDBTest, AddData) {
    dbinterfaceMongodb.addData("test/data",
                               "{Hello Guys, Welcome To My Youtube MongoDB Tutorial, Today Im Going To Show You How To Insert Docuement}"
    );
    dbinterfaceMongodb.close();
}

TEST_F(MongoDBTest, GetAllMeasurements) {
    std::vector<dbentry_t> entries;
    dbinterfaceMongodb.getAllMeasurements(entries, false);
}
