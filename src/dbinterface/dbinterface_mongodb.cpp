
#include "dbinterface_mongodb.hpp"
#include "bsoncxx/builder/basic/document.hpp"
#include "mongocxx/exception/exception-fwd.hpp"
#include "spdlog/spdlog.h"
#include <chrono>
#include <cassert>


using bsoncxx::type;
using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::make_document;
using json = nlohmann::json;
using namespace std::chrono;

namespace ssphere::db {

const std::string batch_key = "batch";

dbinterface_mongodb::dbinterface_mongodb(
    const std::string &conn_str,
    const std::string &databaseName,
    const std::string &collectionName
)
    : database_name(databaseName), data_collection(collectionName),
      conn_str(conn_str) {}

bool dbinterface_mongodb::init_db() {
    spdlog::info("Connecting to mongodb: {}", conn_str);
    try {
        client = mongocxx::client(mongocxx::uri{this->conn_str});
        auto admin = client["admin"];
        admin.run_command(bsoncxx::from_json(R"({ "ping": 1 })"));
    } catch (const mongocxx::exception &e) {
        spdlog::error(
            "Could NOT connect to mongodb: {}, {}",
            conn_str,
            e.what()
        );
        return false;
    }
    spdlog::info("Connected to mongodb uri: {}", conn_str);
    database1 = std::move(client.database(database_name));
    spdlog::info(
        "Created dbinterface_mongodb | database = {}",
        database1.name()
    );
    return true;
}

void dbinterface_mongodb::add_data(
    const std::string &topic,
    const std::string &data
) {
    auto collection = database1.collection(data_collection);
    bsoncxx::view_or_value<bsoncxx::document::view, bsoncxx::document::value>
        document = bsoncxx::document::value(nullptr, 0, nullptr);
    try {
        auto data_document = bsoncxx::from_json(data);
        bsoncxx::types::b_date date(system_clock::now());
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

void dbinterface_mongodb::add_batch_data(
    const std::string &topic,
    const json &data
) {
    // TODO: optimize maybe with write_bulk?

    auto collection = database1.collection(data_collection);
    auto bson = json::to_bson(data);
    // https://stackoverflow.com/questions/2923272/how-to-convert-vector-to-array
    uint8_t *a = &bson[0];
    // https://mongocxx.org/api/mongocxx-4.0.0/topic-bsoncxx-examples-bson-documents.html
    try {
        bsoncxx::document::view doc{a, bson.size()};
        // Units publish {"mac":..., "data":[{...,"measurements":{...},"sensorType":"main"}]}
        // (legacy payloads used "batch")
        auto batch_elem = doc["data"].type() == bsoncxx::type::k_array
                              ? doc["data"]
                              : doc["batch"];
        auto batch_bson = batch_elem.get_array().value;

		spdlog::debug("el: {}", bsoncxx::to_json(batch_bson));
        // optional: read "mac" if needed
        std::string mac;
        auto mac_elem = doc["mac"];
        if (mac_elem && mac_elem.type() == bsoncxx::type::k_utf8) {
            mac = std::string(mac_elem.get_string().value); // convert string_view → string
        }

        bsoncxx::types::b_date date(system_clock::now());
        std::vector<bsoncxx::document::value> documents;
        for (auto &el: batch_bson) {
            auto el_doc = el.get_document().value;
            auto measurements_elem =
                el_doc["measurements"].type() == bsoncxx::type::k_document
                    ? el_doc["measurements"]
                    : el_doc["data"];
            documents.emplace_back(make_document(
                kvp("topic", topic),
                kvp("mac", mac),
                kvp("data", measurements_elem.get_document().value),
                kvp("sensorType", el_doc["sensorType"].get_string().value),
                kvp("synced", false),
                kvp("timestamp", date)
            ));

            // spdlog::debug("el: {}", bsoncxx::to_json(el_doc));
        }
        auto insert_result = collection.insert_many(documents);
        assert(insert_result);

    } catch (std::exception &e) {
        spdlog::error("Could not add batch data: {}", e.what());
    }
    // spdlog::debug("BATH RECEIVED: {}", batch_bson);
}

void dbinterface_mongodb::get_all_measurements(
    std::vector<dbentry_t> &entries,
    bool onlyUnsynced
) {
    auto collection = database1.collection(data_collection);
    auto cursor_all = onlyUnsynced
                          ? collection.find(make_document(kvp("synced", false)))
                          : collection.find({});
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
            dbentry.data =
                std::string(bsoncxx::to_json(data.get_document().view()));
        }
        if (_id && _id.type() == type::k_oid) {
            dbentry.id = _id.get_oid().value.to_string();
        }
        entries.push_back(dbentry);
    }
}

void dbinterface_mongodb::get_measurement_batch(
    std::vector<dbentry_t> &entries,
    int batchSize,
    bool onlyUnsynced
) {
    auto collection = database1.collection(data_collection);
    auto cursor_all =
        onlyUnsynced
            ? collection.find(
                  make_document(kvp("synced", false)),
                  mongocxx::options::find{}.limit(batchSize)
              )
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
            dbentry.data =
                std::string(bsoncxx::to_json(data.get_document().view()));
        }
        if (_id && _id.type() == type::k_oid) {
            dbentry.id = _id.get_oid().value.to_string();
        }
        entries.push_back(dbentry);
    }
}

