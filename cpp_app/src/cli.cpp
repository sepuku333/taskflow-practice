#include "cli.hpp"
#include "analytics.hpp"
#include "exceptions.hpp"
#include <iostream>

namespace taskflow {
    CLIController::CLIController(TaskManager& manager) : manager_(manager) {
        init_commands();
    }

    void CLIController::init_commands() {
        commands_["exit"] = [](std::istringstream&) { return false; };
        commands_["list"] = [this](std::istringstream& iss) { return cmd_list(iss); };
        commands_["stats"] = [this](std::istringstream& iss) { return cmd_stats(iss); };
        commands_["add"] = [this](std::istringstream& iss) { return cmd_add(iss); };
        commands_["done"] = [this](std::istringstream& iss) { return cmd_done(iss); };
        commands_["del"] = [this](std::istringstream& iss) { return cmd_del(iss); };
        commands_["filter"] = [this](std::istringstream& iss) { return cmd_filter(iss); };
        commands_["report"] = [this](std::istringstream& iss) { return cmd_report(iss); };
    }

    void CLIController::print_tasks(const std::vector<Task>& tasks) const {
        if (tasks.empty()) {
            std::cout << "Список задач пуст.\n";
            return;
        }
        for (const auto& t : tasks) {
            std::cout << "#" << t.id << " [" << (t.is_done ? "x" : " ") << "] (P" << t.priority << ") " << t.title << "\n";
        }
    }

    bool CLIController::cmd_add(std::istringstream& iss) {
        std::string title;
        std::getline(iss >> std::ws, title);
        auto t = manager_.add_task(title, 2);
        std::cout << "Added #" << t.id << "\n";
        return true;
    }

    bool CLIController::cmd_list(std::istringstream&) {
        print_tasks(manager_.get_all_tasks());
        return true;
    }

    bool CLIController::cmd_done(std::istringstream& iss) {
        int id = 0;
        if (iss >> id) {
            manager_.complete_task(id);
            std::cout << "Done #" << id << "\n";
        }
        return true;
    }

    bool CLIController::cmd_del(std::istringstream& iss) {
        int id = 0;
        if (iss >> id) {
            manager_.delete_task(id);
            std::cout << "Deleted #" << id << "\n";
        }
        return true;
    }

    bool CLIController::cmd_stats(std::istringstream&) {
        auto st = manager_.get_stats();
        std::cout << "Total: " << st.total << " | Done: " << st.completed << " | Left: " << st.remaining << "\n";
        return true;
    }

    bool CLIController::cmd_filter(std::istringstream& iss) {
        int p = 0;
        if (iss >> p) {
            print_tasks(manager_.get_by_priority(p));
        }
        return true;
    }

    bool CLIController::cmd_report(std::istringstream& iss) {
        auto tasks = manager_.get_all_tasks();
        std::cout << format_markdown_report(tasks) << "\n";
        std::string filename;
        if (iss >> filename) {
            if (export_markdown_report(tasks, filename)) {
                std::cout << "Exported to " << filename << "\n";
            }
        }
        return true;
    }

    bool CLIController::handle_command(const std::string& line) {
        std::istringstream iss(line);
        std::string cmd;
        iss >> cmd;
        if (cmd.empty()) return true;

        auto it = commands_.find(cmd);
        if (it == commands_.end()) {
            std::cout << "Commands: add, list, done, del, stats, filter, report, exit\n";
            return true;
        }
        try {
            return it->second(iss);
        } catch (const TaskFlowError& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
        return true;
    }

    void CLIController::run() {
        std::string line;
        std::cout << "Commands: add, list, done, del, stats, filter, report, exit\n";
        while (std::cout << "taskflow> " && std::getline(std::cin, line)) {
            if (!handle_command(line)) break;
        }
    }
}
