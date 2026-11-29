# L02 · 预处理：`.c → .i`

## 学习目标

- 知道预处理（`gcc -E`）到底做了什么、**不做什么**。
- 掌握 `#include`、对象式/函数式宏、`#`、`##`、`#if`、include guard。
- 认清：**宏不是变量，没有类型/地址/存储/生命周期**。
- 用 `gcc -E -P` 亲眼看到「宏在预处理后完全消失，只剩展开后的文本」。

## 前置知识

- 完成 L01，会跑 `gcc`。
- 知道 `#include <stdio.h>` 大概是把头文件「拿进来」。

## 1. 概念：预处理是纯文本操作

```mermaid
flowchart LR
    A["preprocess.c"] --> P{"预处理器<br/>gcc -E"}
    B["config.h / stdio.h 等头文件"] --> P
    P --> C["preprocess.i<br/>展开后的纯 C 文本"]
    P -. "宏、#include、#if 全部处理完" .-> C
    C --> D["编译阶段 L03"]
```

预处理器只做四类事：

| 指令 | 作用 | 对内存的影响 |
|---|---|---|
| `#include` | 把头文件内容原样粘贴进来 | 无（只是文本变长） |
| `#define` | 文本替换 / 拼接 / 字符串化 | **无**（宏不是变量） |
| `#if/#ifdef/#ifndef` | 选择保留哪些代码 | 无 |
| `#pragma` | 给编译器/平台的提示 | 视情况，通常无 |

> 关键：到 `.i` 为止，**还没有任何机器码、没有任何内存分配**。内存布局是后面编译、链接才确定的。

## 2. 代码

本课 4 个文件：

- `preprocess.c`：宏、字符串化、记号拼接、条件编译、内建宏。
- `config.h`：头文件卫哨（include guard）+ 一个 `typedef`（便于演示重复定义）。
- `macros_pitfall.c`：宏的三个经典坑。
- `expand.c`：最小例子，用来干净地看宏展开。

核心片段：

```c
#define PI 3.14159265358979323846
#define SQUARE(x) ((x) * (x))
#define STR(x)  #x        /* 字符串化：STR(PI) -> "PI" */
#define XSTR(x) STR(x)    /* 先展开再字符串化：XSTR(PI) -> "3.14159..." */
#define CONCAT(a, b) a##b /* 记号拼接：CONCAT(var,1) -> var1 */
#define DEBUG 1

int CONCAT(var, 1) = 10;   /* 预处理后：int var1 = 10; */
```

## 3. 🧠 内存视角：预处理阶段「没有内存」

| 名字 | 它是什么 | 有地址吗 | 占内存吗 | 生命周期 |
|---|---|---|---|---|
| 宏 `PI` | 预处理阶段的替换规则 | ❌ 没有 | ❌ 不占 | 预处理结束就「消失」 |
| 变量 `var1` | 真正的对象 | ✅ 有 | ✅ 占（栈/数据段） | 运行时 |
| 字符串 `"PI"` | `.rodata` 里的字节 | ✅ 有 | ✅ 占 | 整个程序 |

证据：`gcc -E -P expand.c` 之后，源码里的 `PI`、`SQUARE`、`CONCAT` **一个都不剩**，
只剩展开后的表达式：

```text
int var1 = ((1 + 2) * (1 + 2));
double circle = 3.14159 * ((2) * (2));
```

所以你无法对宏 `&PI`、`sizeof(PI)` 得到「一个对象」的含义——它根本不存在的于内存里。

## 4. 头文件卫哨（include guard）

```c
#ifndef STUDY_CONFIG_H
#define STUDY_CONFIG_H
/* ... 真正的声明/定义 ... */
#endif
```

```mermaid
flowchart TD
    A["#include \"config.h\""] --> B{"STUDY_CONFIG_H<br/>已定义?"}
    B -- "否（第一次）" --> C["定义 STUDY_CONFIG_H<br/>展开头文件内容"]
    B -- "是（再次包含）" --> D["整份内容跳过<br/>（不重复定义）"]
```

本课 `preprocess.c` 连续 `#include "config.h"` 两次，因为有卫哨，第二次被整份跳过，
所以 `StudyPoint` 不会被重复定义。

## 5. 编译与观察

