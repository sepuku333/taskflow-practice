from dataclasses import dataclass
from enum import IntEnum, Enum

class Priority(IntEnum):
    LOW = 1
    MEDIUM = 2
    HIGH = 3
    CRITICAL = 4

class TaskStatus(str, Enum):
    NEW = "new"
    IN_PROGRESS = "in_progress"
    DONE = "done"

@dataclass
class Task:
    id: int
    title: str
    priority: int = Priority.MEDIUM
    status: TaskStatus = TaskStatus.NEW
    is_done: bool = False
