#include "ringbuffer.h"

static Buffer kbd_buffer = {0};

int rb_is_empty(Buffer *kbd_buffer){
    if (kbd_buffer->head == kbd_buffer->tail){
        return -1;
    }
    return 0;
}

int rb_is_full(Buffer *kbd_buffer){
    if (((kbd_buffer->head + 1) & RING_MASK) == kbd_buffer->tail){
        return -1;
    }
    return 0;
}

int rb_pop(Buffer *kbd_buffer){
    if (rb_is_empty(kbd_buffer)){
        return -1;
    }

    int value = kbd_buffer->arr[(kbd_buffer->tail) & RING_MASK];
    kbd_buffer->tail = (kbd_buffer->tail + 1) & RING_MASK;
    return value;
}

int rb_push(Buffer *kbd_buffer, int letter){
    if (rb_is_full(kbd_buffer)){
        return -1;
    }

    kbd_buffer->arr[kbd_buffer->head] = letter;
    kbd_buffer->head = (kbd_buffer->head + 1) & RING_MASK;
    return 0;
}
