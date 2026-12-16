import pytest
from taskflow.storage import JsonStorage
from taskflow.events import EventBus
from taskflow.manager import TaskManager
from taskflow.exceptions import StorageError

def test_full_persistence_cycle(tmp_path):
    db_file = tmp_path / "tasks.json"
    storage1 = JsonStorage(str(db_file))
    bus1 = EventBus()
    mgr1 = TaskManager(storage=storage1, bus=bus1)
    bus1.subscribe("task_added", lambda _: storage1.save_all(mgr1.get_all_tasks()))
    bus1.subscribe("task_completed", lambda _: storage1.save_all(mgr1.get_all_tasks()))

    t1 = mgr1.add_task("Интеграционный тест", 4, ["it", "disk"])
    mgr1.add_task("Вторая запись", 2)
    mgr1.complete_task(t1.id)

    # Перезапуск с тем же файлом
    storage2 = JsonStorage(str(db_file))
    mgr2 = TaskManager(storage=storage2, bus=EventBus())
    loaded = mgr2.get_all_tasks()
    assert len(loaded) == 2
    assert loaded[0].is_done is True
    assert loaded[0].tags == ["it", "disk"]
    assert mgr2.add_task("Третья", 1).id == 3

def test_corrupted_json_raises_storage_error(tmp_path):
    bad_file = tmp_path / "corrupted.json"
    bad_file.write_text("{not valid json", encoding="utf-8")
    storage = JsonStorage(str(bad_file))
    with pytest.raises(StorageError):
        storage.load_all()
