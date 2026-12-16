from taskflow.manager import TaskManager

if __name__ == "__main__":
    manager = TaskManager()
    t1, _ = manager.add_task("Реализовать TaskManager", 3, ["core"])
    t2, _ = manager.add_task("Написать валидатор", 4, ["validation"])
    if t1:
        manager.complete_task(t1.id)

    print("Поиск 'taskmanager':", manager.search_by_title("taskmanager"))
    print("Статистика:", manager.get_stats())
