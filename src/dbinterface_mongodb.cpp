#include "bsoncxx/builder/basic/kvp.hpp"
#include "bsoncxx/types-fwd.hpp"
#include "dbinterface.hpp"
#include "spdlog/spdlog.h"

#include <bsoncxx/builder/basic/document.hpp>
#include <bsoncxx/json.hpp>
#include <chrono>
#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>
#include <cassert>
#include <string>

using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::make_array;
using bsoncxx::builder::basic::make_document;
using bsoncxx::type;

dbinterface_mongodb::dbinterface_mongodb(const std::string &databaseName, const std::string &collectionName) {
    client = mongocxx::client(mongocxx::uri{});
    database1 = client.database(databaseName);
    this->collectionName = std::string{collectionName};
    spdlog::info("Created dbinterface_mongodb | database = {}", database1.name());
}

void dbinterface_mongodb::initDB(const std::string &bucketname) {
}

void dbinterface_mongodb::addData(const std::string &topic, const std::string &data) {
    auto collection = database1.collection("test");
    bsoncxx::view_or_value<bsoncxx::document::view, bsoncxx::document::value> document = bsoncxx::document::value(
            nullptr, 0, nullptr
    );
    try {
        auto data_document = bsoncxx::from_json(data);
        bsoncxx::types::b_date date(std::chrono::system_clock::now());
        document = make_document(
                kvp("topic", topic),
                kvp("data", data_document),
                kvp("synced", false),
                kvp("timestamp", date)
        );
        auto insert_one_result = collection.insert_one(document);
        assert(insert_one_result);
        auto doc_id = insert_one_result->inserted_id();
        assert(doc_id.type() == bsoncxx::type::k_oid);
    } catch (std::exception &e) {
        spdlog::error("Could not add data: {}", e.what());
    }
}

void dbinterface_mongodb::getAllMeasurements(std::vector<dbentry_t> &entries, bool onlyUnsynced) {
    auto collection = database1.collection("test");
    auto cursor_all = onlyUnsynced ? collection.find(make_document(kvp("synced", false))) : collection.find({});
    for (auto doc: cursor_all) {
        // Do something with doc
        dbentry dbentry;
        bsoncxx::document::element topic = doc["topic"];
        bsoncxx::document::element data = doc["data"];
        bsoncxx::document::element _id = doc["_id"];
        if (topic && topic.type() == type::k_string) {
            dbentry.topic = std::string(topic.get_string().value);
        }
        if (data && data.type() == type::k_document) {
            dbentry.data = std::string(bsoncxx::to_json(data.get_document().view()));
        }
        if (_id && _id.type() == type::k_oid) {
            dbentry.id = _id.get_oid().value.to_string();
        }
        entries.push_back(dbentry);
    }
    for (const dbentry &entry: entries) {
        std::printf("_id: %s | topic: %.20s... | data: %.30s...\n", entry.id.c_str(), entry.topic.c_str(),
                    entry.data.c_str());
    }
}

void dbinterface_mongodb::clearMeasurements() {

}

void dbinterface_mongodb::close() {

}

void dbinterface_mongodb::setSyncedFlag(const std::string &objid, bool value) {
    auto collection = database1.collection("test");
    auto obj = collection.find_one(make_document(kvp("_id", bsoncxx::oid{objid})));
    if (obj.has_value()) {
        auto id = obj.value().view()["_id"];
        std::string _id_str = std::string{id.get_oid().value.to_string()};
//        printf("setSyncedFlag | id: %s\n", _id_str.c_str());
        auto update_result = collection.update_one(make_document(kvp("_id", bsoncxx::oid{objid})),
                              make_document(kvp("$set", make_document(kvp("synced", value)))));
        assert(update_result);  // Acknowledged writes return results.
    } else {
        printf("setSyncedFlag | No obj found\n");
    }
}
