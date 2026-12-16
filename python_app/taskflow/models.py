from dataclasses import dataclass, field
from enum import IntEnum, Enum
from typing import List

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
    tags: List[str] = field(default_factory=list)
