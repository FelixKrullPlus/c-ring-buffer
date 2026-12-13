#include <stdio.h>

#include "ring_buffer.h"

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
