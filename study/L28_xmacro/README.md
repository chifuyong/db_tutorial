# L28 · 预处理进阶：X-macro、可变参数宏、编译期断言

## 学习目标

- 用 **X-macro** 一处定义、多处生成（enum、名字表、遍历）。
- 掌握可变参数宏 `__VA_ARGS__` 与 `#`/`##`。
- 理解 `do { ... } while (0)` 为什么是多语句宏的标准写法。
- 会用 `_Static_assert` 做编译期检查。
- 再次确认：**宏在运行时不存在**。

## 前置知识

- L02 预处理；L13 位运算/宏坑。

## 1. X-macro：一份列表，多种展开

```c
#define COLOR_LIST(X) \
    X(RED) X(GREEN) X(BLUE)

typedef enum {
#define AS_ENUM(name) COLOR_##name,
    COLOR_LIST(AS_ENUM)
#undef AS_ENUM
    COLOR_COUNT
} Color;

static const char *const color_name[] = {
#define AS_NAME(name) [COLOR_##name] = #name,
    COLOR_LIST(AS_NAME)
#undef AS_NAME
};
```

```mermaid
flowchart LR
    L["COLOR_LIST(X)<br/>RED GREEN BLUE"] --> E["X = AS_ENUM<br/>→ enum 常量"]
    L --> N["X = AS_NAME<br/>→ 名字表"]
    E --> A["COLOR_RED, COLOR_GREEN, COLOR_BLUE, COLOR_COUNT"]
    N --> B["color_name[] = {RED,GREEN,BLUE}"]
```

好处：新增一种颜色只改 `COLOR_LIST` 一处，enum 和名字表自动同步。

实测：

```text
color[0] = RED
color[1] = GREEN
color[2] = BLUE
```

## 2. 可变参数宏

```c
#define LOG(fmt, ...)  printf("[LOG] " fmt "\n", __VA_ARGS__)
#define LOG0(fmt)      printf("[LOG] " fmt "\n")
```

实测：

```text
[LOG] x = 1, y = 2
[LOG] no extra args
```

> C11 里 `__VA_ARGS__` 至少要有一个参数；零参数写法（`__VA_OPT__`）是 C23/GNU 扩展。

## 3. `do { ... } while (0)`

```c
#define CHECK(cond)                       \
    do {                                  \
        if (!(cond)) {                    \
            printf("FAIL: %s (line %d)\n", #cond, __LINE__); \
        }                                 \
    } while (0)
```

如果不包 `do-while(0)`，多语句宏在 `if/else` 里会出问题：

```c
if (x) CHECK(a); else CHECK(b);
/* 展开后 else 可能配错 if */
```

实测（`CHECK(1+1==3)` 失败）：

```text
FAIL: 1 + 1 == 3 (line 75)
```

`#cond` 是字符串化，把条件原样变成 `"1 + 1 == 3"`。

## 4. 编译期断言

```c
_Static_assert(sizeof(int) == 4, "this lesson assumes 32-bit int");
```

条件不满足时**编译失败**，没有任何运行时开销。适合检查类型大小、平台假设。

## 5. 🧠 内存视角

| 东西 | 运行时是否存在 | 存储 |
|---|---|---|
| 宏 `LOG`/`CHECK` | ❌ 预处理后消失 | 无 |
| `enum Color` 常量 | ✅ 编译期整数 | 通常作为立即数，无独立对象 |
| `color_name[]` | ✅ | 指针数组在数据段，字符串字面量在 `.rodata` |
| `_Static_assert` | ❌ 仅编译期 | 无 |
| `__LINE__`/`__FILE__` | ✅ 被替换成常量 | 无（或进 `.rodata` 的字符串） |

实测 `.rodata` 里能找到 `"RED"`/`"GREEN"`/`"BLUE"` 这些字面量；宏本身不在任何段里。

## 6. 编译与观察

```bash
cd study/L28_xmacro
make
make run
make expand    # 用 gcc -E -P 看宏展开后的代码
```

`expand` 能看到 X-macro 展开后的名字表：

```text
static const char *const color_name[] = {
    [COLOR_RED] = "RED", [COLOR_GREEN] = "GREEN", [COLOR_BLUE] = "BLUE",
```

## 7. 真实输出（本机实测）

```text
color[0] = RED
color[1] = GREEN
color[2] = BLUE

[LOG] x = 1, y = 2
[LOG] no extra args

FAIL: 1 + 1 == 3 (line 75)

__FILE__ = xmacro.c
__LINE__ = 79
__func__ = main

target: x86-64
```

## 8. 常见坑

- **宏没有类型/作用域**：只是文本替换，别指望编译器帮你检查类型。
- **参数重复求值**：`#define MAX(a,b) ((a)>(b)?(a):(b))` 传 `i++` 会多次自增（L02）。
- **可变参数零参**：C11 下 `LOG("x")` 可能不合法，需 `LOG0` 或 C23 `__VA_OPT__`。
- **`##__VA_ARGS__`**：处理“可变参数为空”的 GNU 扩展，不可移植。
- **多语句宏不加 `do-while(0)`**：`if/else` 里会展开错位。
- **X-macro 忘记 `#undef`**：`AS_ENUM` 等辅助宏可能泄漏到后面。
- **`#pragma once`**：广泛支持但非标准；标准做法仍是 include guard。

## 9. 练习（答案在 `answer/`）

1. 在 `COLOR_LIST` 里加一个 `YELLOW`，重新编译，观察 enum 与名字表是否自动更新。
2. 写一个 `DEBUG_LOG` 宏：定义 `DEBUG` 时打印，未定义时什么都不做。
3. 解释为什么多语句宏要用 `do { ... } while (0)`，举一个 `if/else` 反例。

<details>
<summary>参考答案</summary>

1. `COLOR_YELLOW` 自动出现，`COLOR_COUNT` 变成 4，`color_name[3]="YELLOW"`。
2. `#ifdef DEBUG` 定义 `#define DEBUG_LOG(...) printf(...)`，`#else` 定义为 `((void)0)`。
3. 不包时展开成多条语句，`if (x) M(); else N();` 的 `else` 会与宏里最后一个 `if` 配对，语义错乱；
   `do{...}while(0)` 在语法上是一条语句，可以安全放在任何位置。

</details>

## 10. 小结

- X-macro 用一份列表生成 enum / 名字表 / 遍历代码。
- 可变参数宏用 `__VA_ARGS__`；零参数在 C11 下要特殊处理。
- 多语句宏用 `do { ... } while (0)`。
- `_Static_assert` 做编译期检查。
- 宏在运行时不存在；生成的常量/数组才占存储。
- 下一课 L29：用前面所有知识做一个 mini-db 项目。

## 🍎🧩 跨平台差异

- `__VA_OPT__` 是 C23/C++20；旧编译器用 `##__VA_ARGS__`（GNU 扩展）。
- `__x86_64__`/`__aarch64__` 等内建宏由编译器/架构决定。
- `_Static_assert` 是 C11；C99 可用 `typedef char x[(cond)?1:-1]` 之类的技巧。
