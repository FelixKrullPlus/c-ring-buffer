#include <assert.h>
#include <stdio.h>

#include "ring_buffer.h"

static void test_write_until_full(void)
{
    struct ring_buffer rb;

    assert(rb_init(&rb, 3) == 0);
    assert(rb_is_empty(&rb));

    assert(rb_write(&rb, 10) == 0);
    assert(rb_write(&rb, 20) == 0);
    assert(rb_write(&rb, 30) == 0);

    assert(rb_is_full(&rb));
    assert(rb_write(&rb, 40) == -1);

    rb_free(&rb);
}

static void test_read_empty(void)
{
    struct ring_buffer rb;
    int v = 0;
    assert(rb_init(&rb, 3) == 0);
    assert(rb_read(&rb,&v) == -1);
    rb_free(&rb);
}

static void test_wrap_around(void)
{
    struct ring_buffer rb;
    int v =0;
    assert(rb_init(&rb, 4) == 0);
    assert(rb_is_empty(&rb));

    assert(rb_write(&rb, 10) == 0);
    assert(rb_write(&rb, 20) == 0);
    assert(rb_write(&rb, 30) == 0);
    assert(rb_write(&rb, 40) == 0);

    assert(rb_read(&rb, &v) == 0);
    assert(v == 10);
    assert(rb_read(&rb, &v) == 0);
    assert(v == 20);

    assert(rb_write(&rb, 50) == 0);
    assert(rb_write(&rb, 60) == 0);

    assert(rb_read(&rb, &v) == 0);
    assert(v == 30);
    assert(rb_read(&rb, &v) == 0);
    assert(v == 40);
    assert(rb_read(&rb, &v) == 0);
    assert(v == 50);
    assert(rb_read(&rb, &v) == 0);
    assert(v == 60);

    assert(rb_is_empty(&rb));
    rb_free(&rb);
}

static void test_bad_capacity(void)
{
    struct ring_buffer rb;
    assert(rb_init(&rb, 0) == -1);
    assert(rb_init(&rb, -1) == -1);
}

int main(void)
{
    test_bad_capacity();
    test_write_until_full();
    test_read_empty();
    test_wrap_around();

    printf("all tests passed\n");
    return 0;
}
