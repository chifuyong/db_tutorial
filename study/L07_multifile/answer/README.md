# L07 练习参考答案

## 练习 1：去掉 `counter` 的 `static`

把 `counter.c` 改成：

```c
int counter = 0;   /* 去掉 static：变成全局符号 */
```

重新编译后 `nm counter.o`：

```text
0000000000000000 B counter        # 从 b（本地）变成 B（全局）
...
```

影响：任何别的 `.c` 只要写 `extern int counter;` 就能直接读写它，封装被破坏。
`static` 的价值就是「状态仍然存在、但外部无法按名字访问」，只能通过 `counter_get()` 这种接口读。

> 注意：`counter` 初值 0，所以节是 `.bss`，符号是 `B`；若是非零初值则是 `.data` 的 `D`。

## 练习 2：把变量定义放进头文件

`app.h` 里写：

```c
int helper_value = 100;   /* 这是定义，不是声明！ */
```

两个 `.c` 都 `#include "app.h"` 后，各自的目标文件里都会有 `helper_value` 的定义，
链接时报：

```text
/usr/bin/ld: b.o:(.data+0x0): multiple definition of `helper_value';
a.o:(.data+0x0): first defined here
```

正确做法：头文件里只写 `extern int helper_value;`（声明），在**某一个** `.c` 里写定义。

## 练习 3：通过接口间接访问私有 static 变量

在 `counter.c` 中：

```c
int counter_peek(void)   /* 全局符号 T，外部可调用 */
{
    return internal_calls;   /* 内部可以访问 static 变量 */
}
```

在 `app.h` 中声明：

```c
int counter_peek(void);
```

外部代码只能：

```c
extern int counter_peek(void);   /* 或 include app.h */
int n = counter_peek();          /* 读到 internal_calls 的值 */
```

但**无法**写 `internal_calls` 这个名字去直接访问/修改它——它是 `counter.c` 的本地符号（`b`）。
这就是「用公开函数封装私有状态」的基本模式。
