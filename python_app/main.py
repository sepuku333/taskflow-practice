from taskflow.config import get_banner
from taskflow.service import StubTaskManager

if __name__ == "__main__":
    print(get_banner())
    manager = StubTaskManager()
    print("Тестовые задачи:", manager.get_all_tasks())
