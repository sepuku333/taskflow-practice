#pragma once
#include <string>
#include <vector>
#include <optional>
#include "contracts.hpp"

namespace taskflow {
    class CsvStorage : public IStorage {
    private:
        std::string filepath_;
        std::string backup_path_;
        static std::string escape_field(const std::string& val);
        static std::string unescape_field(const std::string& val);

    public:
        explicit CsvStorage(const std::string& filepath = "data/tasks.csv");
        bool save_all(const std::vector<Task>& tasks) override;
        bool restore_backup();
        std::vector<Task> load_all() override;
        std::optional<Task> find_by_id(int task_id) override;
    };
}
