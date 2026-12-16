#include <iostream>
#include "include/manager.hpp"
#include "include/exceptions.hpp"

int main() {
    taskflow::TaskManager manager;
    try { manager.add_task("   ", 2); } catch (const taskflow::TaskFlowError& e) { std::cout << "[Caught] " << e.what() << std::endl; }
    try { manager.add_task("Valid title", -1); } catch (const taskflow::TaskFlowError& e) { std::cout << "[Caught] " << e.what() << std::endl; }
    manager.add_task("Implement exceptions", 3, {"day4"});
    try { manager.complete_task(99); } catch (const taskflow::TaskFlowError& e) { std::cout << "[Caught] " << e.what() << std::endl; }
    std::cout << "Program finished safely." << std::endl;
    return 0;
}