```bash
cd study/L02_preprocess

make            # 构建 preprocess.out / macros_pitfall.out
make run        # 运行两个程序
make expand     # 干净地查看 expand.c 的宏展开
make inspect    # 生成 preprocess.i，并对比行数
```

## 6. 真实运行输出（本机实测）

`preprocess.out`：

```text
PI              = 3.141593
SQUARE(1 + 2)   = 9
MAX(3, 7)       = 7
STR(PI)         = PI
XSTR(PI)        = 3.14159265358979323846
var1            = 10
__STDC_VERSION__= 201112
__VERSION__     = 13.3.0
__FILE__        = preprocess.c
__LINE__        = 53
调试模式开启
```

`macros_pitfall.out`：

```text
SQ_BAD(1 + 2)  = 5   (期望 9)
SQ_GOOD(1 + 2) = 9
MAX_BAD(a, b)  = 7
MAX_BAD(next_id(), next_id()) = 3
next_id() 再调用一次 = 4  (看它被推进到几了)
```

宏展开与行数对比：

```text
===== gcc -E -P expand.c 展开后 =====
int var1 = ((1 + 2) * (1 + 2));
double circle = 3.14159 * ((2) * (2));

===== 行数对比：源码 vs 预处理后 =====
   63 preprocess.c
  579 preprocess.i
  642 总计
```

`preprocess.c` 只有 63 行，预处理后变成 579 行——多出来的全是被 `#include` 粘贴进来的头文件。

## 7. 常见坑

1. **函数式宏不给参数加括号**：`#define SQ(x) x*x` → `SQ(1+2)` 变成 `1+2*1+2 = 5`。
2. **宏参数被多次求值**：`MAX_BAD(next_id(), next_id())` 会多次调用 `next_id()`。
3. **宏没有类型检查**：`SQUARE("abc")` 编译期不一定报错，运行期才出问题。
4. **头文件没有卫哨**：重复 `#include` 会「重定义」`typedef/struct` 而报错。
5. **`#` 与 `##` 只对宏参数生效**，且嵌套时要多一层宏（`XSTR` 套 `STR`）才能先展开。

## 8. 练习（答案在 `answer/`）

1. 把 `preprocess.c` 里的 `#define DEBUG 1` 改成 `0`，重新编译运行，观察最后一行输出。
2. 写 `#define BAD(x) x*x` 与 `#define GOOD(x) ((x)*(x))`，解释为什么 `BAD(1+2) = 5`。
3. 去掉 `config.h` 的卫哨后再连续 include 两次，会发生什么？把报错贴出来。

<details>
<summary>参考答案</summary>

1. 输出变成 `调试模式关闭`（`#if 0` 那段被预处理丢弃，`#else` 分支保留）。

2. `BAD(1+2)` 展开为 `1+2*1+2`，按优先级先算乘法：`1 + (2*1) + 2 = 5`。
   `GOOD(1+2)` 展开为 `((1+2)*(1+2)) = 9`。

3. 因为 `StudyPoint` 被重复定义，报 `conflicting types for 'StudyPoint'`：

```text
In file included from guard_demo.c:2:
no_guard.h:2:34: error: conflicting types for 'StudyPoint'; have 'struct <anonymous>'
    2 | typedef struct { int x; int y; } StudyPoint;
      |                                  ^~~~~~~~~~
In file included from guard_demo.c:1:
no_guard.h:2:34: note: previous declaration of 'StudyPoint' with type 'StudyPoint'
```

</details>

## 9. 小结

- 预处理 = **文本替换**：`#include` 粘贴、`#define` 替换、`#if` 选择。
- **宏不是变量**：没有地址、没有存储、没有类型、没有生命周期。
- 函数式宏要**到处加括号**，并警惕**参数重复求值**。
- 头文件用**卫哨**防止重复展开。
- 下一课 L03：把 `.i` 编译成汇编，看 C 语句变成什么指令。

## 🍎🧩 跨平台差异

- 预处理器行为由 C 标准规定，**跨平台基本一致**。
- `__VERSION__`、`__GNUC__` 等内建宏是编译器相关的；clang/MSVC 的值不同。
- `__STDC_VERSION__`：C11 为 `201112`，C17 为 `201710`，C23 为 `202311`。
- 头文件路径不同：Linux 在 `/usr/include`，macOS 需装 Command Line Tools，Windows 用 MinGW/MSVC 的头文件。
