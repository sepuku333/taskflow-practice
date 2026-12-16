#pragma once
#include <vector>
#include <string>
#include "models.hpp"
#include "logger.hpp"
#include "contracts.hpp"

namespace taskflow {
    struct TaskStats { int total; int completed; int remaining; };
    class TaskManager {
    private:
        std::vector<Task> _tasks;
        int _next_id = 1;
        AppLogger _logger;
        IStorage* _storage = nullptr;
        void sync();
    public:
        explicit TaskManager(IStorage* storage = nullptr, const std::string& log_path = "logs/taskflow.log");
        Task add_task(const std::string& title, int priority = 2, const std::vector<std::string>& tags = {});
        Task complete_task(int task_id);
        void delete_task(int task_id);
        std::vector<Task> get_all_tasks() const;
        std::vector<Task> get_by_priority(int priority) const;
        std::vector<Task> search_by_title(const std::string& query) const;
        TaskStats get_stats() const;
    };
}
