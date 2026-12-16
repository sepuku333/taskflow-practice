import copy
from typing import List
from taskflow.models import Task

class HistoryManager:
    def __init__(self) -> None:
        self._stack: List[List[Task]] = []

    def push_snapshot(self, tasks: List[Task]) -> None:
        self._stack.append(copy.deepcopy(tasks))

    def can_undo(self) -> bool:
        return len(self._stack) > 0

    def pop_snapshot(self) -> List[Task]:
        if not self._stack:
            raise IndexError("История действий пуста")
        return self._stack.pop()
