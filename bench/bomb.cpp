/**
* @author Simon Zweers
* @brief Unit simulation for stresstesting
*
* C++ stresstesting utility for testing the maximum throughput of the sensorsphere gateway
* Simulates a number of different units.
*/

#include <cstdio>
#include <cstdlib>
#include <functional>
#include <random>
#include <thread>
#include <vector>

constexpr uint32_t REPETITIONS = 5;
constexpr uint32_t NUM_THREADS = 2;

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
    std::string mac;
    std::thread worker;

    void loop() const {
        std::printf("Thread %s is going to say hi %d times\n", mac.c_str(), REPETITIONS);
        for (uint32_t i = 0; i < REPETITIONS; ++i) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
            std::printf("Thread %s says hi\n", mac.c_str());
        }
    }

public:
    explicit UnitSimulation(const std::string &mac)
        : mac(mac) {
        std::printf("[%s]\n", mac.c_str());
    }

    void run() {
        std::printf("Running...\n");
        worker = std::thread{&UnitSimulation::loop, this};
    }

    void stop() {
        worker.join();
        std::printf("Stopped\n");
    }
};

void test(const uint8_t id) {
}

int main() {
    std::printf("Hello world!\n");
    srand(time(nullptr));
    std::vector<UnitSimulation> units;
    for (int i = 0; i < NUM_THREADS; ++i) {
        units.emplace_back(generateRandomMac());
    }

    // START ALL UNITS
    for (auto &unit: units) {
        unit.run();
    }

    // STOP ALL UNITS
    for (auto &unit: units) {
        unit.stop();
    }
    return EXIT_SUCCESS;
}