#include <stdio.h>
#include <stdlib.h>

struct ring_buffer {
    int *data;
    int capacity;
    int head;
    int tail;
    int count;
};

int rb_init(struct ring_buffer *rb, int capacity)
{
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

int main(void)
{
    struct ring_buffer rb;

    if (rb_init(&rb, 4) != 0) {
        printf("init failed\n");
        return 1;
    }

    printf("capacity = %d, head = %d, tail = %d, count = %d\n",
           rb.capacity, rb.head, rb.tail, rb.count);

    printf("empty = %d, full = %d\n", rb_is_empty(&rb), rb_is_full(&rb));

    for (int i = 1; i <= 5; i++) {
        int ret = rb_write(&rb, i * 10);
        printf("write %d: ret = %d, tail = %d, count = %d\n",
               i * 10, ret, rb.tail, rb.count);
    }

    printf("empty = %d, full = %d\n", rb_is_empty(&rb), rb_is_full(&rb));
    int v;
    while(rb_read(&rb, &v) == 0)
    {
        printf("read %d\n", v);
    }
    rb_free(&rb);
    return 0;
}
