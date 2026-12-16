cmake_minimum_required(VERSION 3.16)
project(TaskFlow LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

include_directories(include)

add_library(taskflow_core
    src/manager.cpp
    src/validator.cpp
    src/storage.cpp
    src/logger.cpp
    src/events.cpp
    src/cli.cpp
    src/analytics.cpp
)

add_executable(taskflow_cli main.cpp)
target_link_libraries(taskflow_cli PRIVATE taskflow_core)

add_executable(taskflow_tests tests/test_runner.cpp)
target_link_libraries(taskflow_tests PRIVATE taskflow_core)

enable_testing()
add_test(NAME TaskFlowUnitTests COMMAND taskflow_tests)
