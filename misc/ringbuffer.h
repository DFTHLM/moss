#ifndef RINGBUFFER_H
#define RINGBUFFER_H

#define SIZE 128
#define RING_MASK 127

typedef struct {
    int arr[128];
    volatile int head;
    volatile int tail;
} Buffer;

int is_empty(Buffer *buffer);
int is_full(Buffer *buffer);
int pop(Buffer *buffer);
int push(Buffer *buffer, int letter);

#endif
