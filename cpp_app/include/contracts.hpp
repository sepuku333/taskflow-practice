#pragma once
#include <vector>
#include <string>
#include <optional>
#include "models.hpp"

namespace taskflow {
    /**
     * @brief Абстрактный контракт хранилища задач.
     */
    class IStorage {
    public:
        virtual ~IStorage() = default;

        /**
         * @brief Сохранить полный список задач.
         * @param tasks Вектор задач для сериализации.
         * @return true при успешной записи.
         */
        virtual bool save_all(const std::vector<Task>& tasks) = 0;

        /**
         * @brief Загрузить все задачи из хранилища.
         * @return Вектор восстановленных задач.
         */
        virtual std::vector<Task> load_all() = 0;

        /**
         * @brief Найти задачу по идентификатору.
         * @param task_id Уникальный ID задачи.
         * @return Объект Task или std::nullopt.
         */
        virtual std::optional<Task> find_by_id(int task_id) = 0;
    };

    /**
     * @brief Абстрактный интерфейс менеджера управления задачами.
     */
    class ITaskManager {
    public:
        virtual ~ITaskManager() = default;
        virtual Task create_task(const std::string& title, int priority) = 0;
        virtual std::vector<Task> get_all_tasks() = 0;
        virtual std::vector<Task> filter_by_tag(const std::string& tag) = 0;
        virtual bool update_task(int task_id, bool is_done) = 0;
        virtual bool delete_task(int task_id) = 0;
    };
}
