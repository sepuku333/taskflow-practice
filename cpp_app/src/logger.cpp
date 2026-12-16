#include "logger.hpp"
#include <fstream>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <filesystem>

namespace taskflow {
    AppLogger::AppLogger(const std::string& log_path, std::size_t max_bytes) : _log_path(log_path), _max_bytes(max_bytes) {
        std::filesystem::path p(_log_path);
        if (p.has_parent_path()) std::filesystem::create_directories(p.parent_path());
    }
    void AppLogger::rotate_if_needed() const {
        namespace fs = std::filesystem;
        std::error_code ec;
        if (fs::exists(_log_path, ec) && fs::file_size(_log_path, ec) >= _max_bytes) {
            fs::path backup = _log_path + ".1";
            fs::remove(backup, ec);
            fs::rename(_log_path, backup, ec);
        }
    }
    void AppLogger::write(const std::string& level, const std::string& module, const std::string& message) const {
        rotate_if_needed();
        auto now = std::chrono::system_clock::now();
        std::time_t now_c = std::chrono::system_clock::to_time_t(now);
        std::tm tm_buf{};
#ifdef _WIN32
        localtime_s(&tm_buf, &now_c);
#else
        localtime_r(&now_c, &tm_buf);
#endif
        std::ostringstream oss;
        oss << "[" << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S") << "] [" << level << "] [" << module << "] " << message << "\n";
        std::ofstream out(_log_path, std::ios::app);
        if (out.is_open()) out << oss.str();
    }
    void AppLogger::info(const std::string& module, const std::string& message) const { write("INFO", module, message); }
    void AppLogger::warning(const std::string& module, const std::string& message) const { write("WARNING", module, message); }
    void AppLogger::error(const std::string& module, const std::string& message) const { write("ERROR", module, message); }
}
