#include "dbinterface.hpp"

#include <bsoncxx/builder/basic/document.hpp>
#include <bsoncxx/json.hpp>
#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>
#include <cassert>

using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::make_array;
using bsoncxx::builder::basic::make_document;

void dbinterface_mongodb::initDB() {

}

void dbinterface_mongodb::addData(const std::string &topic, const std::string &data) {
    auto collection = database1.collection("test");
    auto insert_one_result = collection.insert_one(make_document(
            kvp("topic", topic),
            kvp("data", data)
    ));
    assert(insert_one_result);
    auto doc_id = insert_one_result->inserted_id();
    assert(doc_id.type() == bsoncxx::type::k_oid);
}

void dbinterface_mongodb::getAllMeasurements() {
    auto collection = database1.collection("test");
    auto cursor_all = collection.find({});
    std::vector<dbentry_t> entries{};
    for (auto doc : cursor_all) {
        // Do something with doc
        std::cout << bsoncxx::to_json(doc, bsoncxx::ExtendedJsonMode::k_relaxed) << std::endl;
        assert(doc["_id"].type() == bsoncxx::type::k_oid);
    }
}

void dbinterface_mongodb::clearMeasurements() {

}

void dbinterface_mongodb::close() {

}