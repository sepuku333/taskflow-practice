APP_NAME = "TaskFlow CLI"
VERSION = "0.1.0"

PRIORITIES = {
    "LOW": 1,
    "MEDIUM": 2,
    "HIGH": 3,
    "CRITICAL": 4
}

def get_banner() -> str:
    return f"{APP_NAME} v{VERSION} — Модульный трекер задач"

def is_valid_priority(level: int | str) -> bool:
    if isinstance(level, int):
        return level in PRIORITIES.values()
    if isinstance(level, str):
        return level.upper() in PRIORITIES
    return False
