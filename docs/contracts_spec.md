# Спецификация моделей и контрактов (День 2)

## 1. Модель данных `Task`
- `id: int` — уникальный идентификатор задачи
- `title: str` — название задачи
- `priority: Priority` (1..4) — уровень приоритета
- `status: TaskStatus` — текущий статус выполнения
- `is_done: bool` — флаг завершенности (по умолчанию `False`)

## 2. Контракт хранилища `IStorage`
- `save_all(tasks: list[Task]) -> bool`
- `load_all() -> list[Task]`
- `find_by_id(task_id: int) -> Task | None`

## 3. Контракт менеджера задач `ITaskManager` (CRUD)
- `create_task(title: str, priority: int) -> Task`
- `get_all_tasks() -> list[Task]`
- `update_task(task_id: int, title: str | None, priority: int | None, is_done: bool | None) -> bool`
- `delete_task(task_id: int) -> bool`

## 4. Расширение (Домашнее задание)
- В модель Task добавлено поле 	ags: list[str] (список тегов задачи).
- В контракт ITaskManager добавлен метод фильтрации ilter_by_tag(tag: str) -> list[Task].
