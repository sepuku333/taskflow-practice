#pragma once
#include <string>
#include <map>

namespace taskflow {
    const std::string APP_NAME = "TaskFlow CLI";
    const std::string VERSION = "0.1.0";

    const std::map<std::string, int> PRIORITIES = {
        {"LOW", 1},
        {"MEDIUM", 2},
        {"HIGH", 3},
        {"CRITICAL", 4}
    };

    inline std::string get_banner() {
        return APP_NAME + " v" + VERSION + " — Модульный трекер задач";
    }

    inline bool is_valid_priority(int level) {
        for (const auto& pair : PRIORITIES) {
            if (pair.second == level) return true;
        }
        return false;
    }
}
