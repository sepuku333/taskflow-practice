#pragma once
#include <vector>
#include <string>
#include "contracts.hpp"

namespace taskflow {
    class StubTaskManager : public ITaskManager {
    public:
        Task create_task(const std::string& title, int priority) override {
            return Task{1, title, priority, TaskStatus::NEW, false};
        }

        std::vector<Task> get_all_tasks() override {
            return {
                Task{1, "Изучить контракты", static_cast<int>(Priority::HIGH), TaskStatus::IN_PROGRESS, false},
                Task{2, "Написать заглушки", static_cast<int>(Priority::MEDIUM), TaskStatus::DONE, true}
            };
        }

        bool update_task(int task_id, bool is_done) override {
            (void)task_id;
            (void)is_done;
            return true;
        }

        bool delete_task(int task_id) override {
            (void)task_id;
            return true;
        }
    };
}
