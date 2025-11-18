/**
* @author Simon Zweers
* @brief Unit simulation for stresstesting
*
* C++ stresstesting utility for testing the maximum throughput of the sensorsphere gateway
* Simulates a number of different units.
*/

#include <condition_variable>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <thread>
#include <vector>

#include "mqtt/client.h"
#include "nlohmann/json.hpp"
#include "spdlog/spdlog.h"

using json = nlohmann::json;

constexpr uint32_t REPETITIONS = 5;
constexpr uint32_t NUM_THREADS = 2;

typedef struct {
    uint32_t numUnits = 1;
    uint32_t frequecy = 10;
    std::string host = "localhost";
    bool batch = false;
} CliOpts;

std::atomic loop = true;
std::mutex mut;
std::condition_variable v;

std::string generate_random_mac() {
    std::string mac = std::string{"FF:FF:FF:FF"};
    //generate single parts of mac
    for (uint32_t i = 0; i < 2; ++i) {
        // Generate 2 chars
        mac += ":";
        char c[3] = {};
        sprintf(c, "%02X", rand() & 0xFF);
        mac += std::string{c};
    }
    return mac;
}

int rand_int(const int min, const int max) {
    return rand() % (max - min + 1) + min;
}

class user_callback : public virtual mqtt::callback {
    void connected(const mqtt::string &cause) override {}

    void connection_lost(const std::string &cause) override {}

    void delivery_complete(mqtt::delivery_token_ptr tok) override {}
};

class UnitSimulation {
private:
    std::string mac_;
    uint32_t frequency_;
    float_t delay_;
    std::string host_;
    uint64_t msg_count_ = 0;
    uint32_t batch_size_max = 10;

    std::thread worker_;
    volatile bool unit_active_ = true;

    json gen_json(std::string mac_) {
        json j;
        j["mac"] = mac_;
        j["data"]["sensor"] = "ENV3";
        j["data"]["measurements"]["t"] = rand_int(1, 3000);
        j["data"]["measurements"]["aX"] = rand_int(1, 4000);
        j["data"]["measurements"]["aY"] = rand_int(1, 4000);
        j["data"]["measurements"]["aZ"] = rand_int(1, 4000);
        j["data"]["measurements"]["gX"] = rand_int(1, 4000);
        j["data"]["measurements"]["gY"] = rand_int(1, 4000);
        j["data"]["measurements"]["gZ"] = rand_int(1, 4000);
        j["data"]["measurements"]["tmp"] = rand_int(1, 10000);
        j["data"]["measurements"]["tmp"] = rand_int(1, 10000);
        j["sensorType"] = "HELP";
        return j;
    }

    void work() {
        using namespace std::chrono;
        spdlog::info("Unit {} is going to start loggin data", mac_.c_str());
        spdlog::info("At f = {}, T = {}", frequency_, delay_);

        const duration<float> delayTime(delay_);
        const auto delayTimeCast =
            duration_cast<steady_clock::duration>(delayTime);
        auto delay_timepoint = steady_clock::now();

        std::string topic = "data/" + mac_ + "/sendBatch";
        json j;

        std::shared_ptr<mqtt::client> cli_ =
            std::make_shared<mqtt::client>(host_, "bomb_" + mac_);
        mqtt::connect_options conn_opts;
        conn_opts.set_keep_alive_interval(20);
        conn_opts.set_clean_session(true);

        user_callback cb;
        cli_->set_callback(cb);

        try {
            cli_->connect(conn_opts);
        } catch (mqtt::exception &e) {
            spdlog::error("MQTT exception occured: {}", e.what());
            loop = false;
            v.notify_all();
            return;
        }

        while (loop) {
            // if (!unitActive) break;
            delay_timepoint += delayTimeCast * batch_size_max;

            j["batch"] = json::array();
            for (uint32_t i = 0; i < batch_size_max; i++) {
                j["batch"].push_back(gen_json(mac_));
            }
            spdlog::info("json: {}", j.dump());
            auto pubmsg = mqtt::make_message(topic, j.dump());
            cli_->publish(pubmsg);

            std::this_thread::sleep_until(delay_timepoint);
            msg_count_++;
            j["batch"].empty();
            // std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    }

    void work_single_msg() {}

public:
    explicit UnitSimulation(
        std::string mac,
        const uint32_t frequency,
        std::string &host
    ) : mac_{std::move(mac)}, frequency_{frequency}, host_{host} {
        spdlog::info("[{}]", mac_.c_str());
        delay_ = 1.0f / frequency;
    }

    void run() {
        // spdlog::info("Running...\n");
        unit_active_ = true;
        worker_ = std::thread{&UnitSimulation::work, this};
    }

    void stop() {
        unit_active_ = false;
        spdlog::info("[{}] sent {} messages", mac_.c_str(), msg_count_);
        worker_.join();
        // spdlog::info("Stopped\n");
    }

    [[nodiscard]] uint64_t get_message_count() const { return msg_count_; }
};

void sig_handler(int sig) {
    spdlog::info("Signal {}\n", sig);
    loop = false;
    v.notify_all();
}

int getopts(int argc, char **argv, CliOpts &opts);

int main(int argc, char **argv) {
    signal(SIGINT, sig_handler);
    signal(SIGTERM, sig_handler);
    CliOpts cli_opts;
    if (const int ret = getopts(argc, argv, cli_opts); ret) return EXIT_FAILURE;
    spdlog::info("Number of units: {}", cli_opts.numUnits);
    spdlog::info("Frequency: {}", cli_opts.frequecy);
    spdlog::info("Host: {}", cli_opts.host);
    spdlog::info("Starting Unit simulation");
    spdlog::info("Press <Ctrl-C> to quit");
    srand(time(nullptr));

    std::vector<UnitSimulation> units;
    for (int i = 0; i < cli_opts.numUnits; ++i) {
        units.push_back(
            UnitSimulation{
                generate_random_mac(),
                cli_opts.frequecy,
                cli_opts.host
            }
        );
    }

    // START ALL UNITS
    for (auto &unit: units) { unit.run(); }

    // Wait for interrupt signal
    {
        std::unique_lock lm(mut);
        v.wait(lm, [] { return !loop; });
    }

    // STOP ALL UNITS
    uint64_t sum = 0;
    for (auto &unit: units) {
        unit.stop();
        sum += unit.get_message_count();
    }
    spdlog::info("Total message count: {}", sum);

    // TODO: count all sent messages
    return EXIT_SUCCESS;
}

int getopts(int argc, char **argv, CliOpts &opts) {
    int c;

    opterr = 0;
    while ((c = getopt(argc, argv, "n:f:h:b")) != -1) {
        switch (c) {
            case 'n':
                opts.numUnits = std::atoi(optarg);
                break;
            case 'f':
                opts.frequecy = std::atoi(optarg);
                break;
            case 'h':
                opts.host = std::string{optarg};
                break;
            case 'b':
                opts.batch = true;
                break;
            case '?':
                if (optopt == 'n' || optopt == 'f')
                    fprintf(
                        stderr,
                        "Option -%c requires an argument.\n",
                        optopt
                    );
                else if (isprint(optopt))
                    fprintf(stderr, "Unknown option `-%c'.\n", optopt);
                else
                    fprintf(
                        stderr,
                        "Unknown option character `\\x%x'.\n",
                        optopt
                    );
                return 1;
                break;
            default:
                return 1;
                break;
        }
    }
    return 0;
}
