/*
 * Channel implementation.
 *
 * A condition variable lets a thread sleep until another thread says
 * "something changed". It is always used together with a mutex and
 * re-checked in a loop (wake-ups can be spurious).
 */
#include "channel.h"

void channel_init(struct Channel *channel)
{
    channel->head = 0;
    channel->count = 0;
    channel->closed = false;
    pthread_mutex_init(&channel->lock, NULL);
    pthread_cond_init(&channel->not_full, NULL);
    pthread_cond_init(&channel->not_empty, NULL);
}

void channel_destroy(struct Channel *channel)
{
    pthread_mutex_destroy(&channel->lock);
    pthread_cond_destroy(&channel->not_full);
    pthread_cond_destroy(&channel->not_empty);
}

void channel_send(struct Channel *channel, int value)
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

bool channel_receive(struct Channel *channel, int *value)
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

void channel_close(struct Channel *channel)
{
    pthread_mutex_lock(&channel->lock);
    channel->closed = true;
    pthread_cond_broadcast(&channel->not_empty); /* wake ALL sleepers */
    pthread_mutex_unlock(&channel->lock);
}
