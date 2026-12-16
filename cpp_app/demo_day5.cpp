#include <iostream>
#include "include/storage.hpp"
#include "include/manager.hpp"

int main() {
    taskflow::CsvStorage storage("data/cpp_tasks.csv");
    taskflow::TaskManager manager(&storage);
    manager.add_task("Task one; with semicolon", 3);
    manager.add_task("Task two", 2);
    std::cout << "Saved tasks: " << manager.get_all_tasks().size() << std::endl;
    return 0;
}
