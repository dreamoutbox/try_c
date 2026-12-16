/*
 * Lesson 17: Read-write lock
 *
 * A mutex lets ONE thread in at a time, even if all of them only read.
 * A read-write lock allows:
 *   - many readers at the same time, OR
 *   - exactly one writer, with no readers.
 * It pays off when data is read often and changed rarely.
 */
#include <pthread.h>
#include <stdio.h>
#include <unistd.h> /* usleep */

#define READER_COUNT 3
#define WRITE_COUNT 2
#define READS_PER_READER 3
#define WORK_MICROSECONDS 100000

/* The shared data and the lock that guards it live together. */
static int config_version = 1;
static pthread_rwlock_t config_lock = PTHREAD_RWLOCK_INITIALIZER;

static void *reader(void *arg)
{
    int id = *(int *)arg;

    for (int i = 0; i < READS_PER_READER; i++) {
        /* Shared lock: other readers may hold it at the same time, so
         * you will see several "reading" lines before any "done". */
        pthread_rwlock_rdlock(&config_lock);
        printf("reader %d: reading version %d\n", id, config_version);
        usleep(WORK_MICROSECONDS); /* pretend to use the data */
        printf("reader %d: done\n", id);
        pthread_rwlock_unlock(&config_lock);

        usleep(WORK_MICROSECONDS / 2);
    }
    return NULL;
}

static void *writer(void *arg)
{
    (void)arg; /* unused */

    for (int i = 0; i < WRITE_COUNT; i++) {
        usleep(WORK_MICROSECONDS * 2);

        /* Exclusive lock: waits until all readers leave, and blocks new
         * ones until it is released. Writing under a read lock would be
         * a data race. */
        pthread_rwlock_wrlock(&config_lock);
        config_version++;
        printf("WRITER: updated to version %d\n", config_version);
        pthread_rwlock_unlock(&config_lock);
    }
    return NULL;
}

int main(void)
{
    pthread_t readers[READER_COUNT];
    int ids[READER_COUNT];
    pthread_t writer_thread;

    for (int i = 0; i < READER_COUNT; i++) {
        ids[i] = i;
        pthread_create(&readers[i], NULL, reader, &ids[i]);
    }
    pthread_create(&writer_thread, NULL, writer, NULL);

    for (int i = 0; i < READER_COUNT; i++) {
        pthread_join(readers[i], NULL);
    }
    pthread_join(writer_thread, NULL);

    pthread_rwlock_destroy(&config_lock);

    /* Trade-offs:
     * - A rwlock is slower than a mutex per operation; use it only when
     *   reads are frequent, long enough to overlap, and writes are rare.
     * - Never upgrade a read lock to a write lock while holding it:
     *   that deadlocks. Unlock, then take the write lock.
     * - Writers can starve if readers keep arriving; implementations
     *   differ in which side they favor. */
    return 0;
}
