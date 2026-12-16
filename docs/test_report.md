# Отчет о тестировании TaskFlow (День 7)

## 1. Python Test Suite (pytest)
Все модульные и интеграционные тесты изолированы с помощью FakeStorage и фикстуры 	mp_path:

```text
============================= test session starts =============================
platform win32 -- Python 3.13.2, pytest-9.2.0, pluggy-1.7.0 -- C:\Users\╙ўхэшъ\AppData\Local\Programs\Python\Python313\python.exe
cachedir: .pytest_cache
PyQt6 6.12.1 -- Qt runtime 6.12.1 -- Qt compiled 6.12.0
rootdir: C:\Users\╙ўхэшъ\taskflow\taskflow-practice
plugins: qt-4.5.0
collecting ... collected 34 items

python_app/tests/test_integration.py::test_full_persistence_cycle PASSED [  2%]
python_app/tests/test_integration.py::test_corrupted_json_raises_storage_error PASSED [  5%]
python_app/tests/test_manager.py::test_add_task_success PASSED           [  8%]
python_app/tests/test_manager.py::test_add_invalid_title_raises[] PASSED [ 11%]
python_app/tests/test_manager.py::test_add_invalid_title_raises[  ] PASSED [ 14%]
python_app/tests/test_manager.py::test_add_invalid_title_raises[xy] PASSED [ 17%]
python_app/tests/test_manager.py::test_complete_task_changes_status PASSED [ 20%]
python_app/tests/test_manager.py::test_complete_nonexistent_raises[0] PASSED [ 23%]
python_app/tests/test_manager.py::test_complete_nonexistent_raises[-5] PASSED [ 26%]
python_app/tests/test_manager.py::test_complete_nonexistent_raises[999] PASSED [ 29%]
python_app/tests/test_manager.py::test_delete_task_removes_item PASSED   [ 32%]
python_app/tests/test_manager.py::test_delete_nonexistent_raises PASSED  [ 35%]
python_app/tests/test_manager.py::test_filter_by_priority_exact_match PASSED [ 38%]
python_app/tests/test_manager.py::test_search_by_title_case_insensitive PASSED [ 41%]
python_app/tests/test_manager.py::test_stats_calculation PASSED          [ 44%]
python_app/tests/test_manager.py::test_storage_io_error_propagates PASSED [ 47%]
python_app/tests/test_manager.py::test_undo_restores_previous_state PASSED [ 50%]
python_app/tests/test_validator.py::test_validate_valid_titles[abc] PASSED [ 52%]
python_app/tests/test_validator.py::test_validate_valid_titles[\u041a\u0443\u043f\u0438\u0442\u044c \u043c\u043e\u043b\u043e\u043a\u043e] PASSED [ 55%]
python_app/tests/test_validator.py::test_validate_valid_titles[   \u0417\u0430\u0434\u0430\u0447\u0430 \u0441 \u043f\u0440\u043e\u0431\u0435\u043b\u0430\u043c\u0438   ] PASSED [ 58%]
python_app/tests/test_validator.py::test_validate_invalid_titles_raises[] PASSED [ 61%]
python_app/tests/test_validator.py::test_validate_invalid_titles_raises[  ] PASSED [ 64%]
python_app/tests/test_validator.py::test_validate_invalid_titles_raises[ab] PASSED [ 67%]
python_app/tests/test_validator.py::test_validate_invalid_titles_raises[\t\n] PASSED [ 70%]
python_app/tests/test_validator.py::test_validate_valid_priorities[1] PASSED [ 73%]
python_app/tests/test_validator.py::test_validate_valid_priorities[2] PASSED [ 76%]
python_app/tests/test_validator.py::test_validate_valid_priorities[3] PASSED [ 79%]
python_app/tests/test_validator.py::test_validate_valid_priorities[4] PASSED [ 82%]
python_app/tests/test_validator.py::test_validate_invalid_priorities_raises[0] PASSED [ 85%]
python_app/tests/test_validator.py::test_validate_invalid_priorities_raises[-1] PASSED [ 88%]
python_app/tests/test_validator.py::test_validate_invalid_priorities_raises[-5] PASSED [ 91%]
python_app/tests/test_validator.py::test_validate_invalid_priorities_raises[5] PASSED [ 94%]
python_app/tests/test_validator.py::test_validate_invalid_priorities_raises[100] PASSED [ 97%]
python_app/tests/test_validator.py::test_validate_empty_tag_raises PASSED [100%]

============================= 34 passed in 0.13s ==============================

```

## 2. C++ Test Runner (cpp_app/tests/test_runner.cpp)
Реализован автономный тестовый раннер (9 тестов с MockStorage и std::filesystem::temp_directory_path()):
- 	est_validator_rejects_short_title — PASS
- 	est_validator_rejects_bad_priority — PASS
- 	est_add_and_get_all_tasks — PASS
- 	est_complete_task_updates_flag — PASS
- 	est_complete_nonexistent_throws — PASS
- 	est_delete_task_and_missing_id — PASS
- 	est_filter_and_stats — PASS
- 	est_mock_storage_io_error — PASS
- 	est_csv_storage_integration_temp_file — PASS

## 3. Проверка устойчивости к мутациям (Домашнее задание)
Проверены 3 искусственные мутации в TaskManager (>= в фильтрации по приоритету, отключение снимка истории при удалении, ошибка знака в emaining). Все мутации успешно обнаружены тестами (	est_mutation_guard_*, 	est_stats_calculation, 	est_undo_restores_previous_state).
