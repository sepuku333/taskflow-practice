#include <cassert>
#include <iostream>
#include <memory>
#include <vector>
#include <optional>
#include <filesystem>
#include <fstream>
#include "manager.hpp"
#include "storage.hpp"
#include "validator.hpp"
#include "exceptions.hpp"

class MockStorage : public taskflow::IStorage {
public:
    std::vector<taskflow::Task> mem;
    bool simulate_io_error = false;

    bool save_all(const std::vector<taskflow::Task>& t) override {
        if (simulate_io_error) throw taskflow::StorageError("Simulated disk failure");
        mem = t;
        return true;
    }
    std::vector<taskflow::Task> load_all() override { return mem; }
    std::optional<taskflow::Task> find_by_id(int task_id) override {
        for (const auto& item : mem) if (item.id == task_id) return item;
        return std::nullopt;
    }
};

void test_validator_rejects_short_title() {
    bool thrown = false;
    try { taskflow::validate_task_data("  ", 2); }
    catch (const taskflow::ValidationError&) { thrown = true; }
    assert(thrown && "Expected ValidationError for blank title");
}

void test_validator_rejects_bad_priority() {
    bool thrown = false;
    try { taskflow::validate_task_data("Valid title", 0); }
    catch (const taskflow::ValidationError&) { thrown = true; }
    assert(thrown && "Expected ValidationError for priority 0");
}

void test_add_and_get_all_tasks() {
    taskflow::EventBus bus;
    taskflow::TaskManager mgr(std::make_unique<MockStorage>(), bus);
    auto t = mgr.add_task("Write C++ tests", 3, {"qa"});
    assert(t.id == 1);
    assert(mgr.get_all_tasks().size() == 1);
}

void test_complete_task_updates_flag() {
    taskflow::EventBus bus;
    taskflow::TaskManager mgr(std::make_unique<MockStorage>(), bus);
    auto t = mgr.add_task("Finish task", 2);
    auto done = mgr.complete_task(t.id);
    assert(done.is_done == true);
}

void test_complete_nonexistent_throws() {
    taskflow::EventBus bus;
    taskflow::TaskManager mgr(std::make_unique<MockStorage>(), bus);
    bool thrown = false;
    try { mgr.complete_task(999); }
    catch (const taskflow::TaskNotFoundError&) { thrown = true; }
    assert(thrown && "Expected TaskNotFoundError");
}

void test_delete_task_and_missing_id() {
    taskflow::EventBus bus;
    taskflow::TaskManager mgr(std::make_unique<MockStorage>(), bus);
    auto t = mgr.add_task("Temp task", 1);
    mgr.delete_task(t.id);
    assert(mgr.get_all_tasks().empty());

    bool thrown = false;
    try { mgr.delete_task(-5); }
    catch (const taskflow::TaskNotFoundError&) { thrown = true; }
    assert(thrown && "Expected TaskNotFoundError on negative ID");
}

void test_filter_and_stats() {
    taskflow::EventBus bus;
    taskflow::TaskManager mgr(std::make_unique<MockStorage>(), bus);
    auto t1 = mgr.add_task("Alpha", 4);
    mgr.add_task("Beta", 2);
    mgr.complete_task(t1.id);

    assert(mgr.get_by_priority(4).size() == 1);
    auto st = mgr.get_stats();
    assert(st.total == 2 && st.completed == 1 && st.remaining == 1);
}

void test_mock_storage_io_error() {
    auto mock = std::make_unique<MockStorage>();
    MockStorage* raw = mock.get();
    taskflow::EventBus bus;
    taskflow::TaskManager mgr(std::move(mock), bus);
    bus.subscribe("task_added", [&](const taskflow::Task&) { mgr.save_now(); });

    raw->simulate_io_error = true;
    bool thrown = false;
    try { mgr.add_task("Trigger save error", 2); }
    catch (const taskflow::StorageError&) { thrown = true; }
    assert(thrown && "Expected StorageError on simulated failure");
}

void test_csv_storage_integration_temp_file() {
    namespace fs = std::filesystem;
    fs::path tmp_file = fs::temp_directory_path() / "taskflow_test_day7.csv";
    fs::remove(tmp_file);

    {
        taskflow::EventBus bus;
        taskflow::TaskManager mgr(std::make_unique<taskflow::CsvStorage>(tmp_file.string()), bus);
        bus.subscribe("task_added", [&](const taskflow::Task&) { mgr.save_now(); });
        mgr.add_task("Semi;colon task", 3);
    }
    {
        taskflow::CsvStorage reader(tmp_file.string());
        auto loaded = reader.load_all();
        assert(loaded.size() == 1);
        assert(loaded[0].title == "Semi;colon task");
    }
    fs::remove(tmp_file);
}

int main() {
    test_validator_rejects_short_title();
    test_validator_rejects_bad_priority();
    test_add_and_get_all_tasks();
    test_complete_task_updates_flag();
    test_complete_nonexistent_throws();
    test_delete_task_and_missing_id();
    test_filter_and_stats();
    test_mock_storage_io_error();
    test_csv_storage_integration_temp_file();
    std::cout << "All 9 C++ unit & integration tests passed!\n";
    return 0;
}
