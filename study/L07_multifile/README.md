# L07 · 多文件工程：`static / extern` 与符号可见性

## 学习目标

- 分清**声明**（declaration）与**定义**（definition）。
- 理解 `static` 的三种含义（文件作用域变量、文件作用域函数、块作用域变量）。
- 用 `nm` 看懂**全局符号**（`T/D/B`）与**本地符号**（`t/d/b`）的差别。
- 知道为什么「变量定义不要放头文件」，以及 `extern` 的正确用法。

## 前置知识

- L04：`.text/.data/.bss` 与符号类型。
- L05：链接、`U` 符号、静态库。

## 1. 概念：一个 `.c` = 一个「翻译单元」

```mermaid
flowchart LR
    subgraph SRC["源文件"]
      M["main.c"]
      C["counter.c"]
      H["helper.c"]
    end
    M --> MO["main.o<br/>U: counter_*, helper*, helper_value"]
    C --> CO["counter.o<br/>T: counter_inc/get<br/>t/b: log_inc/counter/internal_calls（私有）"]
    H --> HO["helper.o<br/>T: helper<br/>D: helper_value<br/>U: counter_get"]
    MO --> APP["app.out"]
    CO --> APP
    HO --> APP
```

- 每个 `.c` 单独编译成一个 `.o`，彼此看不到对方的**函数体/变量**，只靠**声明**沟通。
- **链接器**负责把 `U` 和别的 `.o` 里的定义配对（L05）。

### 声明 vs 定义

| | 声明 | 定义 |
|---|---|---|
| 函数 | `int f(int);` | `int f(int x){ return x; }` |
| 变量 | `extern int x;` | `int x = 1;` 或 `int x;`（暂定义） |
| 是否分配存储 | ❌ | ✅ |
| 能否重复 | ✅ 可以多处 | ❌ 全局只能一处 |

> C 里文件作用域的 `int x;`（不带 `extern`、不带初值）是**暂定义（tentative definition）**，
> 最终仍会分配存储，落到 `.bss`。

## 2. 代码

- `app.h`：只放声明（函数 + `extern int helper_value;`）。
- `counter.c`：对外 `counter_inc/counter_get`，内部用 `static` 藏起 `counter`、`internal_calls`、`log_inc`。
- `helper.c`：定义 `helper_value` 和 `helper`，并跨文件调用 `counter_get`。
- `main.c`：只 include 头文件，使用这些接口。

```c
/* counter.c：对外接口是 T，私有状态是 b/t */
static int counter = 0;          /* b：本地符号，别的文件看不到 */
static int internal_calls = 0;   /* b */
static void log_inc(void) { internal_calls++; }  /* t */
void counter_inc(void) { counter++; log_inc(); } /* T */
int  counter_get(void) { return counter; }       /* T */

/* helper.c：全局变量定义 */
int helper_value = 100;          /* D */
int helper(void) { return helper_value + counter_get(); } /* T，内部引用 U counter_get */
```

## 3. 🧠 内存视角：`static` 不等于「没有内存」

很多人误以为 `static` 是「放在某块特殊内存」。**不是。**
`static` 主要影响两件事：**存储期**（生命周期）和**链接属性**（谁能看到符号）。

| 写法 | 存储区 | 符号类型 | 谁能引用 | 生命周期 |
|---|---|---|---|---|
| `int helper_value` | `.data` | `D` 全局 | 任何 `.o`（经 `extern`） | 程序全程 |
| `static int counter` | `.bss` | `b` 本地 | **只有 counter.c 自己** | 程序全程 |
| `static int internal_calls` | `.bss` | `b` 本地 | 只有 counter.c 自己 | 程序全程 |
| `static void log_inc()` | `.text` | `t` 本地 | 只有 counter.c 自己 | 程序全程 |
| `void counter_inc()` | `.text` | `T` 全局 | 任何 `.o` | 程序全程 |
| 普通局部 `int x` | 栈 | 无符号 | — | 函数调用期间 |

关键点：**`static` 变量依然占内存、依然是唯一实例**，只是链接器把它的符号标记为「本地」，
别的目标文件无法通过名字引用它。这是 C 的「模块私有化」手段。

链接后最终可执行文件里的落点（本机实测地址）：

```mermaid
block-beta
  columns 1
  hv[".data  0x4010：helper_value (D 全局)"]
  cz[".bss   0x4018：counter (b 本地)"]
  ic[".bss   0x401c：internal_calls (b 本地)"]
  note["地址在相邻区域，区别只在符号的“可见性”，不在物理存放"]
  hv --> cz --> ic --> note
```

## 4. 编译与观察

