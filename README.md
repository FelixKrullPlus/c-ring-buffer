# c-ring-buffer

用 C11 写的整数环形缓冲区（FIFO），容量在初始化时指定。

## 构建和运行

需要 gcc 和 make。

```bash
make        # 编译演示程序
make run    # 运行演示程序
make test   # 编译并运行单元测试
make clean  # 删除编译产物
```

编译时开启了 AddressSanitizer 和 UndefinedBehaviorSanitizer。

## 用法

```c
#include <stdio.h>

#include "ring_buffer.h"

int main(void)
{
    struct ring_buffer rb;
    int v;

    if (rb_init(&rb, 4) != 0) {
        return 1;
    }

    rb_write(&rb, 10);

    if (rb_read(&rb, &v) == 0) {
        printf("%d\n", v);
    }

    rb_free(&rb);
    return 0;
}
```

| 函数 | 作用 | 返回值 |
|---|---|---|
| `rb_init` | 分配内存并初始化 | 成功 0；容量小于等于 0 或内存不足 -1 |
| `rb_free` | 释放内存 | 无 |
| `rb_write` | 写入一个数 | 成功 0；已满 -1 |
| `rb_read` | 读出最早写入的数 | 成功 0；为空 -1 |
| `rb_is_empty` | 是否为空 | 是 1；否 0 |
| `rb_is_full` | 是否已满 | 是 1；否 0 |

## 设计

### 怎么区分空和满

空和满的时候head tail相等 ,无法区分，所以另外增加count来记录当前环内的数据量,判断rb->count = 0 || capacity 即可

### 为什么 `rb_read` 用指针参数返回数据

因为read既要传递值到函数外的变量中又要传递当前缓冲区是否为空的信号，两者可能混淆，因此返回值只表示缓冲区是否为空，数据通过指针传递。

## 限制

- 只能存 `int`
- 不是线程安全的，也不能直接在中断和主循环之间共用
