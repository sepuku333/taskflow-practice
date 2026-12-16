#pragma once
#include <vector>
#include <string>
#include <memory>
#include <unordered_map>
#include <unordered_set>
#include "models.hpp"
#include "contracts.hpp"
#include "events.hpp"

namespace taskflow {
    struct TaskStats { int total; int completed; int remaining; };

    class TaskManager {
    private:
        std::unordered_map<int, Task> _tasks_by_id;
        std::unordered_map<std::string, std::unordered_set<int>> _tag_index;
        std::vector<int> _order;
        int _next_id = 1;
        std::unique_ptr<IStorage> _storage;
        EventBus& _bus;
        bool _auto_save = true;
        bool _dirty = false;
        void mark_dirty();

    public:
        TaskManager(std::unique_ptr<IStorage> storage, EventBus& bus, bool auto_save = true);
        Task add_task(const std::string& title, int priority = 2, const std::vector<std::string>& tags = {});
        Task complete_task(int task_id);
        Task delete_task(int task_id);
        std::vector<Task> get_all_tasks() const;
        std::vector<Task> get_by_priority(int priority) const;
        std::vector<Task> get_by_tag(const std::string& tag) const;
        std::vector<Task> search_by_title(const std::string& query) const;
        TaskStats get_stats() const;
        void save_now();
        void flush();
    };
}
