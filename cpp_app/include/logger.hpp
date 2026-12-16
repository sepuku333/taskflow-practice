#pragma once
#include <string>
#include <cstddef>

namespace taskflow {
    class AppLogger {
    private:
        std::string _log_path;
        std::size_t _max_bytes;
        void rotate_if_needed() const;
        void write(const std::string& level, const std::string& module, const std::string& message) const;
    public:
        explicit AppLogger(const std::string& log_path = "logs/taskflow.log", std::size_t max_bytes = 50 * 1024);
        void info(const std::string& module, const std::string& message) const;
        void warning(const std::string& module, const std::string& message) const;
        void error(const std::string& module, const std::string& message) const;
    };
}
