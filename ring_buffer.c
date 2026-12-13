#include <stdlib.h>

#include "ring_buffer.h"

int rb_init(struct ring_buffer *rb, int capacity)
{
    if (capacity <= 0)
    {
        return -1;
    }
    rb->data = malloc(capacity * sizeof(int));
    if (rb->data == NULL)
    {
        return -1;
    }
    rb->capacity = capacity;
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
    return 0;
}

void rb_free(struct ring_buffer *rb)
{
    free(rb->data);
    rb->data = NULL;
}

int rb_is_empty(const struct ring_buffer *rb)
{
    return rb->count == 0;
}

int rb_is_full(const struct ring_buffer *rb)
{
    return rb->count == rb->capacity;
}

int rb_write(struct ring_buffer *rb, int value)
{
    if (rb_is_full(rb))
    {
        return -1;
    }
    rb->data[rb->tail] = value;
    rb->tail = (rb->tail+1)%rb->capacity;
    rb->count += 1;
    return 0;
}

int rb_read(struct ring_buffer *rb, int *out)
{
    if (rb_is_empty(rb))
    {
        return -1;
    }
    *out = rb->data[rb->head];
    rb->head = (rb->head+1) %rb->capacity;
    rb->count = rb->count-1;
    return 0;
}
