#include "analytics.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <sstream>
#include <unordered_map>

namespace taskflow {
    SummaryReport build_summary(const std::vector<Task>& tasks) {
        SummaryReport rep;
        rep.total = tasks.size();
        std::unordered_map<std::string, std::size_t> tag_freq;

        for (const auto& t : tasks) {
            if (t.is_done) rep.done++;
            rep.by_priority[t.priority]++;
            for (const auto& tag : t.tags) tag_freq[tag]++;
        }
        if (rep.total > 0) {
            double raw = (static_cast<double>(rep.done) / static_cast<double>(rep.total)) * 100.0;
            rep.completion_rate = std::round(raw * 10.0) / 10.0;
        }

        std::vector<std::pair<std::string, std::size_t>> sorted_tags(tag_freq.begin(), tag_freq.end());
        std::sort(sorted_tags.begin(), sorted_tags.end(), [](const auto& a, const auto& b) {
            if (a.second != b.second) return a.second > b.second;
            return a.first < b.first;
        });
        if (sorted_tags.size() > 3) sorted_tags.resize(3);
        rep.top_tags = std::move(sorted_tags);
        return rep;
    }

    std::string format_markdown_report(const std::vector<Task>& tasks) {
        auto s = build_summary(tasks);
        std::ostringstream oss;
        oss << "# Аналитический отчет TaskFlow\n\n"
            << "- **Всего задач:** " << s.total << "\n"
            << "- **Выполнено:** " << s.done << " (" << s.completion_rate << "%)\n\n"
            << "## Распределение по приоритетам\n";
        for (const auto& [prio, cnt] : s.by_priority) {
            oss << "- Приоритет " << prio << ": " << cnt << "\n";
        }
        oss << "\n## Топ-3 популярных тега\n";
        for (const auto& [tag, cnt] : s.top_tags) {
            oss << "- " << tag << ": " << cnt << "\n";
        }
        return oss.str();
    }

    bool export_markdown_report(const std::vector<Task>& tasks, const std::string& filepath) {
        std::ofstream out(filepath);
        if (!out.is_open()) return false;
        out << format_markdown_report(tasks);
        return true;
    }
}
