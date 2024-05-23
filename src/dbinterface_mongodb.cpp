#include "dbinterface.hpp"

#include <bsoncxx/builder/basic/document.hpp>
#include <bsoncxx/json.hpp>
#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>
#include <cassert>

using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::make_array;
using bsoncxx::builder::basic::make_document;
using bsoncxx::type;

void dbinterface_mongodb::initDB() {
    mongocxx::client client(mongocxx::uri{});
    mongocxx::database database1 = client.database("sensorspheresensordata");
}

void dbinterface_mongodb::addData(const std::string &topic, const std::string &data) {
    auto collection = database1.collection("test");
    bsoncxx::view_or_value<bsoncxx::document::view, bsoncxx::document::value> document = bsoncxx::document::value(
            nullptr, 0, nullptr
    );
    try {
        auto data_document = bsoncxx::from_json(data);
        document = make_document(
                kvp("topic", topic),
                kvp("data", data_document)
        );
        auto insert_one_result = collection.insert_one(document);
        assert(insert_one_result);
        auto doc_id = insert_one_result->inserted_id();
        assert(doc_id.type() == bsoncxx::type::k_oid);
    } catch (std::exception &e) {
        std::cerr << "Could not parse JSON to document: " << e.what() << " Data not formatted correctly" << std::endl;
    }
}

void dbinterface_mongodb::getAllMeasurements(std::vector<dbentry_t> &entries) {
    auto collection = database1.collection("test");
    auto cursor_all = collection.find({});
    for (auto &&doc: cursor_all) {
        // Do something with doc
        dbentry dbentry;
        bsoncxx::document::element topic = doc["topic"];
        bsoncxx::document::element data = doc["data"];
        if (topic && topic.type() == type::k_string) {
            dbentry.topic = std::string(topic.get_string().value);
        }
        if (data && data.type() == type::k_document) {
            dbentry.data = std::string(bsoncxx::to_json(data.get_document().view()));
        }
        entries.push_back(dbentry);
    }
    for (const dbentry &entry: entries) {
        std::printf("topic: %.20s... | data: %.30s...\n", entry.topic.c_str(), entry.data.c_str());
    }
}

void dbinterface_mongodb::clearMeasurements() {

}

void dbinterface_mongodb::close() {

}