void dbinterface_mongodb::clear_measurements() {}

void dbinterface_mongodb::create_unit(const std::string &mac) {
	assert(!mac.empty());
    auto collection = database1.collection(unit_collection);
    try {
        bsoncxx::types::b_date date(system_clock::now());
        // "last_seen" not needed? -> already done in "update_unit_data"
        auto unit_doc = make_document(kvp("_id", mac), kvp("last_seen", date));
        auto result = collection.insert_one(unit_doc.view());
        assert(result);
        auto doc_id = result->inserted_id();
        assert(std::string{doc_id.get_string()} == mac);
    } catch (const mongocxx::exception &e) {
        spdlog::error(
            "dbinterface_mongodb::create_unit | A Mongodb Error ocurred: {}",
            e.what()
        );
    }
}

void dbinterface_mongodb::update_unit_data(
    const std::string &mac,
    const uint32_t percentage,
    const system_clock::time_point last_seen,
    const std::string firmware
) {
    auto collection = database1.collection(unit_collection);
    try {
        mongocxx::options::update opts;
        opts.upsert(true);
        bsoncxx::types::b_date bson_last_seen{last_seen};
        auto update_result =
            update_one(collection, opts, mac, "battery", (int) percentage);
            update_one(collection, opts, mac, "last_seen", bson_last_seen);
            update_one(collection, opts, mac, "firmware", firmware);
    } catch (const mongocxx::exception &e) {
        spdlog::error(
            "dbinterface_mongodb::update_unit_data | A Mongodb Error ocurred: {}",
            e.what()
        );
    }
}

std::tuple<time_point<system_clock>, int, std::string> dbinterface_mongodb::get_unit_data(const std::string &mac) {
    auto collection = database1.collection(unit_collection);
    auto obj = collection.find_one(make_document(kvp("_id", mac)));
    time_point<system_clock> last_seen_tp;
    int battery_percentage = 0;
    std::string firmware_out = "unknown";
    try {
        auto doc = obj.value().view();
        bsoncxx::document::element last_seen = doc["last_seen"];
        // std::chrono::time_point<std::chrono::system_clock> last_seen = doc["last_seen"];
        bsoncxx::document::element battery = doc["battery"];
        bsoncxx::document::element firmware_in = doc["firmware"];
        if (last_seen && last_seen.type() == type::k_date) {
            bsoncxx::types::b_date bson_last_seen = last_seen.get_date();
            // Convert to chrono::time_point
            milliseconds ms_since_epoch{ bson_last_seen.to_int64() };
            last_seen_tp = time_point<system_clock>{ ms_since_epoch };

            // millis = last_seen.get_date().to_int64();
            // spdlog::debug("last_seen (epoch ms): {}", millis);
        }
        if (battery && battery.type() == type::k_int32) {
            battery_percentage = battery.get_int32().value;
            spdlog::debug("battery: {}", battery_percentage);
        }
        if (firmware_in && firmware_in.type() == type::k_string) {
            // std::string{firmware.get_string().value};
            firmware_out = std::string{firmware_in.get_string().value};
            spdlog::debug("firmware: {}", std::string{firmware_in.get_string().value});
        }
    } catch (const mongocxx::exception &e) {
        spdlog::error(
            "dbinterface_mongodb::get_unit_data | A Mongodb Error ocurred: {}",
            e.what()
        );
    }
    return std::make_tuple(last_seen_tp, battery_percentage, firmware_out);
    // return std::make_tuple(millis, battery_percentage, std::string{firmware.get_string().value});

}

void dbinterface_mongodb::close() {}

void dbinterface_mongodb::set_synced_flag(
    const std::string &objid,
    bool value
) {
    auto collection = database1.collection(data_collection);
    auto obj =
        collection.find_one(make_document(kvp("_id", bsoncxx::oid{objid})));
    if (obj.has_value()) {
        auto id = obj.value().view()["_id"];
        std::string _id_str = std::string{id.get_oid().value.to_string()};
        //        printf("setSyncedFlag | id: %s\n", _id_str.c_str());
        auto update_result = collection.update_one(
            make_document(kvp("_id", bsoncxx::oid{objid})),
            make_document(kvp("$set", make_document(kvp("synced", value))))
        );
        assert(update_result);// Acknowledged writes return results.
    } else {
        spdlog::error("setSyncedFlag | No obj found");
    }
}
}// namespace ssphere::db
