#pragma once
#include <vector>
#include <string>
#include <optional>
#include <utility>
#include "models.hpp"

namespace taskflow {
    struct TaskStats {
        int total;
        int completed;
        int remaining;
    };

    class TaskManager {
    private:
        std::vector<Task> _tasks;
        int _next_id = 1;

    public:
        std::pair<std::optional<Task>, std::string> add_task(
            const std::string& title,
            int priority = 2,
            const std::vector<std::string>& tags = {}
        );
        bool complete_task(int task_id);
        bool delete_task(int task_id);
        std::vector<Task> get_all_tasks() const;
        std::vector<Task> get_by_priority(int priority) const;
        std::vector<Task> search_by_title(const std::string& query) const;
        TaskStats get_stats() const;
    };
}
