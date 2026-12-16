from typing import List, Optional, Dict
from taskflow.models import Task, TaskStatus
from taskflow.validator import validate_task_data
from taskflow.exceptions import TaskNotFoundError, ValidationError
from taskflow.contracts import IStorage
from taskflow.events import EventBus
from taskflow.history import HistoryManager

class TaskManager:
    def __init__(self, storage: IStorage, bus: EventBus, history: Optional[HistoryManager] = None) -> None:
        self._storage = storage
        self._bus = bus
        self._history = history or HistoryManager()
        self._tasks: List[Task] = self._storage.load_all()
        max_id = max((t.id for t in self._tasks), default=0)
        self._next_id: int = max_id + 1

    def add_task(self, title: str, priority: int = 2, tags: Optional[List[str]] = None) -> Task:
        clean_tags = [t.strip() for t in tags] if tags else []
        try:
            validate_task_data(title, priority, clean_tags)
        except ValidationError as exc:
            self._bus.emit("validation_failed", str(exc))
            raise

        self._history.push_snapshot(self._tasks)
        task = Task(id=self._next_id, title=title.strip(), priority=priority, status=TaskStatus.NEW, is_done=False, tags=clean_tags)
        self._tasks.append(task)
        self._next_id += 1
        self._bus.emit("task_added", task)
        return task

    def complete_task(self, task_id: int) -> Task:
        for task in self._tasks:
            if task.id == task_id:
                self._history.push_snapshot(self._tasks)
                task.is_done = True
                task.status = TaskStatus.DONE
                self._bus.emit("task_completed", task)
                return task
        self._bus.emit("task_not_found", task_id)
        raise TaskNotFoundError(f"Задача #{task_id} не найдена")

    def delete_task(self, task_id: int) -> Task:
        for idx, task in enumerate(self._tasks):
            if task.id == task_id:
                self._history.push_snapshot(self._tasks)
                removed = self._tasks.pop(idx)
                self._bus.emit("task_deleted", removed)
                return removed
        self._bus.emit("task_not_found", task_id)
        raise TaskNotFoundError(f"Задача #{task_id} не найдена")

    def undo(self) -> bool:
        if not self._history.can_undo():
            return False
        self._tasks = self._history.pop_snapshot()
        self._bus.emit("task_undone", None)
        return True

    def get_all_tasks(self) -> List[Task]:
        return list(self._tasks)

    def get_by_priority(self, priority: int) -> List[Task]:
        return [t for t in self._tasks if t.priority == priority]

    def search_by_title(self, query: str) -> List[Task]:
        q = query.strip().lower()
        return [t for t in self._tasks if q in t.title.lower()]

    def get_stats(self) -> Dict[str, int]:
        total = len(self._tasks)
        completed = sum(1 for t in self._tasks if t.is_done)
        return {"total": total, "completed": completed, "remaining": total - completed}
