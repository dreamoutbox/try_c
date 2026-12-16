/*
 * Channel: a thread-safe bounded queue of ints.
 *
 * send blocks while the channel is full; receive blocks while it is empty.
 * Built from one mutex and two condition variables (see channel.c).
 */
#ifndef CHANNEL_H
#define CHANNEL_H

#include <pthread.h>
#include <stdbool.h>

#define CHANNEL_CAPACITY 3

/* Fields are protected by `lock`. Treat them as private: use the
 * channel_* functions instead of touching them directly. */
struct Channel {
    int items[CHANNEL_CAPACITY];
    int head;  /* index of the oldest item */
    int count; /* number of items stored */
    bool closed;
    pthread_mutex_t lock;
    pthread_cond_t not_full;
    pthread_cond_t not_empty;
};

void channel_init(struct Channel *channel);
void channel_destroy(struct Channel *channel);

/* Put value in the channel, waiting while it is full. */
void channel_send(struct Channel *channel, int value);

/* Take the oldest value into *value, waiting while empty.
 * Returns false when the channel is closed AND drained: no more data. */
bool channel_receive(struct Channel *channel, int *value);

/* Tell receivers no more values will come, so they can stop. */
void channel_close(struct Channel *channel);

#endif /* CHANNEL_H */
