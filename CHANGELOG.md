# Changelog

## - 2026-12-16
### Added
- Модуль аналитики AnalyticsService (nalytics.py, nalytics.hpp/nalytics.cpp) с расчетом процента выполнения, распределения по приоритетам и топ-3 тегов по принципу OCP.
- Команда CLI eport [filename.md] для вывода и экспорта Markdown-сводки.
- Автоматический CI-пайплайн GitHub Actions (.github/workflows/ci.yml) для pytest, uff, mypy и CMake.
- Сборка на базе pyproject.toml и CMakeLists.txt со строгими флагами компилятора.
- Оптимизация ядра TaskManager до O(1), обратный индекс по тегам и пакетная запись lush().
