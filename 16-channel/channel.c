/*
 * Lesson 16: Channel
 *
 * C has no built-in channel (like Go's chan). A channel is a thread-safe
 * queue: one side sends values, the other receives them, and nobody
 * shares variables directly. We build one from a mutex and two
 * condition variables.
 *
 * A condition variable lets a thread sleep until another thread says
 * "something changed". It is always used together with a mutex and
 * re-checked in a loop (wake-ups can be spurious).
 */
#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>

#define CHANNEL_CAPACITY 3
#define ITEM_COUNT 8
#define CONSUMER_COUNT 2

/* A bounded channel of ints: send blocks when full, receive blocks
 * when empty. Fields are protected by `lock`. */
struct Channel {
    int items[CHANNEL_CAPACITY];
    int head;  /* index of the oldest item */
    int count; /* number of items stored */
    bool closed;
    pthread_mutex_t lock;
    pthread_cond_t not_full;
    pthread_cond_t not_empty;
};

static void channel_init(struct Channel *channel)
{
    channel->head = 0;
    channel->count = 0;
    channel->closed = false;
    pthread_mutex_init(&channel->lock, NULL);
    pthread_cond_init(&channel->not_full, NULL);
    pthread_cond_init(&channel->not_empty, NULL);
}

static void channel_destroy(struct Channel *channel)
{
    pthread_mutex_destroy(&channel->lock);
    pthread_cond_destroy(&channel->not_full);
    pthread_cond_destroy(&channel->not_empty);
}

/* Put value in the channel, waiting while it is full. */
static void channel_send(struct Channel *channel, int value)
{
    pthread_mutex_lock(&channel->lock);
    while (channel->count == CHANNEL_CAPACITY) {
        /* Atomically unlocks, sleeps, and relocks when woken. */
        pthread_cond_wait(&channel->not_full, &channel->lock);
    }
    int tail = (channel->head + channel->count) % CHANNEL_CAPACITY;
    channel->items[tail] = value;
    channel->count++;
    pthread_cond_signal(&channel->not_empty);
    pthread_mutex_unlock(&channel->lock);
}

/* Take the oldest value, waiting while empty.
 * Returns false when the channel is closed AND drained: no more data. */
static bool channel_receive(struct Channel *channel, int *value)
{
    pthread_mutex_lock(&channel->lock);
    while (channel->count == 0 && !channel->closed) {
        pthread_cond_wait(&channel->not_empty, &channel->lock);
    }
    if (channel->count == 0) {
        pthread_mutex_unlock(&channel->lock);
        return false;
    }
    *value = channel->items[channel->head];
    channel->head = (channel->head + 1) % CHANNEL_CAPACITY;
    channel->count--;
    pthread_cond_signal(&channel->not_full);
    pthread_mutex_unlock(&channel->lock);
    return true;
}

/* Tell receivers no more values will come, so they can stop. */
static void channel_close(struct Channel *channel)
{
    pthread_mutex_lock(&channel->lock);
    channel->closed = true;
    pthread_cond_broadcast(&channel->not_empty); /* wake ALL sleepers */
    pthread_mutex_unlock(&channel->lock);
}

struct ConsumerArgs {
    struct Channel *channel;
    int id;
};

static void *consumer(void *arg)
{
    struct ConsumerArgs *args = arg;
    int value = 0;
    while (channel_receive(args->channel, &value)) {
        printf("  consumer %d got %d\n", args->id, value);
    }
    printf("  consumer %d: channel closed, done\n", args->id);
    return NULL;
}

int main(void)
{
    struct Channel channel;
    channel_init(&channel);

    pthread_t consumers[CONSUMER_COUNT];
    struct ConsumerArgs args[CONSUMER_COUNT];
    for (int i = 0; i < CONSUMER_COUNT; i++) {
        args[i].channel = &channel;
        args[i].id = i;
        pthread_create(&consumers[i], NULL, consumer, &args[i]);
    }

    /* main is the producer. With capacity 3, it must wait whenever the
     * consumers fall behind: that is "backpressure". */
    for (int value = 1; value <= ITEM_COUNT; value++) {
        printf("sending %d\n", value);
        channel_send(&channel, value);
    }
    channel_close(&channel);

    for (int i = 0; i < CONSUMER_COUNT; i++) {
        pthread_join(consumers[i], NULL);
    }
    channel_destroy(&channel);
    return 0;
}
