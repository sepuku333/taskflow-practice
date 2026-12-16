#pragma once
#include <vector>
#include <string>
#include <optional>
#include "models.hpp"

namespace taskflow {
    class IStorage {
    public:
        virtual ~IStorage() = default;
        virtual bool save_all(const std::vector<Task>& tasks) = 0;
        virtual std::vector<Task> load_all() = 0;
        virtual std::optional<Task> find_by_id(int task_id) = 0;
    };

    class ITaskManager {
    public:
        virtual ~ITaskManager() = default;
        virtual Task create_task(const std::string& title, int priority) = 0;
        virtual std::vector<Task> get_all_tasks() = 0;
        virtual std::vector<Task> filter_by_tag(const std::string& tag) = 0;
        virtual bool update_task(int task_id, bool is_done) = 0;
        virtual bool delete_task(int task_id) = 0;
    };
}
