from typing import List, Optional
import pytest
from taskflow.models import Task
from taskflow.manager import TaskManager
from taskflow.events import EventBus
from taskflow.exceptions import ValidationError, TaskNotFoundError, StorageError

class FakeStorage:
    def __init__(self, simulate_io_error: bool = False) -> None:
        self.data: List[Task] = []
        self.simulate_io_error = simulate_io_error

    def load_all(self) -> List[Task]:
        return list(self.data)

    def save_all(self, tasks: List[Task]) -> bool:
        if self.simulate_io_error:
            raise StorageError("Simulated disk failure")
        self.data = list(tasks)
        return True

    def find_by_id(self, task_id: int) -> Optional[Task]:
        return next((t for t in self.data if t.id == task_id), None)

def build_test_manager(simulate_io_error: bool = False):
    storage = FakeStorage(simulate_io_error=simulate_io_error)
    bus = EventBus()
    mgr = TaskManager(storage=storage, bus=bus)
    for ev in ("task_added", "task_completed", "task_deleted", "task_undone"):
        bus.subscribe(ev, lambda _: storage.save_all(mgr.get_all_tasks()))
    return mgr, storage

def test_add_task_success():
    mgr, storage = build_test_manager()
    task = mgr.add_task("Написать unit-тесты", 3, ["qa"])
    assert task.id == 1
    assert task.title == "Написать unit-тесты"
    assert len(storage.data) == 1

@pytest.mark.parametrize("bad_title", ["", "  ", "xy"])
def test_add_invalid_title_raises(bad_title):
    mgr, _ = build_test_manager()
    with pytest.raises(ValidationError):
        mgr.add_task(bad_title, 2)

def test_complete_task_changes_status():
    mgr, _ = build_test_manager()
    t = mgr.add_task("Проверить завершение", 2)
    done_t = mgr.complete_task(t.id)
    assert done_t.is_done is True

@pytest.mark.parametrize("missing_id", [0, -5, 999])
def test_complete_nonexistent_raises(missing_id):
    mgr, _ = build_test_manager()
    with pytest.raises(TaskNotFoundError):
        mgr.complete_task(missing_id)

def test_delete_task_removes_item():
    mgr, _ = build_test_manager()
    t1 = mgr.add_task("Первая", 1)
    mgr.add_task("Вторая", 2)
    mgr.delete_task(t1.id)
    assert [t.title for t in mgr.get_all_tasks()] == ["Вторая"]

def test_delete_nonexistent_raises():
    mgr, _ = build_test_manager()
    with pytest.raises(TaskNotFoundError):
        mgr.delete_task(42)

def test_filter_by_priority_exact_match():
    mgr, _ = build_test_manager()
    mgr.add_task("Низкий", 1)
    mgr.add_task("Высокий", 3)
    mgr.add_task("Критический", 4)
    res = mgr.get_by_priority(3)
    assert len(res) == 1 and res[0].title == "Высокий"

def test_search_by_title_case_insensitive():
    mgr, _ = build_test_manager()
    mgr.add_task("Изучить PyTest", 2)
    mgr.add_task("Настроить CMake", 2)
    res = mgr.search_by_title("pytest")
    assert len(res) == 1 and res[0].id == 1

def test_stats_calculation():
    mgr, _ = build_test_manager()
    t1 = mgr.add_task("Задача 1", 2)
    mgr.add_task("Задача 2", 2)
    mgr.complete_task(t1.id)
    assert mgr.get_stats() == {"total": 2, "completed": 1, "remaining": 1}

def test_storage_io_error_propagates():
    mgr, storage = build_test_manager(simulate_io_error=False)
    storage.simulate_io_error = True
    with pytest.raises(StorageError):
        mgr.add_task("Сбой при сохранении", 2)

def test_undo_restores_previous_state():
    mgr, _ = build_test_manager()
    t1 = mgr.add_task("Отменяемая задача", 2)
    mgr.delete_task(t1.id)
    assert len(mgr.get_all_tasks()) == 0
    assert mgr.undo() is True
    assert len(mgr.get_all_tasks()) == 1

def test_empty_manager_edge_cases():
    mgr, _ = build_test_manager()
    assert mgr.get_all_tasks() == []
    assert mgr.get_by_priority(2) == []
    assert mgr.search_by_title("anything") == []
    assert mgr.get_stats() == {"total": 0, "completed": 0, "remaining": 0}
    assert mgr.undo() is False

def test_mutation_guard_priority_not_gte():
    mgr, _ = build_test_manager()
    mgr.add_task("Low", 1)
    mgr.add_task("High", 4)
    # Защита от мутации priority >= 2
    assert mgr.get_by_priority(2) == []

def test_mutation_guard_double_undo():
    mgr, _ = build_test_manager()
    mgr.add_task("Single", 2)
    assert mgr.undo() is True
    assert mgr.undo() is False
