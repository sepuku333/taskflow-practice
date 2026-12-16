#include <iostream>
#include "include/config.hpp"
#include "include/service.hpp"

int main() {
    std::cout << taskflow::get_banner() << std::endl;
    taskflow::StubTaskManager manager;
    auto tasks = manager.get_all_tasks();
    std::cout << "Loaded stub tasks: " << tasks.size() << std::endl;
    return 0;
}
