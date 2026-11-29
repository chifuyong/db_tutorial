# L24 练习参考答案

## 练习 1：用 static 数组记录历史

```c
#include <stdio.h>

static void record(int v)
{
    static int history[10];
    static int n = 0;

    if (n < 10) {
        history[n++] = v;
    }

    printf("history:");
    for (int i = 0; i < n; i++) {
        printf(" %d", history[i]);
    }
    printf("\n");
}

int main(void)
{
    record(10);
    record(20);
    record(30);
    return 0;
}
```

输出：

```text
history: 10
history: 10 20
history: 10 20 30
```

`history` 和 `n` 都是 `static`，函数返回后依然保留，所以每次调用都能看到之前记录的值。
（注意：这也意味着它是全局唯一的一份，多线程下需要同步。）

## 练习 2：static 的三种含义

```c
static int file_var;          /* 文件作用域变量：内部链接，本文件可见 */
static void file_func(void);  /* 文件作用域函数：内部链接 */

void f(void)
{
    static int local;         /* 块作用域变量：静态存储期，只初始化一次 */
}
```

- `file_var`、`file_func`：别的 `.c` 不能引用（符号是 `d/t`）。
- `local`：名字只在 `f` 内可见，但对象从程序开始到结束都存在，只初始化一次。

## 练习 3：跨文件 extern

`a.c`：

```c
int shared = 1;   /* 定义，符号 D */
```

`b.c`：

```c
#include <stdio.h>
extern int shared;   /* 声明，符号 U */

int main(void)
{
    printf("shared = %d\n", shared);
    return 0;
}
```

编译链接：

```bash
gcc -c a.c -o a.o
gcc -c b.c -o b.o
gcc a.o b.o -o app.out
```

链接器把 `b.o` 里的未定义符号 `U shared` 与 `a.o` 里的定义 `D shared` 配对。
如果漏掉 `a.o`，就会报 `undefined reference to 'shared'`。
