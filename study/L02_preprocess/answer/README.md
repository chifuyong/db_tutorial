# L02 练习参考答案

## 练习 1：把 DEBUG 改成 0

把 `preprocess.c` 中 `#define DEBUG 1` 改为 `#define DEBUG 0`，重新编译：

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -g -O0 preprocess.c -o preprocess.out
./preprocess.out
```

最后一行会从 `调试模式开启` 变成 `调试模式关闭`。
因为 `#if 0` 为假，`#else` 分支被保留；`__LINE__` 也会因为源码行数没变而保持 53。

## 练习 2：`BAD(1+2)` 为什么等于 5

```c
#define BAD(x)  x * x
#define GOOD(x) ((x) * (x))

BAD(1 + 2)   /* 展开: 1 + 2 * 1 + 2  = 1 + 2 + 2 = 5 */
GOOD(1 + 2)  /* 展开: ((1 + 2) * (1 + 2)) = 3 * 3 = 9 */
```

宏只是把参数原样替换。`x * x` 里 `x` 换成 `1 + 2` 后，乘法优先级高于加法，
所以先算了中间的 `2 * 1`。这就是「函数式宏的每个参数和整体都要加括号」的原因。

## 练习 3：去掉卫哨会怎样

准备一个**没有卫哨**的头文件 `no_guard.h`：

```c
typedef struct { int x; int y; } StudyPoint;
```

和一个连续包含两次的 `guard_demo.c`：

```c
#include "no_guard.h"
#include "no_guard.h"

int main(void) { return 0; }
```

编译（本机实测）：

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic guard_demo.c -o guard_demo.out
```

报错：

```text
In file included from guard_demo.c:2:
no_guard.h:2:34: error: conflicting types for 'StudyPoint'; have 'struct <anonymous>'
    2 | typedef struct { int x; int y; } StudyPoint;
      |                                  ^~~~~~~~~~
In file included from guard_demo.c:1:
no_guard.h:2:34: note: previous declaration of 'StudyPoint' with type 'StudyPoint'
```

加上 `#ifndef/#define/#endif` 卫哨后，第二次包含会被整份跳过，就能正常编译。
