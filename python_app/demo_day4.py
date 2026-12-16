from taskflow.manager import TaskManager
from taskflow.exceptions import TaskFlowError

if __name__ == "__main__":
    manager = TaskManager()
    try:
        manager.add_task("   ", 2)
    except TaskFlowError as e:
        print(f"[Перехвачено] {type(e).__name__}: {e}")

    try:
        manager.add_task("Корректное название", -1)
    except TaskFlowError as e:
        print(f"[Перехвачено] {type(e).__name__}: {e}")

    manager.add_task("Подключить систему исключений", 3, ["day4"])
    try:
        manager.complete_task(99)
    except TaskFlowError as e:
        print(f"[Перехвачено] {type(e).__name__}: {e}")

    print("Программа завершилась штатно!")
