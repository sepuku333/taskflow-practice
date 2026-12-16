from datetime import datetime
from pathlib import Path

class AppLogger:
    def __init__(self, log_path: str = "logs/taskflow.log", max_bytes: int = 50 * 1024) -> None:
        self.log_path = Path(log_path)
        self.max_bytes = max_bytes
        self.log_path.parent.mkdir(parents=True, exist_ok=True)

    def _rotate_if_needed(self) -> None:
        if self.log_path.exists() and self.log_path.stat().st_size >= self.max_bytes:
            backup_path = self.log_path.with_name(f"{self.log_path.name}.1")
            if backup_path.exists():
                backup_path.unlink()
            self.log_path.rename(backup_path)

    def _write(self, level: str, module: str, message: str) -> None:
        self._rotate_if_needed()
        timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
        line = f"[{timestamp}] [{level}] [{module}] {message}\n"
        with self.log_path.open("a", encoding="utf-8") as f:
            f.write(line)

    def info(self, module: str, message: str) -> None:
        self._write("INFO", module, message)

    def warning(self, module: str, message: str) -> None:
        self._write("WARNING", module, message)

    def error(self, module: str, message: str) -> None:
        self._write("ERROR", module, message)
