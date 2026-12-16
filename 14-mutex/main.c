/*
 * Lesson 14: Mutex (mutual exclusion)
 *
 * A mutex is a lock that only one thread can hold at a time. It protects
 * data that several threads read and write.
 */
#include <pthread.h>
#include <stdio.h>

#define WORKER_COUNT 4
#define INCREMENTS_PER_WORKER 100000

static long unsafe_counter = 0;
static long safe_counter = 0;
static pthread_mutex_t counter_lock = PTHREAD_MUTEX_INITIALIZER;

/* counter++ is really three steps: read, add, write. Two threads can
 * read the same value and both write back value+1, losing an update.
 * The final total is usually LESS than expected and changes per run. */
static void *increment_unsafe(void *arg)
{
    (void)arg; /* unused */
    for (int i = 0; i < INCREMENTS_PER_WORKER; i++) {
        unsafe_counter++;
    }
    return NULL;
}

/* Only one thread at a time can hold the lock, so the read-add-write
 * sequence is never interleaved. Keep locked sections short, and always
 * unlock on every path (a forgotten unlock freezes the other threads). */
static void *increment_safe(void *arg)
{
    (void)arg;
    for (int i = 0; i < INCREMENTS_PER_WORKER; i++) {
        pthread_mutex_lock(&counter_lock);
        safe_counter++;
        pthread_mutex_unlock(&counter_lock);
    }
    return NULL;
}

/* Start WORKER_COUNT threads running worker, then wait for all. */
static void run_workers(void *(*worker)(void *))
{
    pthread_t threads[WORKER_COUNT];
    for (int i = 0; i < WORKER_COUNT; i++) {
        pthread_create(&threads[i], NULL, worker, NULL);
    }
    for (int i = 0; i < WORKER_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main(void)
{
    long expected = (long)WORKER_COUNT * INCREMENTS_PER_WORKER;

    run_workers(increment_unsafe);
    printf("without lock: %ld (expected %ld) <- a data race, often wrong\n",
           unsafe_counter, expected);

    run_workers(increment_safe);
    printf("with mutex:   %ld (expected %ld)\n", safe_counter, expected);

    /* Rules of thumb:
     * - One mutex guards one piece of data; name them together.
     * - Never lock the same (non-recursive) mutex twice in one thread:
     *   that is a deadlock.
     * - If two locks are needed, always take them in the same order.
     * Detect races with `gcc -fsanitize=thread` or
     * `valgrind --tool=helgrind ./build/mutex`. */
    return 0;
}
