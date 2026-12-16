from typing import List, Optional, Dict, Set
from taskflow.models import Task, TaskStatus
from taskflow.validator import validate_task_data
from taskflow.exceptions import TaskNotFoundError, ValidationError
from taskflow.contracts import IStorage
from taskflow.events import EventBus
from taskflow.history import HistoryManager

class TaskManager:
    def __init__(self, storage: IStorage, bus: EventBus, history: Optional[HistoryManager] = None, auto_save: bool = True) -> None:
        self._storage = storage
        self._bus = bus
        self._history = history or HistoryManager()
        self._auto_save = auto_save
        self._dirty = False
        loaded = self._storage.load_all()
        self._tasks_by_id: Dict[int, Task] = {}
        self._tag_index: Dict[str, Set[int]] = {}
        for t in loaded:
            self._index_task(t)
        self._next_id: int = max(self._tasks_by_id.keys(), default=0) + 1

    def _index_task(self, task: Task) -> None:
        self._tasks_by_id[task.id] = task
        for tag in task.tags:
            self._tag_index.setdefault(tag, set()).add(task.id)

    def _unindex_task(self, task: Task) -> None:
        self._tasks_by_id.pop(task.id, None)
        for tag in task.tags:
            ids = self._tag_index.get(tag)
            if ids is not None:
                ids.discard(task.id)
                if not ids:
                    self._tag_index.pop(tag, None)

    def _rebuild_index(self, tasks: List[Task]) -> None:
        self._tasks_by_id.clear()
        self._tag_index.clear()
        for t in tasks:
            self._index_task(t)

    def _mark_dirty(self) -> None:
        self._dirty = True
        if self._auto_save:
            self.flush()

    def flush(self) -> None:
        if self._dirty:
            self._storage.save_all(list(self._tasks_by_id.values()))
            self._dirty = False

    def add_task(self, title: str, priority: int = 2, tags: Optional[List[str]] = None) -> Task:
        clean_tags = [t.strip() for t in tags] if tags else []
        try:
            validate_task_data(title, priority, clean_tags)
        except ValidationError as exc:
            self._bus.emit("validation_failed", str(exc))
            raise
        if self._auto_save:
            self._history.push_snapshot(list(self._tasks_by_id.values()))
        task = Task(id=self._next_id, title=title.strip(), priority=priority, status=TaskStatus.NEW, is_done=False, tags=clean_tags)
        self._index_task(task)
        self._next_id += 1
        self._mark_dirty()
        self._bus.emit("task_added", task)
        return task

    def complete_task(self, task_id: int) -> Task:
        task = self._tasks_by_id.get(task_id)
        if task is None:
            self._bus.emit("task_not_found", task_id)
            raise TaskNotFoundError(f"Р—Р°РґР°С‡Р° #{task_id} РЅРµ РЅР°Р№РґРµРЅР°")
        if self._auto_save:
            self._history.push_snapshot(list(self._tasks_by_id.values()))
        task.is_done = True
        task.status = TaskStatus.DONE
        self._mark_dirty()
        self._bus.emit("task_completed", task)
        return task

    def delete_task(self, task_id: int) -> Task:
        task = self._tasks_by_id.get(task_id)
        if task is None:
            self._bus.emit("task_not_found", task_id)
            raise TaskNotFoundError(f"Р—Р°РґР°С‡Р° #{task_id} РЅРµ РЅР°Р№РґРµРЅР°")
        if self._auto_save:
            self._history.push_snapshot(list(self._tasks_by_id.values()))
        self._unindex_task(task)
        self._mark_dirty()
        self._bus.emit("task_deleted", task)
        return task

    def undo(self) -> bool:
        if not self._history.can_undo():
            return False
        restored = self._history.pop_snapshot()
        self._rebuild_index(restored)
        self._mark_dirty()
        self._bus.emit("task_undone", None)
        return True

    def get_all_tasks(self) -> List[Task]:
        return list(self._tasks_by_id.values())

    def get_by_priority(self, priority: int) -> List[Task]:
        return [t for t in self._tasks_by_id.values() if t.priority == priority]

    def get_by_tag(self, tag: str) -> List[Task]:
        ids = self._tag_index.get(tag.strip(), set())
        return [self._tasks_by_id[tid] for tid in ids if tid in self._tasks_by_id]

    def search_by_title(self, query: str) -> List[Task]:
        q = query.strip().lower()
        return [t for t in self._tasks_by_id.values() if q in t.title.lower()]

    def get_stats(self) -> Dict[str, int]:
        total = len(self._tasks_by_id)
        completed = sum(1 for t in self._tasks_by_id.values() if t.is_done)
        return {"total": total, "completed": completed, "remaining": total - completed}
