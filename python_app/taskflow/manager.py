from typing import List, Optional, Dict
from taskflow.models import Task, TaskStatus
from taskflow.validator import validate_task_data
from taskflow.exceptions import TaskNotFoundError, ValidationError
from taskflow.logger import AppLogger
from taskflow.contracts import IStorage

class TaskManager:
    def __init__(self, storage: Optional[IStorage] = None, logger: Optional[AppLogger] = None) -> None:
        self._storage = storage
        self._logger = logger or AppLogger()
        self._tasks: List[Task] = self._storage.load_all() if self._storage else []
        max_id = max((t.id for t in self._tasks), default=0)
        self._next_id: int = max_id + 1

    def _sync(self) -> None:
        if self._storage:
            self._storage.save_all(self._tasks)

    def add_task(self, title: str, priority: int = 2, tags: Optional[List[str]] = None) -> Task:
        clean_tags = [t.strip() for t in tags] if tags else []
        try:
            validate_task_data(title, priority, clean_tags)
        except ValidationError as exc:
            self._logger.warning("TaskManager", f"Ошибка валидации: {exc}")
            raise

        task = Task(id=self._next_id, title=title.strip(), priority=priority, status=TaskStatus.NEW, is_done=False, tags=clean_tags)
        self._tasks.append(task)
        self._next_id += 1
        self._sync()
        self._logger.info("TaskManager", f"Создана задача #{task.id}: {task.title}")
        return task

    def complete_task(self, task_id: int) -> Task:
        for task in self._tasks:
            if task.id == task_id:
                task.is_done = True
                task.status = TaskStatus.DONE
                self._sync()
                self._logger.info("TaskManager", f"Задача #{task_id} выполнена")
                return task
        self._logger.warning("TaskManager", f"Задача не найдена #{task_id}")
        raise TaskNotFoundError(f"Задача #{task_id} не найдена")

    def delete_task(self, task_id: int) -> None:
        for idx, task in enumerate(self._tasks):
            if task.id == task_id:
                self._tasks.pop(idx)
                self._sync()
                self._logger.info("TaskManager", f"Удалена задача #{task_id}")
                return
        self._logger.warning("TaskManager", f"Задача не найдена #{task_id}")
        raise TaskNotFoundError(f"Задача #{task_id} не найдена")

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
