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
    TaskManager::TaskManager(const std::string& log_path) : _logger(log_path) {}
    Task TaskManager::add_task(const std::string& title, int priority, const std::vector<std::string>& tags) {
        try { validate_task_data(title, priority, tags); }
        catch (const ValidationError& e) { _logger.warning("TaskManager", std::string("Ошибка валидации: ") + e.what()); throw; }
        size_t first = title.find_first_not_of(" \t\n\r");
        size_t last = title.find_last_not_of(" \t\n\r");
        Task task{_next_id++, title.substr(first, last - first + 1), priority, TaskStatus::NEW, false, tags};
        _tasks.push_back(task);
        _logger.info("TaskManager", "Создана задача #" + std::to_string(task.id));
        return task;
    }
    Task TaskManager::complete_task(int task_id) {
        for (auto& task : _tasks) {
            if (task.id == task_id) { task.is_done = true; task.status = TaskStatus::DONE; _logger.info("TaskManager", "Задача #" + std::to_string(task_id) + " выполнена"); return task; }
        }
        _logger.warning("TaskManager", "Задача не найдена #" + std::to_string(task_id));
        throw TaskNotFoundError("Задача #" + std::to_string(task_id) + " не найдена");
    }
    void TaskManager::delete_task(int task_id) {
        for (auto it = _tasks.begin(); it != _tasks.end(); ++it) {
            if (it->id == task_id) { _tasks.erase(it); _logger.info("TaskManager", "Удалена задача #" + std::to_string(task_id)); return; }
        }
        _logger.warning("TaskManager", "Задача не найдена #" + std::to_string(task_id));
        throw TaskNotFoundError("Задача #" + std::to_string(task_id) + " не найдена");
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
