#include <iostream>
#include <memory>
#include "include/config.hpp"
#include "include/storage.hpp"
#include "include/events.hpp"
#include "include/logger.hpp"
#include "include/manager.hpp"
#include "include/cli.hpp"

int main() {
    std::cout << taskflow::get_banner() << "\n";
    auto storage = std::make_unique<taskflow::CsvStorage>("data/tasks.csv");
    taskflow::EventBus bus;
    taskflow::AppLogger logger("logs/taskflow.log");
    taskflow::TaskManager manager(std::move(storage), bus);

    bus.subscribe("task_added", [&](const taskflow::Task& t) {
        manager.save_now();
        logger.info("EventBus", "Added #" + std::to_string(t.id));
    });
    bus.subscribe("task_completed", [&](const taskflow::Task& t) {
        manager.save_now();
        logger.info("EventBus", "Completed #" + std::to_string(t.id));
    });
    bus.subscribe("task_deleted", [&](const taskflow::Task& t) {
        manager.save_now();
        logger.info("EventBus", "Deleted #" + std::to_string(t.id));
    });

    taskflow::CLIController cli(manager);
    cli.run();
    return 0;
}
