from taskflow.config import get_banner
from taskflow.storage import JsonStorage
from taskflow.events import EventBus
from taskflow.logger import AppLogger
from taskflow.history import HistoryManager
from taskflow.manager import TaskManager
from taskflow.cli import CLIController

def build_app() -> CLIController:
    storage = JsonStorage("data/tasks.json")
    bus = EventBus()
    logger = AppLogger("logs/taskflow.log")
    history = HistoryManager()
    manager = TaskManager(storage=storage, bus=bus, history=history)

    for ev in ("task_added", "task_completed", "task_deleted", "task_undone"):
        bus.subscribe(ev, lambda _: storage.save_all(manager.get_all_tasks()))

    bus.subscribe("task_added", lambda t: logger.info("EventBus", f"Добавлена задача #{t.id}: {t.title}"))
    bus.subscribe("task_completed", lambda t: logger.info("EventBus", f"Выполнена задача #{t.id}"))
    bus.subscribe("task_deleted", lambda t: logger.info("EventBus", f"Удалена задача #{t.id}"))
    bus.subscribe("task_undone", lambda _: logger.info("EventBus", "Выполнена отмена последнего действия (undo)"))
    bus.subscribe("validation_failed", lambda msg: logger.warning("EventBus", f"Ошибка валидации: {msg}"))
    bus.subscribe("task_not_found", lambda tid: logger.warning("EventBus", f"Задача #{tid} не найдена"))

    return CLIController(manager)

if __name__ == "__main__":
    print(get_banner())
    app = build_app()
    app.run()
