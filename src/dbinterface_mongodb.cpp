#include "bsoncxx/builder/basic/kvp.hpp"
#include "bsoncxx/document/value-fwd.hpp"
#include "bsoncxx/types-fwd.hpp"
#include "bsoncxx/types.hpp"
#include "dbinterface.hpp"
#include "spdlog/spdlog.h"

#include <bsoncxx/builder/basic/document.hpp>
#include <bsoncxx/json.hpp>
#include <cassert>
#include <cstdint>
#include <exception>
#include <mongocxx/client.hpp>
#include <mongocxx/exception/exception.hpp>

#include "mqtt_logic.hpp"
#include "nlohmann/json.hpp"

using bsoncxx::type;
using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::make_document;
using json = nlohmann::json;

namespace ssphere::db {
dbinterface_mongodb::dbinterface_mongodb(const std::string &conn_str, const std::string &databaseName, const std::string &collectionName)
    : database_name(databaseName), data_collection(collectionName), conn_str(conn_str) {}

bool dbinterface_mongodb::init_db() {
    spdlog::info("Connecting to mongodb: {}", conn_str);
    try {
        client = mongocxx::client(mongocxx::uri{this->conn_str});
        auto admin = client["admin"];
        admin.run_command(bsoncxx::from_json(R"({ "ping": 1 })"));
    } catch (const mongocxx::exception &e) {
        spdlog::error("Could NOT connect to mongodb: {}, {}", conn_str, e.what());
        return false;
    }
    spdlog::info("Connected to mongodb uri: {}", conn_str);
    database1 = std::move(client.database(database_name));
    spdlog::info("Created dbinterface_mongodb | database = {}", database1.name());
    return true;
}

void dbinterface_mongodb::add_data(const std::string &topic, const std::string &data) {
    auto collection = database1.collection(data_collection);
    bsoncxx::view_or_value<bsoncxx::document::view, bsoncxx::document::value> document = bsoncxx::document::value(
            nullptr, 0, nullptr);
    try {
        auto data_document = bsoncxx::from_json(data);
        bsoncxx::types::b_date date(std::chrono::system_clock::now());
        document = make_document(
                kvp("topic", topic),
                kvp("data", data_document),
                kvp("synced", false),
                kvp("timestamp", date));
        auto insert_one_result = collection.insert_one(document);
        assert(insert_one_result);
        auto doc_id = insert_one_result->inserted_id();
        assert(doc_id.type() == bsoncxx::type::k_oid);
    } catch (std::exception &e) {
        spdlog::error("Could not add data: {}", e.what());
    }
}

void dbinterface_mongodb::add_batch_data(const std::string &topic, const json &data) {
    // TODO: optimize maybe with write_bulk?

    auto collection = database1.collection(data_collection);
    auto bson = json::to_bson(data);
    // https://stackoverflow.com/questions/2923272/how-to-convert-vector-to-array
    uint8_t *a = &bson[0];
    // https://mongocxx.org/api/mongocxx-4.0.0/topic-bsoncxx-examples-bson-documents.html
    try {
        bsoncxx::document::view doc{a, bson.size()};
        auto batch_bson = doc[batch_key].get_array().value;
        bsoncxx::types::b_date date(std::chrono::system_clock::now());
        std::vector<bsoncxx::document::value> documents;
        for (auto &el: batch_bson) {
            documents.emplace_back(make_document(
                    kvp("topic", topic),
                    // TODO: Maybe insert the `&el` value instead of "data" key within it
                    kvp("data", el["data"].get_document().value),
                    kvp("synced", false),
                    kvp("timestamp", date)));

            // spdlog::debug("el: {}", bsoncxx::to_json(document));
        }
        auto insert_result = collection.insert_many(documents);
        assert(insert_result);

    } catch (std::exception &e) {
        spdlog::error("Could not add batch data: {}", e.what());
    }
    // spdlog::debug("BATH RECEIVED: {}", batch_bson);
}

void dbinterface_mongodb::get_all_measurements(std::vector<dbentry_t> &entries, bool onlyUnsynced) {
    auto collection = database1.collection(data_collection);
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
}

void dbinterface_mongodb::get_measurement_batch(std::vector<dbentry_t> &entries, int batchSize, bool onlyUnsynced) {
    auto collection = database1.collection(data_collection);
    auto cursor_all = onlyUnsynced
                              ? collection.find(make_document(kvp("synced", false)), mongocxx::options::find{}.limit(batchSize))
                              : collection.find({}, mongocxx::options::find{}.limit(batchSize));

    // TODO: Refactor for-loop into function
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
}

void dbinterface_mongodb::clear_measurements() {
}

void dbinterface_mongodb::close() {
}

void dbinterface_mongodb::set_synced_flag(const std::string &objid, bool value) {
    auto collection = database1.collection(data_collection);
    auto obj = collection.find_one(make_document(kvp("_id", bsoncxx::oid{objid})));
    if (obj.has_value()) {
        auto id = obj.value().view()["_id"];
        std::string _id_str = std::string{id.get_oid().value.to_string()};
        //        printf("setSyncedFlag | id: %s\n", _id_str.c_str());
        auto update_result = collection.update_one(make_document(kvp("_id", bsoncxx::oid{objid})),
                                                   make_document(kvp("$set", make_document(kvp("synced", value)))));
        assert(update_result);// Acknowledged writes return results.
    } else {
        spdlog::error("setSyncedFlag | No obj found");
    }
}
}// namespace ssphere::db
