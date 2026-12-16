#include <iostream>
#include <chrono>
#include <memory>
#include <filesystem>
#include "include/storage.hpp"
#include "include/events.hpp"
#include "include/manager.hpp"

int main() {
    namespace fs = std::filesystem;
    fs::path tmp_csv = fs::temp_directory_path() / "bench_cpp.csv";
    fs::remove(tmp_csv);

    taskflow::EventBus bus;
    taskflow::TaskManager mgr(std::make_unique<taskflow::CsvStorage>(tmp_csv.string()), bus, false);

    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 1; i <= 20000; ++i) {
        mgr.add_task("Task #" + std::to_string(i), (i % 4) + 1, {"tag_" + std::to_string(i % 100)});
    }
    for (int i = 1; i <= 10000; ++i) {
        mgr.complete_task(i * 2);
    }
    mgr.flush();
    auto end = std::chrono::high_resolution_clock::now();

    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    std::cout << "C++ O(1) + Batch (20 000 add + 10 000 complete + flush): " << ms << " ms\n";
    fs::remove(tmp_csv);
    return 0;
}
