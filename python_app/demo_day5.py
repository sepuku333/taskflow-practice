from pathlib import Path
from taskflow.storage import JsonStorage
from taskflow.manager import TaskManager
from taskflow.exceptions import StorageError

if __name__ == "__main__":
    db_file = Path("data/tasks.json")
    bak_file = db_file.with_suffix(".bak")
    if db_file.exists():
        db_file.unlink()
    if bak_file.exists():
        bak_file.unlink()

    storage = JsonStorage(str(db_file))
    manager = TaskManager(storage=storage)
    manager.add_task("Первая задача", 2)
    manager.add_task("Вторая задача", 3)

    db_file.write_text("CORRUPTED", encoding="utf-8")
    try:
        storage.load_all()
    except StorageError:
        print("Основной файл поврежден — восстанавливаем из tasks.bak...")
        storage.restore_backup()
        print("Восстановлено задач из .bak:", len(storage.load_all()))
