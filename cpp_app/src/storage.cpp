#include "storage.hpp"
#include "exceptions.hpp"
#include <fstream>
#include <filesystem>

namespace taskflow {
    CsvStorage::CsvStorage(const std::string& filepath) : filepath_(filepath) {
        std::filesystem::path p(filepath_);
        if (p.has_parent_path()) std::filesystem::create_directories(p.parent_path());
        std::filesystem::path bak = p;
        bak.replace_extension(".bak");
        backup_path_ = bak.string();
    }

    std::string CsvStorage::escape_field(const std::string& val) {
        std::string res;
        for (char c : val) {
            if (c == '\\') res += "\\\\";
            else if (c == ';') res += "\\;";
            else if (c == '\n') res += "\\n";
            else res += c;
        }
        return res;
    }

    std::string CsvStorage::unescape_field(const std::string& val) {
        std::string res;
        for (size_t i = 0; i < val.size(); ++i) {
            if (val[i] == '\\' && i + 1 < val.size()) {
                char next = val[++i];
                if (next == ';') res += ';';
                else if (next == 'n') res += '\n';
                else res += next;
            } else {
                res += val[i];
            }
        }
        return res;
    }

    bool CsvStorage::save_all(const std::vector<Task>& tasks) {
        namespace fs = std::filesystem;
        std::error_code ec;
        if (fs::exists(filepath_, ec)) {
            fs::copy_file(filepath_, backup_path_, fs::copy_options::overwrite_existing, ec);
        }
        std::ofstream out(filepath_);
        if (!out.is_open()) throw StorageError("Cannot open file for writing");
        for (const auto& t : tasks) {
            out << t.id << ";" << escape_field(t.title) << ";" << t.priority << ";" << (t.is_done ? 1 : 0) << "\n";
        }
        return true;
    }

    bool CsvStorage::restore_backup() {
        namespace fs = std::filesystem;
        std::error_code ec;
        if (!fs::exists(backup_path_, ec)) throw StorageError("Backup not found");
        fs::copy_file(backup_path_, filepath_, fs::copy_options::overwrite_existing, ec);
        return true;
    }

    std::vector<Task> CsvStorage::load_all() {
        namespace fs = std::filesystem;
        if (!fs::exists(filepath_)) return {};
        std::ifstream in(filepath_);
        if (!in.is_open()) throw StorageError("Cannot open file for reading");
        std::vector<Task> tasks;
        std::string line;
        while (std::getline(in, line)) {
            if (line.empty()) continue;
            std::vector<std::string> cols;
            std::string cur;
            bool esc = false;
            for (char c : line) {
                if (esc) { cur += '\\'; cur += c; esc = false; }
                else if (c == '\\') esc = true;
                else if (c == ';') { cols.push_back(cur); cur.clear(); }
                else cur += c;
            }
            cols.push_back(cur);
            if (cols.size() != 4) throw StorageError("Corrupted CSV line");
            try {
                int id = std::stoi(cols[0]);
                std::string title = unescape_field(cols[1]);
                int priority = std::stoi(cols[2]);
                bool is_done = (std::stoi(cols[3]) != 0);
                tasks.push_back(Task{id, title, priority, is_done ? TaskStatus::DONE : TaskStatus::NEW, is_done, {}});
            } catch (...) {
                throw StorageError("CSV parse error");
            }
        }
        return tasks;
    }

    std::optional<Task> CsvStorage::find_by_id(int task_id) {
        for (const auto& t : load_all()) {
            if (t.id == task_id) return t;
        }
        return std::nullopt;
    }
}
