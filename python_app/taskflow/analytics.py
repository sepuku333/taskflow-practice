"""Модуль аналитики и генерации Markdown-отчетов (принцип Open/Closed)."""

from collections import Counter
from pathlib import Path
from typing import Any, Dict, List
from taskflow.models import Task

class AnalyticsService:
    """Сервис агрегации статистики поверх списка задач без изменения ядра."""

    def build_summary(self, tasks: List[Task]) -> Dict[str, Any]:
        total = len(tasks)
        done = sum(1 for t in tasks if t.is_done)
        by_prio = Counter(t.priority for t in tasks)
        tag_counts = Counter(tag for t in tasks for tag in t.tags)
        return {
            "total": total,
            "done": done,
            "completion_rate": round((done / total * 100), 1) if total else 0.0,
            "by_priority": dict(sorted(by_prio.items())),
            "top_tags": tag_counts.most_common(3),
        }

    def format_markdown(self, tasks: List[Task]) -> str:
        s = self.build_summary(tasks)
        lines = [
            "# Аналитический отчет TaskFlow",
            "",
            f"- **Всего задач:** {s['total']}",
            f"- **Выполнено:** {s['done']} ({s['completion_rate']}%)",
            "",
            "## Распределение по приоритетам",
        ]
        if s["by_priority"]:
            for prio, cnt in s["by_priority"].items():
                lines.append(f"- Приоритет {prio}: {cnt}")
        else:
            lines.append("- Нет данных")

        lines.extend(["", "## Топ-3 популярных тега"])
        if s["top_tags"]:
            for tag, cnt in s["top_tags"]:
                lines.append(f"- {tag}: {cnt}")
        else:
            lines.append("- Теги отсутствуют")
        return "\n".join(lines) + "\n"

    def export_markdown(self, tasks: List[Task], filepath: str) -> Path:
        out = Path(filepath)
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(self.format_markdown(tasks), encoding="utf-8")
        return out
