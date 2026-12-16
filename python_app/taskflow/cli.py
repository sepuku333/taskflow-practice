"""Интерактивный CLI-контроллер на базе таблицы диспетчеризации команд."""

import shlex
from typing import Callable, Dict, List, Optional
from taskflow.analytics import AnalyticsService
from taskflow.exceptions import TaskFlowError
from taskflow.manager import TaskManager
from taskflow.models import Task

class CLIController:
    """Контроллер обработки пользовательских команд терминала."""

    def __init__(self, manager: TaskManager, analytics: Optional[AnalyticsService] = None) -> None:
        self._manager = manager
        self._analytics = analytics or AnalyticsService()
        self._commands: Dict[str, Callable[[List[str]], bool]] = {
            "add": self._cmd_add,
            "list": self._cmd_list,
            "done": self._cmd_done,
            "del": self._cmd_del,
            "undo": self._cmd_undo,
            "stats": self._cmd_stats,
            "filter": self._cmd_filter,
            "tag": self._cmd_tag,
            "report": self._cmd_report,
            "exit": self._cmd_exit,
        }

    def _print_tasks(self, tasks: List[Task]) -> None:
        if not tasks:
            print("Список задач пуст.")
            return
        print(f"{'ID':<4} | {'Статус':<6} | {'Приоритет':<9} | {'Теги':<16} | Название")
        print("-" * 65)
        for t in tasks:
            mark = "[x]" if t.is_done else "[ ]"
            tags_str = ",".join(t.tags) if t.tags else "-"
            print(f"{t.id:<4} | {mark:<6} | {t.priority:<9} | {tags_str:<16} | {t.title}")

    def _cmd_add(self, args: List[str]) -> bool:
        if not args:
            print('Использование: add "Название" [приоритет 1..4] [тег1,тег2]')
            return True
        priority = int(args[1]) if len(args) >= 2 else 2
        tags = [x for x in args[2].split(",") if x] if len(args) >= 3 else []
        task = self._manager.add_task(args[0], priority, tags)
        print(f"Добавлена задача #{task.id}: {task.title}")
        return True

    def _cmd_list(self, _args: List[str]) -> bool:
        self._print_tasks(self._manager.get_all_tasks())
        return True

    def _cmd_done(self, args: List[str]) -> bool:
        if not args:
            print("Использование: done <id>")
            return True
        task = self._manager.complete_task(int(args[0]))
        print(f"Задача #{task.id} отмечена выполненной.")
        return True

    def _cmd_del(self, args: List[str]) -> bool:
        if not args:
            print("Использование: del <id>")
            return True
        task = self._manager.delete_task(int(args[0]))
        print(f"Задача #{task.id} удалена.")
        return True

    def _cmd_undo(self, _args: List[str]) -> bool:
        print("Последнее действие отменено." if self._manager.undo() else "Нечего отменять.")
        return True

    def _cmd_stats(self, _args: List[str]) -> bool:
        st = self._manager.get_stats()
        print(f"Всего: {st['total']} | Выполнено: {st['completed']} | Осталось: {st['remaining']}")
        return True

    def _cmd_filter(self, args: List[str]) -> bool:
        if not args:
            print("Использование: filter <приоритет 1..4>")
            return True
        self._print_tasks(self._manager.get_by_priority(int(args[0])))
        return True

    def _cmd_tag(self, args: List[str]) -> bool:
        if not args:
            print("Использование: tag <имя_тега>")
            return True
        self._print_tasks(self._manager.get_by_tag(args[0]))
        return True

    def _cmd_report(self, args: List[str]) -> bool:
        tasks = self._manager.get_all_tasks()
        print(self._analytics.format_markdown(tasks))
        if args:
            saved = self._analytics.export_markdown(tasks, args[0])
            print(f"Отчет экспортирован в файл: {saved}")
        return True

    def _cmd_exit(self, _args: List[str]) -> bool:
        print("Выход из TaskFlow.")
        return False

    def handle_command(self, raw_line: str) -> bool:
        parts = shlex.split(raw_line.strip())
        if not parts:
            return True
        handler = self._commands.get(parts[0].lower())
        if handler is None:
            print("Команды: add, list, done, del, undo, stats, filter, tag, report, exit")
            return True
        try:
            return handler(parts[1:])
        except ValueError:
            print("Ошибка ввода: числовой параметр указан неверно.")
        except TaskFlowError as err:
            print(f"Ошибка: {err}")
        return True

    def run(self) -> None:
        print("Команды: add, list, done, del, undo, stats, filter, tag, report, exit")
        while True:
            try:
                line = input("taskflow> ")
            except (EOFError, KeyboardInterrupt):
                print("\nВыход.")
                break
            if not self.handle_command(line):
                break
