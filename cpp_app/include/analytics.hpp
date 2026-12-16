#pragma once
#include <map>
#include <string>
#include <utility>
#include <vector>
#include "models.hpp"

namespace taskflow {
    struct SummaryReport {
        std::size_t total = 0;
        std::size_t done = 0;
        double completion_rate = 0.0;
        std::map<int, std::size_t> by_priority;
        std::vector<std::pair<std::string, std::size_t>> top_tags;
    };

    SummaryReport build_summary(const std::vector<Task>& tasks);
    std::string format_markdown_report(const std::vector<Task>& tasks);
    bool export_markdown_report(const std::vector<Task>& tasks, const std::string& filepath);
}
