"""Контракты модулей хранения и бизнес-логики TaskFlow."""

from typing import List, Optional, Protocol
from taskflow.models import Task


class IStorage(Protocol):
    """Абстрактный интерфейс постоянного хранилища задач."""

    def save_all(self, tasks: List[Task]) -> bool:
        """Сохранить полный список задач на носитель."""
        ...

    def load_all(self) -> List[Task]:
        """Загрузить все сохраненные задачи."""
        ...

    def find_by_id(self, task_id: int) -> Optional[Task]:
        """Найти задачу по уникальному идентификатору."""
        ...


class ITaskManager(Protocol):
    """Абстрактный контракт менеджера управления задачами."""

    def add_task(self, title: str, priority: int = 2, tags: Optional[List[str]] = None) -> Task:
        """Создать и зарегистрировать новую задачу."""
        ...

    def get_all_tasks(self) -> List[Task]:
        """Вернуть список всех активных задач."""
        ...

    def complete_task(self, task_id: int) -> Task:
        """Отметить задачу выполненной по ее ID."""
        ...

    def delete_task(self, task_id: int) -> Task:
        """Удалить задачу по ее ID."""
        ...