```bash
cd study/L07_multifile

make            # 三个 .o -> app.out
make run        # 运行
make broken     # 反例：跨文件引用 static 变量，链接失败
make inspect    # nm 查看每个 .o 和最终可执行文件的符号
```

## 5. 真实输出（本机实测）

运行：

```text
$ ./app.out
counter=2 helper=102 helper_value=100
```

`nm counter.o`（`T` 对外，`b/t` 私有）：

```text
0000000000000000 b counter
0000000000000039 T counter_get
000000000000001a T counter_inc
0000000000000004 b internal_calls
0000000000000000 t log_inc
```

`nm helper.o`（`D` 全局变量，`U` 跨文件引用）：

```text
                 U counter_get
0000000000000000 T helper
0000000000000000 D helper_value
```

`nm main.o`（使用者，几乎都是 `U`）：

```text
                 U counter_get
                 U counter_inc
                 U helper
                 U helper_value
0000000000000000 T main
                 U printf
```

最终 `app.out` 里三块都接好了（节选）：

```text
00000000000011cf T counter_get
00000000000011b0 T counter_inc
00000000000011df T helper
0000000000004010 D helper_value
0000000000004018 b counter
000000000000401c b internal_calls
0000000000001196 t log_inc
0000000000001149 T main
                 U printf@GLIBC_2.2.5
```

注意：`counter`、`internal_calls`、`log_inc` 在最终文件里依然是**小写 `b/t`（本地）**。

反例 `make broken`（从另一个 `.o` 引用 `static` 变量）：

```text
/usr/bin/ld: broken_static.o: in function `main':
broken_static.c:14:(.text+0xa): undefined reference to `internal_calls'
collect2: error: ld returned 1 exit status
```

即使 `counter.o` 里确实有 `internal_calls`，它是**本地符号**，链接器不会拿它去满足别的 `.o` 的 `U`。

## 6. 常见坑

1. **把变量定义写进头文件**：多个 `.c` include 后各自生成一个定义 → `multiple definition`。
   正确做法：头文件用 `extern`，定义放某一个 `.c`。
2. **`static` 变量却想跨文件用**：做不到；要么去掉 `static`，要么提供访问函数（如 `counter_get`）。
3. **局部 `static` 与全局 `static` 不同**：局部 `static` 改变生命周期（不随函数返回销毁），
   但不改变「可见性」（仍只在那个函数内可见）。
4. **头文件缺少 include guard** → 重复包含报重定义（L02）。
5. **`extern int x = 1;`** 既是声明又是定义（带初值），容易造成重复定义，避免这么写。

## 7. 练习（答案在 `answer/`）

1. 把 `counter.c` 里的 `static int counter = 0;` 去掉 `static`，重新 `nm`，看它从 `b` 变成什么？
   这对「模块封装」有什么影响？
2. 在 `app.h` 里写 `int helper_value = 100;`（把定义放进头文件），让两个 `.c` 都 include，观察链接错误。
3. 在 `counter.c` 里加一个函数 `int counter_peek(void){ return internal_calls; }` 并声明到 `app.h`，
   说明外部如何「间接」读到自己看不到的 `static` 变量。

<details>
<summary>参考答案</summary>

1. 变成 `B`（全局符号，`.bss`）。外部文件就能通过 `extern int counter;` 直接改它，
   封装被破坏；本课故意用 `static` 防止这种事。
2. 报 `multiple definition of 'helper_value'`，因为头文件被多个翻译单元各自展开，各产生一个定义。
3. 在 `counter.c` 内部可以访问 `internal_calls`，把它通过 `counter_peek()` 返回；
   外部只能调用 `counter_peek()`，无法直接命名/修改 `internal_calls`。这就是「用接口封装私有状态」。

</details>

## 8. 小结

- 一个 `.c` 是一个翻译单元；跨文件靠**声明**沟通，链接器负责配对符号。
- **定义**分配存储、全局只能一份；**声明**可重复、不分配存储。
- `static` 在文件作用域表示**内部链接**（本地符号 `t/d/b`），仍占内存、仍是唯一实例。
- 头文件只放声明；变量定义放 `.c`。
- 下一课 L08：把所有片段拼起来，看**完整的进程内存布局**。

## 🍎🧩 跨平台差异

- `static/extern` 是 C 语言/链接模型的概念，**跨平台一致**。
- 符号前缀不同：macOS 目标文件里符号常带下划线（`_counter_inc`），`nm` 能看到。
- Windows 用 `__declspec(dllexport/dllimport)` 处理动态库导出，和 ELF 的默认可见性机制不同；
  需要显式控制可见性时，GCC/Clang 可用 `__attribute__((visibility("hidden")))`。
- 本课的 `nm` 大小写规则（`T` 全局 / `t` 本地）是 GNU binutils 的约定。
