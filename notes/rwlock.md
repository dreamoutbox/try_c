# Read-write lock (rwlock) in C

**Date:** 2026-12-16

## Summary
C itself has no locks, but POSIX threads provide `pthread_rwlock_t`: many
threads may hold it for reading at once, or exactly one thread may hold it for
writing (with no readers). It beats a plain mutex only when reads are frequent
and writes are rare. Example lesson: `17-rwlock/main.c`.

## Key points
- Rules: readers share, a writer is exclusive. Readers block while a writer
  holds or waits for the lock; a writer waits until all readers leave.
- A mutex serializes everyone, even pure readers. A rwlock lets readers
  overlap, which helps when reads are long enough to run in parallel.
- It is not free: higher per-operation cost than a mutex. For short critical
  sections a plain mutex is often faster. Measure before choosing.
- Never write while holding only a read lock (data race).
- Never upgrade read -> write while holding the read lock: deadlock (two
  upgraders wait on each other forever). Unlock, take the write lock, then
  re-check your condition because data may have changed in between.
- Starvation: constant readers can starve a writer. Behavior is
  implementation-defined; glibc prefers readers by default, switchable with
  `pthread_rwlockattr_setkind_np`.
- Do not lock the same rwlock twice in one thread for writing (deadlock).
- Always pair lock/unlock on every path; call `pthread_rwlock_destroy` when
  done (needed for dynamically initialized locks).
- Static init: `PTHREAD_RWLOCK_INITIALIZER`. Dynamic: `pthread_rwlock_init`.
- Variants: `pthread_rwlock_tryrdlock` / `trywrlock` (non-blocking, return
  `EBUSY`), and `timedrdlock` / `timedwrlock` (give up after a deadline).
- Guard one data structure with one lock; keep the lock next to its data.
- helgrind showed "possible data race" reports inside `printf` for the
  lesson; these were stdio internals, not the guarded variable. Do not
  confuse them with real races.

## Code / commands
```c
static pthread_rwlock_t config_lock = PTHREAD_RWLOCK_INITIALIZER;

/* reader: many at once */
pthread_rwlock_rdlock(&config_lock);
use(config);
pthread_rwlock_unlock(&config_lock);

/* writer: exclusive */
pthread_rwlock_wrlock(&config_lock);
config.version++;
pthread_rwlock_unlock(&config_lock);

pthread_rwlock_destroy(&config_lock);
```

```bash
./17-rwlock/run.sh
man 3 pthread_rwlock_rdlock
```

## Open questions / next steps
- Benchmark mutex vs rwlock with long and short read sections to see where the
  rwlock actually wins.
- Compare with alternatives: atomics, copy-on-write snapshots, RCU.
