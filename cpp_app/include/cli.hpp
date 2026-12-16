#pragma once
#include <string>
#include <sstream>
#include <functional>
#include <unordered_map>
#include "manager.hpp"

namespace taskflow {
    /**
     * @brief Консольный контроллер с таблицей диспетчеризации команд.
     */
    class CLIController {
    private:
        TaskManager& manager_;
        std::unordered_map<std::string, std::function<bool(std::istringstream&)>> commands_;

        void init_commands();
        void print_tasks(const std::vector<Task>& tasks) const;
        bool cmd_add(std::istringstream& iss);
        bool cmd_list(std::istringstream& iss);
        bool cmd_done(std::istringstream& iss);
        bool cmd_del(std::istringstream& iss);
        bool cmd_stats(std::istringstream& iss);
        bool cmd_filter(std::istringstream& iss);

    public:
        explicit CLIController(TaskManager& manager);
        bool handle_command(const std::string& line);
        void run();
    };
}
