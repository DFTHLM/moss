#ifndef RINGBUFFER_H
#define RINGBUFFER_H

#define SIZE 128
#define RING_MASK 127

typedef struct {
    int arr[128];
    volatile int head;
    volatile int tail;
} Buffer;

int rb_is_empty(Buffer *buffer);
int rb_is_full(Buffer *buffer);
int rb_pop(Buffer *buffer);
int rb_push(Buffer *buffer, int letter);

#endif
