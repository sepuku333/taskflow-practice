from taskflow.manager import TaskManager

if __name__ == "__main__":
    manager = TaskManager()

    # Проверка валидации на некорректных данных
    bad_task, err = manager.add_task("  ", 5)
    print(f"Невалидная задача: {bad_task}, ошибка: {err}")

    # Добавление корректных задач
    t1, _ = manager.add_task("Реализовать TaskManager", 3, ["core", "day3"])
    t2, _ = manager.add_task("Написать валидатор", 4, ["validation"])
    print("Все задачи:", manager.get_all_tasks())

    # Завершение и фильтрация по приоритету
    if t1:
        manager.complete_task(t1.id)
    print("Задачи с приоритетом 4:", manager.get_by_priority(4))

    # Удаление задачи
    if t2:
        manager.delete_task(t2.id)
    print("После удаления:", manager.get_all_tasks())
