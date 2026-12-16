#include "validator.hpp"
#include "exceptions.hpp"

namespace taskflow {
    void validate_task_data(const std::string& title, int priority, const std::vector<std::string>& tags) {
        size_t first = title.find_first_not_of(" \t\n\r");
        if (first == std::string::npos) throw ValidationError("Название задачи должно содержать минимум 3 символа");
        size_t last = title.find_last_not_of(" \t\n\r");
        if ((last - first + 1) < 3) throw ValidationError("Название задачи должно содержать минимум 3 символа");
        if (priority < 1 || priority > 4) throw ValidationError("Приоритет должен быть числом от 1 до 4");
        for (const auto& tag : tags) {
            if (tag.find_first_not_of(" \t\n\r") == std::string::npos) throw ValidationError("Теги должны быть списком непустых строк");
        }
    }
}
