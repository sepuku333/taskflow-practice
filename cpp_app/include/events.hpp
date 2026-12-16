#pragma once
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>
#include "models.hpp"

namespace taskflow {
    using TaskCallback = std::function<void(const Task&)>;

    class EventBus {
    private:
        std::unordered_map<std::string, std::vector<TaskCallback>> subs_;
    public:
        void subscribe(const std::string& event, TaskCallback cb);
        void emit(const std::string& event, const Task& payload) const;
    };
}
