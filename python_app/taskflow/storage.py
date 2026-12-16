import json
import shutil
from pathlib import Path
from dataclasses import asdict
from typing import List, Optional
from taskflow.models import Task, TaskStatus
from taskflow.exceptions import StorageError

class JsonStorage:
    def __init__(self, filepath: str = "data/tasks.json") -> None:
        self.path = Path(filepath)
        self.backup_path = self.path.with_suffix(".bak")
        self.path.parent.mkdir(parents=True, exist_ok=True)

    def save_all(self, tasks: List[Task]) -> bool:
        try:
            if self.path.exists():
                shutil.copy2(self.path, self.backup_path)
            data = [asdict(t) for t in tasks]
            self.path.write_text(json.dumps(data, ensure_ascii=False, indent=2), encoding="utf-8")
            return True
        except OSError as err:
            raise StorageError(f"Ошибка записи файла: {err}") from err

    def restore_backup(self) -> bool:
        if not self.backup_path.exists():
            raise StorageError("Резервная копия не найдена")
        shutil.copy2(self.backup_path, self.path)
        return True

    def load_all(self) -> List[Task]:
        if not self.path.exists():
            return []
        try:
            raw = self.path.read_text(encoding="utf-8")
            if not raw.strip():
                return []
            items = json.loads(raw)
            return [
                Task(
                    id=int(i["id"]),
                    title=str(i["title"]),
                    priority=int(i.get("priority", 2)),
                    status=TaskStatus(i.get("status", "new")),
                    is_done=bool(i.get("is_done", False)),
                    tags=list(i.get("tags", []))
                )
                for i in items
            ]
        except (OSError, json.JSONDecodeError, KeyError, ValueError, TypeError) as err:
            raise StorageError(f"Файл данных поврежден: {err}") from err

    def find_by_id(self, task_id: int) -> Optional[Task]:
        return next((t for t in self.load_all() if t.id == task_id), None)
