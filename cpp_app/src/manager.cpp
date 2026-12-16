#include "manager.hpp"
#include "validator.hpp"
#include "exceptions.hpp"
#include <algorithm>
#include <cctype>

namespace taskflow {
    namespace {
        std::string to_lower_ascii(const std::string& str) {
            std::string res = str;
            std::transform(res.begin(), res.end(), res.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            return res;
        }
    }
    TaskManager::TaskManager(IStorage* storage, const std::string& log_path) : _logger(log_path), _storage(storage) {
        if (_storage) _tasks = _storage->load_all();
        int max_id = 0;
        for (const auto& t : _tasks) if (t.id > max_id) max_id = t.id;
        _next_id = max_id + 1;
    }
    void TaskManager::sync() { if (_storage) _storage->save_all(_tasks); }
    Task TaskManager::add_task(const std::string& title, int priority, const std::vector<std::string>& tags) {
        try { validate_task_data(title, priority, tags); }
        catch (const ValidationError& e) { _logger.warning("TaskManager", e.what()); throw; }
        size_t first = title.find_first_not_of(" \t\n\r");
        size_t last = title.find_last_not_of(" \t\n\r");
        Task task{_next_id++, title.substr(first, last - first + 1), priority, TaskStatus::NEW, false, tags};
        _tasks.push_back(task);
        sync();
        _logger.info("TaskManager", "Created task #" + std::to_string(task.id));
        return task;
    }
    Task TaskManager::complete_task(int task_id) {
        for (auto& task : _tasks) if (task.id == task_id) { task.is_done = true; task.status = TaskStatus::DONE; sync(); return task; }
        throw TaskNotFoundError("Task not found");
    }
    void TaskManager::delete_task(int task_id) {
        for (auto it = _tasks.begin(); it != _tasks.end(); ++it) if (it->id == task_id) { _tasks.erase(it); sync(); return; }
        throw TaskNotFoundError("Task not found");
    }
    std::vector<Task> TaskManager::get_all_tasks() const { return _tasks; }
    std::vector<Task> TaskManager::get_by_priority(int priority) const {
        std::vector<Task> res;
        for (const auto& t : _tasks) if (t.priority == priority) res.push_back(t);
        return res;
    }
    std::vector<Task> TaskManager::search_by_title(const std::string& query) const {
        std::vector<Task> res;
        std::string q = to_lower_ascii(query);
        for (const auto& t : _tasks) if (to_lower_ascii(t.title).find(q) != std::string::npos) res.push_back(t);
        return res;
    }
    TaskStats TaskManager::get_stats() const {
        int comp = 0;
        for (const auto& t : _tasks) if (t.is_done) comp++;
        return {static_cast<int>(_tasks.size()), comp, static_cast<int>(_tasks.size()) - comp};
    }
}
