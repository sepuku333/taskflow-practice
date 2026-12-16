#pragma once
#include <string>
#include <vector>

namespace taskflow {
    enum class Priority {
        LOW = 1,
        MEDIUM = 2,
        HIGH = 3,
        CRITICAL = 4
    };

    enum class TaskStatus {
        NEW,
        IN_PROGRESS,
        DONE
    };

    struct Task {
        int id;
        std::string title;
        int priority = static_cast<int>(Priority::MEDIUM);
        TaskStatus status = TaskStatus::NEW;
        bool is_done = false;
        std::vector<std::string> tags = {};
    };
}
