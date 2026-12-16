/*
 * Lesson 15: Semaphore
 *
 * A semaphore is a counter that threads wait on and post to.
 *   sem_wait: if count > 0, decrement and continue; else sleep until > 0.
 *   sem_post: increment the count, waking one sleeper.
 * Unlike a mutex, any thread may post, and the count can start above 1.
 */
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h> /* usleep */

#define WORKER_COUNT 5
#define MAX_CONCURRENT 2
#define WORK_MICROSECONDS 200000

/* ---- Part 1: counting semaphore limits concurrency --------------- */

/* Starts at MAX_CONCURRENT: only that many threads can be "inside" the
 * limited section at once (think: a pool of 2 database connections). */
static sem_t slots;

static void *limited_worker(void *arg)
{
    int id = *(int *)arg;

    sem_wait(&slots); /* take a slot, or sleep until one is free */
    printf("worker %d entered\n", id);
    usleep(WORK_MICROSECONDS); /* pretend to work */
    printf("worker %d leaving\n", id);
    sem_post(&slots); /* give the slot back */

    return NULL;
}

/* ---- Part 2: semaphore as a signal ------------------------------- */

/* Starts at 0: the waiter blocks until someone posts. This lets one
 * thread tell another "your input is ready". */
static sem_t data_ready;
static int shared_message = 0;

static void *producer(void *arg)
{
    (void)arg;
    usleep(WORK_MICROSECONDS);
    shared_message = 1234;
    sem_post(&data_ready); /* signal: message is written */
    return NULL;
}

int main(void)
{
    /* sem_init(sem, shared_between_processes, initial_count).
     * 0 means shared only between threads of this process. */
    sem_init(&slots, 0, MAX_CONCURRENT);

    pthread_t workers[WORKER_COUNT];
    int ids[WORKER_COUNT];
    printf("%d workers, but only %d at a time:\n", WORKER_COUNT,
           MAX_CONCURRENT);
    for (int i = 0; i < WORKER_COUNT; i++) {
        ids[i] = i;
        pthread_create(&workers[i], NULL, limited_worker, &ids[i]);
    }
    for (int i = 0; i < WORKER_COUNT; i++) {
        pthread_join(workers[i], NULL);
    }
    sem_destroy(&slots);

    printf("\nwaiting for the producer...\n");
    sem_init(&data_ready, 0, 0);
    pthread_t producer_thread;
    pthread_create(&producer_thread, NULL, producer, NULL);

    sem_wait(&data_ready); /* sleeps until the producer posts */
    printf("received message: %d\n", shared_message);

    pthread_join(producer_thread, NULL);
    sem_destroy(&data_ready);
    return 0;
}
