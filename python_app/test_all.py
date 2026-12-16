import pytest
from taskflow.models import Task
from taskflow.storage import JsonStorage
from taskflow.events import EventBus
from taskflow.manager import TaskManager
from taskflow.analytics import AnalyticsService
from taskflow.exceptions import ValidationError, TaskNotFoundError, StorageError

def test_crud_and_persistence(tmp_path):
    db = tmp_path / "tasks.json"
    mgr = TaskManager(JsonStorage(str(db)), EventBus())
    t1 = mgr.add_task("Купить молоко", 2)
    t2 = mgr.add_task("Сдать практику", 4)
    assert len(mgr.get_all()) == 2

    mgr.complete_task(t1.id)
    assert mgr.get_all()[0].is_done is True

    mgr.delete_task(t2.id)
    assert len(mgr.get_all()) == 1

    mgr_reloaded = TaskManager(JsonStorage(str(db)), EventBus())
    assert len(mgr_reloaded.get_all()) == 1
    assert mgr_reloaded.get_all()[0].title == "Купить молоко"

def test_validation_and_errors(tmp_path):
    mgr = TaskManager(JsonStorage(str(tmp_path / "t.json")), EventBus())
    with pytest.raises(ValidationError):
        mgr.add_task("ab", 2)
    with pytest.raises(ValidationError):
        mgr.add_task("Нормальная задача", 9)
    with pytest.raises(TaskNotFoundError):
        mgr.complete_task(999)
    with pytest.raises(TaskNotFoundError):
        mgr.delete_task(999)

def test_corrupted_storage(tmp_path):
    bad = tmp_path / "bad.json"
    bad.write_text("{broken", encoding="utf-8")
    with pytest.raises(StorageError):
        JsonStorage(str(bad)).load_all()

def test_analytics_summary():
    svc = AnalyticsService()
    assert svc.summary([]) == {"total": 0, "done": 0, "rate": 0.0, "priorities": {}}
    tasks = [Task(1, "A", 2, True), Task(2, "B", 4, False)]
    assert svc.summary(tasks) == {"total": 2, "done": 1, "rate": 50.0, "priorities": {2: 1, 4: 1}}
