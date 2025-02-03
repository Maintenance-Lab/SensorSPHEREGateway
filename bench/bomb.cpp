/**
* @author Simon Zweers
* @brief Unit simulation for stresstesting
*
* C++ stresstesting utility for testing the maximum throughput of the sensorsphere gateway
* Simulates a number of different units.
*/

#include <cstdio>
#include <cstdlib>
#include <thread>
#include <vector>

constexpr uint32_t REPETITIONS = 5;
constexpr uint32_t NUM_THREADS = 3;

void test(const uint8_t id) {
    std::printf("Thread %d is going to say hi %d times\n", id, REPETITIONS);
    for (uint32_t i = 0; i < REPETITIONS; ++i) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        std::printf("Thread %d says hi\n", id);
    }
}

int main() {
    std::printf("Hello world!\n");

    std::vector<std::thread> threads;
    for (int i = 0; i < NUM_THREADS; ++i) {
        threads.emplace_back(test, i);
    }

    for (auto& thread : threads) {
        thread.join();
    }
    return EXIT_SUCCESS;
}