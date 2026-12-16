#include "cli.hpp"
#include "exceptions.hpp"
#include <iostream>
#include <sstream>

namespace taskflow {
    CLIController::CLIController(TaskManager& manager) : manager_(manager) {}

    void CLIController::print_tasks(const std::vector<Task>& tasks) const {
        if (tasks.empty()) {
            std::cout << "Список задач пуст.\n";
            return;
        }
        for (const auto& t : tasks) {
            std::cout << "#" << t.id << " [" << (t.is_done ? "x" : " ") << "] (P" << t.priority << ") " << t.title << "\n";
        }
    }

    bool CLIController::handle_command(const std::string& line) {
        std::istringstream iss(line);
        std::string cmd;
        iss >> cmd;
        if (cmd.empty()) return true;

        try {
            if (cmd == "exit") return false;
            else if (cmd == "list") print_tasks(manager_.get_all_tasks());
            else if (cmd == "stats") {
                auto st = manager_.get_stats();
                std::cout << "Total: " << st.total << " | Done: " << st.completed << " | Left: " << st.remaining << "\n";
            } else if (cmd == "add") {
                std::string title;
                std::getline(iss >> std::ws, title);
                auto t = manager_.add_task(title, 2);
                std::cout << "Added #" << t.id << "\n";
            } else if (cmd == "done") {
                int id;
                if (iss >> id) { manager_.complete_task(id); std::cout << "Done #" << id << "\n"; }
            } else if (cmd == "del") {
                int id;
                if (iss >> id) { manager_.delete_task(id); std::cout << "Deleted #" << id << "\n"; }
            } else if (cmd == "filter") {
                int p;
                if (iss >> p) print_tasks(manager_.get_by_priority(p));
            } else {
                std::cout << "Commands: add, list, done, del, stats, filter, exit\n";
            }
        } catch (const TaskFlowError& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
        return true;
    }

    void CLIController::run() {
        std::string line;
        std::cout << "Commands: add, list, done, del, stats, filter, exit\n";
        while (std::cout << "taskflow> " && std::getline(std::cin, line)) {
            if (!handle_command(line)) break;
        }
    }
}
