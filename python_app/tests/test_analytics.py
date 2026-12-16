from taskflow.analytics import AnalyticsService
from taskflow.models import Task

def test_analytics_empty_tasks_no_zero_division():
    service = AnalyticsService()
    summary = service.build_summary([])
    assert summary["total"] == 0
    assert summary["done"] == 0
    assert summary["completion_rate"] == 0.0
    assert summary["by_priority"] == {}
    assert summary["top_tags"] == []

def test_analytics_summary_and_export(tmp_path):
    tasks = [
        Task(id=1, title="A", priority=3, is_done=True, tags=["core", "v1"]),
        Task(id=2, title="B", priority=3, is_done=False, tags=["core", "ui"]),
        Task(id=3, title="C", priority=1, is_done=True, tags=["core", "v1", "docs"]),
        Task(id=4, title="D", priority=2, is_done=False, tags=["v1"]),
    ]
    service = AnalyticsService()
    summary = service.build_summary(tasks)
    assert summary["total"] == 4
    assert summary["done"] == 2
    assert summary["completion_rate"] == 50.0
    assert summary["by_priority"] == {1: 1, 2: 1, 3: 2}
    assert summary["top_tags"][0] == ("core", 3)
    assert summary["top_tags"][1] == ("v1", 3)

    report_file = tmp_path / "summary.md"
    service.export_markdown(tasks, str(report_file))
    text = report_file.read_text(encoding="utf-8")
    assert "50.0%" in text
    assert "core: 3" in text
