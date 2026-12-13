#ifndef RING_BUFFER_H
#define RING_BUFFER_H

struct ring_buffer {
    int *data;
    int capacity;
    int head;
    int tail;
    int count;
};

int rb_init(struct ring_buffer *rb, int capacity);
void rb_free(struct ring_buffer *rb);
int rb_is_empty(const struct ring_buffer *rb);
int rb_is_full(const struct ring_buffer *rb);
int rb_write(struct ring_buffer *rb, int value);
int rb_read(struct ring_buffer *rb, int *out);

#endif
