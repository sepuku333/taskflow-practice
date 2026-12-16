from typing import List, Optional
from taskflow.exceptions import ValidationError

def validate_task_data(title: str, priority: int, tags: Optional[List[str]] = None) -> None:
    clean_title = title.strip()
    if len(clean_title) < 3:
        raise ValidationError("Название задачи должно содержать минимум 3 символа")
    if priority not in (1, 2, 3, 4):
        raise ValidationError("Приоритет должен быть числом от 1 до 4")
    if tags is not None:
        if not isinstance(tags, list) or any(not isinstance(t, str) or not t.strip() for t in tags):
            raise ValidationError("Теги должны быть списком непустых строк")
