#pragma once
#include <vector>
#include <stdexcept>
#include "models.hpp"

namespace taskflow {
    class HistoryManager {
    private:
        std::vector<std::vector<Task>> stack_;
    public:
        void push_snapshot(const std::vector<Task>& tasks) { stack_.push_back(tasks); }
        bool can_undo() const { return !stack_.empty(); }
        std::vector<Task> pop_snapshot() {
            if (stack_.empty()) throw std::out_of_range("History is empty");
            auto snap = std::move(stack_.back());
            stack_.pop_back();
            return snap;
        }
    };
}
