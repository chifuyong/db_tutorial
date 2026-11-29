# L28 练习参考答案

## 练习 1：增加 YELLOW

```c
#define COLOR_LIST(X) \
    X(RED)            \
    X(GREEN)          \
    X(BLUE)           \
    X(YELLOW)
```

重新编译后：

```text
color[0] = RED
color[1] = GREEN
color[2] = BLUE
color[3] = YELLOW
```

因为 enum 和 `color_name[]` 都是从 `COLOR_LIST` 生成的，`COLOR_COUNT` 自动变成 4，
名字表也自动多出一项。这就是 X-macro 的核心价值：**单一数据源**。

## 练习 2：受 DEBUG 控制的日子

```c
#ifdef DEBUG
#define DEBUG_LOG(fmt, ...) printf("[DBG] " fmt "\n", __VA_ARGS__)
#else
#define DEBUG_LOG(fmt, ...) ((void)0)
#endif

int main(void)
{
    DEBUG_LOG("x = %d", 42);
    return 0;
}
```

- 编译时加 `-DDEBUG`：打印 `[DBG] x = 42`。
- 不加：`DEBUG_LOG` 展开成 `((void)0)`，不产生任何代码。

这是“调试日志可开关且零开销”的常用做法。

## 练习 3：为什么用 `do { ... } while (0)`

反例（不加 `do-while(0)`）：

```c
#define BAD(x) if (x) a(); b();

if (cond)
    BAD(x);
else
    c();
```

展开后：

```c
if (cond)
    if (x) a(); b();
else
    c();
```

`else` 会与内层的 `if (x)` 配对，而不是与外层 `if (cond)`，语义完全错乱。

用 `do { ... } while (0)`：

```c
#define GOOD(x) do { if (x) a(); b(); } while (0)

if (cond)
    GOOD(x);
else
    c();
```

`do{...}while(0)` 在语法上是**一条语句**，后面需要 `;`，可以安全地放在 `if/else`、
循环体、宏嵌套等任何位置。
