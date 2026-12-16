#pragma once
#include <string>

namespace taskflow {
    const std::string APP_NAME = "TaskFlow CLI";
    const std::string VERSION = "0.1.0";

    inline std::string get_banner() {
        return APP_NAME + " v" + VERSION + " — Модульный трекер задач";
    }
}
