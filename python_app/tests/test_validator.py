import pytest
from taskflow.validator import validate_task_data
from taskflow.exceptions import ValidationError

@pytest.mark.parametrize("valid_title", ["abc", "Купить молоко", "   Задача с пробелами   "])
def test_validate_valid_titles(valid_title):
    validate_task_data(valid_title, 2, ["work"])

@pytest.mark.parametrize("bad_title", ["", "  ", "ab", "\t\n"])
def test_validate_invalid_titles_raises(bad_title):
    with pytest.raises(ValidationError):
        validate_task_data(bad_title, 2)

@pytest.mark.parametrize("valid_prio", [1, 2, 3, 4])
def test_validate_valid_priorities(valid_prio):
    validate_task_data("Валидная задача", valid_prio)

@pytest.mark.parametrize("bad_prio", [0, -1, -5, 5, 100])
def test_validate_invalid_priorities_raises(bad_prio):
    with pytest.raises(ValidationError):
        validate_task_data("Валидная задача", bad_prio)

def test_validate_empty_tag_raises():
    with pytest.raises(ValidationError):
        validate_task_data("Валидная задача", 2, ["ok", "   "])
