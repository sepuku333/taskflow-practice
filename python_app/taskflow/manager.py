from typing import List, Optional, Dict
from taskflow.models import Task, TaskStatus
from taskflow.validator import validate_task_data

class TaskManager:
    def __init__(self) -> None:
        self._tasks: List[Task] = []
        self._next_id: int = 1

    def add_task(self, title: str, priority: int = 2, tags: Optional[List[str]] = None) -> tuple[Optional[Task], str]:
        clean_tags = [t.strip() for t in tags] if tags else []
        is_valid, msg = validate_task_data(title, priority, clean_tags)
        if not is_valid:
            return None, msg

        task = Task(
            id=self._next_id,
            title=title.strip(),
            priority=priority,
            status=TaskStatus.NEW,
            is_done=False,
            tags=clean_tags
        )
        self._tasks.append(task)
        self._next_id += 1
        return task, "OK"

    def complete_task(self, task_id: int) -> bool:
        for task in self._tasks:
            if task.id == task_id:
                task.is_done = True
                task.status = TaskStatus.DONE
                return True
        return False

    def delete_task(self, task_id: int) -> bool:
        for idx, task in enumerate(self._tasks):
            if task.id == task_id:
                self._tasks.pop(idx)
                return True
        return False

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
        return {
            "total": total,
            "completed": completed,
            "remaining": total - completed
        }
