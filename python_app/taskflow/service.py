from typing import List, Optional
from taskflow.models import Task, Priority

class StubTaskManager:
    def create_task(self, title: str, priority: int = Priority.MEDIUM) -> Task:
        return Task(id=1, title=title, priority=priority, tags=["new"])

    def get_all_tasks(self) -> List[Task]:
        return [
            Task(id=1, title="Изучить контракты", priority=Priority.HIGH, tags=["study", "day2"]),
            Task(id=2, title="Написать заглушки", priority=Priority.MEDIUM, is_done=True, tags=["code"])
        ]

    def filter_by_tag(self, tag: str) -> List[Task]:
        return [t for t in self.get_all_tasks() if tag in t.tags]

    def update_task(
        self,
        task_id: int,
        title: Optional[str] = None,
        priority: Optional[int] = None,
        is_done: Optional[bool] = None
    ) -> bool:
        return True

    def delete_task(self, task_id: int) -> bool:
        return True
