# TaskFlow CLI v1.0.0

Модульный консольный трекер задач, разработанный в рамках учебной практики по принципам SOLID, Clean Architecture, Event-Driven Design и Open/Closed Principle на двух языках: **Python 3.10+** и **C++17**.

## Архитектура проекта

- **models** (models.py / models.hpp) — сущности Task, перечисления уровней приоритета Priority (1..4) и статусов TaskStatus.
- **validator** (alidator.py / alidator.cpp) — проверка корректности входных данных и выброс ValidationError.
- **exceptions & logger** (exceptions.*, logger.*) — иерархия исключений TaskFlowError и файловое логирование с ротацией при 50 КБ.
- **storage** (storage.py / storage.cpp) — постоянное хранение в JSON (Python) и CSV с экранированием ; (C++), автоматическое резервное копирование в .bak и восстановление.
- **events & history** (events.*, history.*) — шина событий EventBus (Observer) и стек снимков состояния HistoryManager (Memento) для команды undo.
- **manager** (manager.py / manager.cpp) — ядро бизнес-логики со сложностью поиска O(1) (dict / std::unordered_map), обратным индексом по тегам 	ag -> set[task_id] и пакетным сохранением lush().
- **analytics** (nalytics.py / nalytics.cpp) — независимый модуль аналитики (подключен по принципу OCP без изменения ядра) и экспорта сводок в Markdown.
- **cli** (cli.py / cli.cpp) — консольный контроллер на базе таблицы диспетчеризации команд (Command Dispatch Table).

## Установка, сборка и запуск

### Python 3.10+
- Запуск приложения: python python_app/main.py
- Запуск тестов (39 unit- и интеграционных тестов): pytest python_app/tests -v
- Нагрузочный тест (20 000 операций + 50 000 задач): python python_app/benchmark.py

### C++17 (CMake)
- Конфигурация: cmake -S cpp_app -B cpp_app/build
- Сборка: cmake --build cpp_app/build
- Тесты: ctest --test-dir cpp_app/build --output-on-failure

## Команды CLI
- dd "Название" [приоритет 1..4] [тег1,тег2] — добавить задачу
- list — вывести все задачи
- done <id> — отметить задачу выполненной
- del <id> — удалить задачу
- undo — отменить последнее изменение
- ilter <1..4> / 	ag <имя> — фильтрация по приоритету или тегу (O(1))
- stats — краткая сводка
- eport [file.md] — вывести аналитику и экспортировать в Markdown
- exit — выход из программы

## Производительность (День 8)
- Переход со списка O(N) на хеш-таблицы O(1) + пакетное сохранение lush() ускорил обработку 20 000 вставок и 10 000 обновлений более чем в **25 раз** (~0.12 сек вместо ~3.20 сек с дисковым I/O).
- Обратный индекс по тегам на 50 000 задач ускоряет выборку get_by_tag() более чем в **40 раз** по сравнению с линейным поиском.
