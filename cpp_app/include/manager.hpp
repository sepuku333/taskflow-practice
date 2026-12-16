#pragma once
#include <vector>
#include <string>
#include <memory>
#include "models.hpp"
#include "contracts.hpp"
#include "events.hpp"

namespace taskflow {
    struct TaskStats { int total; int completed; int remaining; };

    class TaskManager {
    private:
        std::vector<Task> _tasks;
        int _next_id = 1;
        std::unique_ptr<IStorage> _storage;
        EventBus& _bus;

    public:
        TaskManager(std::unique_ptr<IStorage> storage, EventBus& bus);
        Task add_task(const std::string& title, int priority = 2, const std::vector<std::string>& tags = {});
        Task complete_task(int task_id);
        Task delete_task(int task_id);
        std::vector<Task> get_all_tasks() const;
        std::vector<Task> get_by_priority(int priority) const;
        std::vector<Task> search_by_title(const std::string& query) const;
        TaskStats get_stats() const;
        void save_now();
    };
}
