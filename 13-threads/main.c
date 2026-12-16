/*
 * Lesson 13: Threads (POSIX pthreads) - the basics
 *
 * A thread is an independent flow of execution inside one process.
 * All threads share the same memory (globals and heap). Sharing data
 * safely is the next lessons' topic (mutex, semaphore, channel); here we
 * only start threads, give them input, and collect their output.
 */
#include <pthread.h>
#include <stdio.h>

#define WORKER_COUNT 4

/* A thread function must have this exact shape: take one void *
 * argument and return a void *. We pass data in via the argument. */
static void *say_hello(void *arg)
{
    int id = *(int *)arg;
    printf("hello from thread %d\n", id);
    return NULL;
}

struct SumJob {
    const int *numbers; /* input: where to start */
    int length;         /* input: how many to add */
    long result;        /* output: written by the thread */
};

/* Each thread works on its own SumJob, so no lock is needed: they
 * share nothing that is written by more than one thread. */
static void *sum_range(void *arg)
{
    struct SumJob *job = arg;
    job->result = 0;
    for (int i = 0; i < job->length; i++) {
        job->result += job->numbers[i];
    }
    return NULL;
}

/* Threads can also return a value through pthread_join. The pointer
 * must outlive the thread, so we return a static, not a local. */
static void *return_answer(void *arg)
{
    (void)arg; /* unused */
    static int answer = 42;
    return &answer;
}

int main(void)
{
    /* Part 1: create and join.
     * Each thread gets its own id variable: passing &i of the loop
     * variable would be a bug, since i changes while threads read it.
     * Thread output order is not guaranteed. */
    pthread_t threads[WORKER_COUNT];
    int ids[WORKER_COUNT];
    for (int i = 0; i < WORKER_COUNT; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, say_hello, &ids[i]);
    }
    /* join waits for a thread to finish. Without it, main could return
     * (ending the whole process) before threads are done. */
    for (int i = 0; i < WORKER_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    /* Part 2: split an array between two threads, then combine. */
    int numbers[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    struct SumJob jobs[2] = {
        {.numbers = numbers, .length = 5},
        {.numbers = numbers + 5, .length = 5},
    };
    pthread_t sum_threads[2];
    for (int i = 0; i < 2; i++) {
        pthread_create(&sum_threads[i], NULL, sum_range, &jobs[i]);
    }
    for (int i = 0; i < 2; i++) {
        pthread_join(sum_threads[i], NULL);
    }
    printf("\nsum of halves: %ld + %ld = %ld\n", jobs[0].result,
           jobs[1].result, jobs[0].result + jobs[1].result);

    /* Part 3: the return value of the thread function. */
    pthread_t answer_thread;
    void *returned = NULL;
    pthread_create(&answer_thread, NULL, return_answer, NULL);
    pthread_join(answer_thread, &returned);
    printf("thread returned: %d\n", *(int *)returned);

    return 0;
}
