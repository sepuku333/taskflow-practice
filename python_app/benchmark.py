import time
import tracemalloc
from pathlib import Path
from taskflow.storage import JsonStorage
from taskflow.events import EventBus
from taskflow.manager import TaskManager

def run_benchmarks():
    db_file = Path("data/bench_opt.json")
    bak_file = db_file.with_suffix(".bak")
    for f in (db_file, bak_file):
        if f.exists():
            f.unlink()

    storage = JsonStorage(str(db_file))
    mgr = TaskManager(storage=storage, bus=EventBus(), auto_save=False)

    tracemalloc.start()
    t0 = time.perf_counter()
    for i in range(1, 20001):
        mgr.add_task(f"Task #{ i}", (i % 4) + 1, [f"tag_{ i % 100 }"])
    for i in range(1, 10001):
        mgr.complete_task(i * 2)
    mgr.flush()
    dt_20k = time.perf_counter() - t0
    _, peak_20k = tracemalloc.get_traced_memory()
    tracemalloc.stop()

    for i in range(20001, 50001):
        mgr.add_task(f"Task #{ i }", (i % 4) + 1, [f"tag_{ i % 100 }"])

    t_lin = time.perf_counter()
    for _ in range(2000):
        _ = [t for t in mgr.get_all_tasks() if "tag_42" in t.tags]
    dt_linear_tag = time.perf_counter() - t_lin

    t_idx = time.perf_counter()
    for _ in range(2000):
        _ = mgr.get_by_tag("tag_42")
    dt_index_tag = time.perf_counter() - t_idx

    for f in (db_file, bak_file):
        if f.exists():
            f.unlink()

    speedup = dt_linear_tag / max(dt_index_tag, 1e-9)
    print(f"20 000 add + 10 000 complete + flush: {dt_20k:.4f}s | Peak RAM: {peak_20k / 1024:.1f} KB")
    print(f"50 000 tasks (2000 tag queries): O(N)={dt_linear_tag:.4f}s vs O(1) index={dt_index_tag:.4f}s (speedup: {speedup:.1f}x)")

if __name__ == "__main__":
    run_benchmarks()
