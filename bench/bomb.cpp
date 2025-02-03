/**
* @author Simon Zweers
* @brief Unit simulation for stresstesting
*
* C++ stresstesting utility for testing the maximum throughput of the sensorsphere gateway
* Simulates a number of different units.
*/

#include <condition_variable>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <random>
#include <thread>
#include <vector>

constexpr uint32_t REPETITIONS = 5;
constexpr uint32_t NUM_THREADS = 2;

std::atomic loop = true;
std::mutex mut;
std::condition_variable v;

std::string generateRandomMac() {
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

class UnitSimulation {
private:
    std::string mac_;
    std::thread worker;
    volatile bool unitActive = true;
    void work() const {
        std::printf("Unit %s is going to start loggin data\n", mac_.c_str());
        while (unitActive) {
            if (!unitActive) break;
            std::this_thread::sleep_for(std::chrono::seconds(1));
            std::printf("Thread %s says hi\n", mac_.c_str());
        }
    }

public:
    explicit UnitSimulation(std::string mac)
        : mac_{std::move(mac)} {
        std::printf("[%s]\n", mac_.c_str());
    }

    void run() {
        // std::printf("Running...\n");
        unitActive = true;
        worker = std::thread{&UnitSimulation::work, this};
    }

    void stop() {
        unitActive = false;
        worker.join();
        // std::printf("Stopped\n");
    }
};

void test(const uint8_t id) {
}

void sig_handler(int sig) {
    std::printf("Signal %d\n", sig);
    loop = false;
    v.notify_all();
}

int main() {
    signal(SIGINT, sig_handler);
    signal(SIGTERM, sig_handler);

    std::printf("Starting Unit simulation\n");
    std::printf("Press <Ctrl-C> to quit\n");
    srand(time(nullptr));
    std::vector<UnitSimulation> units;
    for (int i = 0; i < NUM_THREADS; ++i) {
        units.push_back(UnitSimulation{generateRandomMac()});
    }

    // START ALL UNITS
    for (auto &unit: units) {
        unit.run();
    }

    // Wait for interrupt signal
    {
        std::unique_lock lm(mut);
        v.wait(lm, [] { return !loop; });
    }

    // STOP ALL UNITS
    for (auto &unit: units) {
        unit.stop();
    }
    return EXIT_SUCCESS;
}