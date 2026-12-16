#include <iostream>
#include "include/manager.hpp"

int main() {
    taskflow::TaskManager manager;

    auto [bad_task, err] = manager.add_task("  ", 5);
    std::cout << "Invalid task rejected: " << err << std::endl;

    auto [t1, m1] = manager.add_task("Реализовать TaskManager", 3, {"core", "day3"});
    auto [t2, m2] = manager.add_task("Написать валидатор", 4, {"validation"});

    if (t1) manager.complete_task(t1->id);
    std::cout << "Total tasks: " << manager.get_all_tasks().size() << std::endl;
    std::cout << "Priority 4 count: " << manager.get_by_priority(4).size() << std::endl;

    if (t2) manager.delete_task(t2->id);
    std::cout << "After delete: " << manager.get_all_tasks().size() << std::endl;
    return 0;
}
