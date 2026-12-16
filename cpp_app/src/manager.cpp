#include "manager.hpp"
#include "validator.hpp"
#include <algorithm>
#include <cctype>

namespace taskflow {
    namespace {
        std::string to_lower_ascii(const std::string& str) {
            std::string res = str;
            std::transform(res.begin(), res.end(), res.begin(),
                           [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            return res;
        }
    }

    std::pair<std::optional<Task>, std::string> TaskManager::add_task(
        const std::string& title,
        int priority,
        const std::vector<std::string>& tags
    ) {
        auto validation = validate_task_data(title, priority, tags);
        if (!validation.is_valid) {
            return {std::nullopt, validation.message};
        }

        size_t first = title.find_first_not_of(" \t\n\r");
        size_t last = title.find_last_not_of(" \t\n\r");
        std::string clean_title = title.substr(first, last - first + 1);

        Task task{_next_id++, clean_title, priority, TaskStatus::NEW, false, tags};
        _tasks.push_back(task);
        return {task, "OK"};
    }

    bool TaskManager::complete_task(int task_id) {
        for (auto& task : _tasks) {
            if (task.id == task_id) {
                task.is_done = true;
                task.status = TaskStatus::DONE;
                return true;
            }
        }
        return false;
    }

    bool TaskManager::delete_task(int task_id) {
        for (auto it = _tasks.begin(); it != _tasks.end(); ++it) {
            if (it->id == task_id) {
                _tasks.erase(it);
                return true;
            }
        }
        return false;
    }

    std::vector<Task> TaskManager::get_all_tasks() const {
        return _tasks;
    }

    std::vector<Task> TaskManager::get_by_priority(int priority) const {
        std::vector<Task> result;
        for (const auto& task : _tasks) {
            if (task.priority == priority) {
                result.push_back(task);
            }
        }
        return result;
    }

    std::vector<Task> TaskManager::search_by_title(const std::string& query) const {
        std::vector<Task> result;
        std::string low_query = to_lower_ascii(query);
        for (const auto& task : _tasks) {
            if (to_lower_ascii(task.title).find(low_query) != std::string::npos) {
                result.push_back(task);
            }
        }
        return result;
    }

    TaskStats TaskManager::get_stats() const {
        int total = static_cast<int>(_tasks.size());
        int completed = 0;
        for (const auto& task : _tasks) {
            if (task.is_done) {
                completed++;
            }
        }
        return {total, completed, total - completed};
    }
}
