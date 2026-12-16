import shlex
from typing import List
from taskflow.manager import TaskManager
from taskflow.models import Task
from taskflow.exceptions import TaskFlowError

class CLIController:
    def __init__(self, manager: TaskManager) -> None:
        self._manager = manager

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

    def handle_command(self, raw_line: str) -> bool:
        parts = shlex.split(raw_line.strip())
        if not parts:
            return True
        cmd = parts[0].lower()

        try:
            if cmd == "exit":
                print("Выход из TaskFlow.")
                return False
            elif cmd == "add":
                if len(parts) < 2:
                    print("Использование: add \"Название\" [приоритет 1..4] [тег1,тег2]")
                    return True
                title = parts[1]
                priority = int(parts[2]) if len(parts) >= 3 else 2
                tags = [x for x in parts[3].split(",") if x] if len(parts) >= 4 else []
                task = self._manager.add_task(title, priority, tags)
                print(f"Добавлена задача #{task.id}: {task.title}")
            elif cmd == "list":
                self._print_tasks(self._manager.get_all_tasks())
            elif cmd == "done":
                if len(parts) < 2:
                    print("Использование: done <id>")
                    return True
                task = self._manager.complete_task(int(parts[1]))
                print(f"Задача #{task.id} отмечена выполненной.")
            elif cmd == "del":
                if len(parts) < 2:
                    print("Использование: del <id>")
                    return True
                task = self._manager.delete_task(int(parts[1]))
                print(f"Задача #{task.id} удалена.")
            elif cmd == "undo":
                if self._manager.undo():
                    print("Последнее действие отменено.")
                else:
                    print("Нечего отменять.")
            elif cmd == "stats":
                st = self._manager.get_stats()
                print(f"Всего: {st['total']} | Выполнено: {st['completed']} | Осталось: {st['remaining']}")
            elif cmd == "filter":
                if len(parts) < 2:
                    print("Использование: filter <приоритет 1..4>")
                    return True
                self._print_tasks(self._manager.get_by_priority(int(parts[1])))
            else:
                print("Команды: add, list, done, del, undo, stats, filter, exit")
        except ValueError:
            print("Ошибка ввода: числовой параметр указан неверно.")
        except TaskFlowError as err:
            print(f"Ошибка: {err}")
        return True

    def run(self) -> None:
        print("Команды: add, list, done, del, undo, stats, filter, exit")
        while True:
            try:
                line = input("taskflow> ")
            except (EOFError, KeyboardInterrupt):
                print("\nВыход.")
                break
            if not self.handle_command(line):
                break
