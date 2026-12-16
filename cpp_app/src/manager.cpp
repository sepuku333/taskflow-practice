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

    TaskManager::TaskManager(std::unique_ptr<IStorage> storage, EventBus& bus, bool auto_save)
        : _storage(std::move(storage)), _bus(bus), _auto_save(auto_save) {
        if (_storage) {
            for (const auto& t : _storage->load_all()) {
                _tasks_by_id[t.id] = t;
                _order.push_back(t.id);
                for (const auto& tag : t.tags) _tag_index[tag].insert(t.id);
                if (t.id >= _next_id) _next_id = t.id + 1;
            }
        }
    }

    void TaskManager::mark_dirty() {
        _dirty = true;
        if (_auto_save) flush();
    }

    void TaskManager::save_now() {
        if (_storage) {
            _storage->save_all(get_all_tasks());
            _dirty = false;
        }
    }

    void TaskManager::flush() {
        if (_dirty) save_now();
    }

    Task TaskManager::add_task(const std::string& title, int priority, const std::vector<std::string>& tags) {
        validate_task_data(title, priority, tags);
        size_t first = title.find_first_not_of(" \t\n\r");
        size_t last = title.find_last_not_of(" \t\n\r");
        Task task{_next_id++, title.substr(first, last - first + 1), priority, TaskStatus::NEW, false, tags};
        _tasks_by_id[task.id] = task;
        _order.push_back(task.id);
        for (const auto& tag : task.tags) _tag_index[tag].insert(task.id);
        mark_dirty();
        _bus.emit("task_added", task);
        return task;
    }

    Task TaskManager::complete_task(int task_id) {
        auto it = _tasks_by_id.find(task_id);
        if (it == _tasks_by_id.end()) throw TaskNotFoundError("Задача #" + std::to_string(task_id) + " не найдена");
        it->second.is_done = true;
        it->second.status = TaskStatus::DONE;
        mark_dirty();
        _bus.emit("task_completed", it->second);
        return it->second;
    }

    Task TaskManager::delete_task(int task_id) {
        auto it = _tasks_by_id.find(task_id);
        if (it == _tasks_by_id.end()) throw TaskNotFoundError("Задача #" + std::to_string(task_id) + " не найдена");
        Task removed = it->second;
        for (const auto& tag : removed.tags) {
            auto tit = _tag_index.find(tag);
            if (tit != _tag_index.end()) {
                tit->second.erase(task_id);
                if (tit->second.empty()) _tag_index.erase(tit);
            }
        }
        _tasks_by_id.erase(it);
        _order.erase(std::remove(_order.begin(), _order.end(), task_id), _order.end());
        mark_dirty();
        _bus.emit("task_deleted", removed);
        return removed;
    }

    std::vector<Task> TaskManager::get_all_tasks() const {
        std::vector<Task> res;
        res.reserve(_order.size());
        for (int id : _order) {
            auto it = _tasks_by_id.find(id);
            if (it != _tasks_by_id.end()) res.push_back(it->second);
        }
        return res;
    }

    std::vector<Task> TaskManager::get_by_priority(int priority) const {
        std::vector<Task> res;
        for (const auto& [id, t] : _tasks_by_id) if (t.priority == priority) res.push_back(t);
        return res;
    }

    std::vector<Task> TaskManager::get_by_tag(const std::string& tag) const {
        std::vector<Task> res;
        auto tit = _tag_index.find(tag);
        if (tit != _tag_index.end()) {
            for (int id : tit->second) {
                auto it = _tasks_by_id.find(id);
                if (it != _tasks_by_id.end()) res.push_back(it->second);
            }
        }
        return res;
    }

    std::vector<Task> TaskManager::search_by_title(const std::string& query) const {
        std::vector<Task> res;
        std::string q = to_lower_ascii(query);
        for (const auto& [id, t] : _tasks_by_id) if (to_lower_ascii(t.title).find(q) != std::string::npos) res.push_back(t);
        return res;
    }

    TaskStats TaskManager::get_stats() const {
        int comp = 0;
        for (const auto& [id, t] : _tasks_by_id) if (t.is_done) comp++;
        int total = static_cast<int>(_tasks_by_id.size());
        return {total, comp, total - comp};
    }
}
