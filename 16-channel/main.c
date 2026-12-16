/*
 * Lesson 16: Channel
 *
 * C has no built-in channel (like Go's chan). A channel is a thread-safe
 * queue: one side sends values, the other receives them, and nobody
 * shares variables directly. The implementation lives in channel.c /
 * channel.h (a mutex plus two condition variables); this file only
 * uses it, which is how multi-file C programs are normally organized.
 */
#include <pthread.h>
#include <stdio.h>

#include "channel.h"

#define ITEM_COUNT 8
#define CONSUMER_COUNT 2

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
