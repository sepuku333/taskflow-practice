#pragma once
#include <string>
#include "manager.hpp"

namespace taskflow {
    class CLIController {
    private:
        TaskManager& manager_;
        void print_tasks(const std::vector<Task>& tasks) const;
    public:
        explicit CLIController(TaskManager& manager);
        bool handle_command(const std::string& line);
        void run();
    };
}
