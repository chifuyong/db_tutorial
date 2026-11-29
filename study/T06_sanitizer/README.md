# T06 · Sanitizer 与静态分析

## 学习目标

- 会用 **ASan / UBSan / LSan**（`-fsanitize=...`）在运行时抓内存/未定义行为。
- 会用 GCC **`-fanalyzer`** 在编译期做静态分析。
- 分清「运行时检测」与「编译期分析」的定位与局限。

## 前置知识

- L25 堆错误；L26 gdb+ASan 工作流。

## 1. 三种 Sanitizer

| 工具 | 选项 | 抓什么 |
|---|---|---|
| AddressSanitizer (ASan) | `-fsanitize=address` | 栈/堆越界、use-after-free、double free |
| UndefinedBehaviorSanitizer (UBSan) | `-fsanitize=undefined` | 有符号溢出、非法移位、空指针、越界索引 |
| LeakSanitizer (LSan) | ASan 附带 | 内存泄漏（退出时统计） |

一起开：

```bash
gcc -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer bugs.c -o bugs_asan.out
```

## 2. 运行时实测（本机）

```text
===== oob =====
bugs.c:16:10: runtime error: index 4 out of bounds for type 'int [4]'
bugs.c:16:14: runtime error: store to address ... with insufficient space for an object of type 'int'

===== uaf =====
ERROR: AddressSanitizer: heap-use-after-free ...
SUMMARY: AddressSanitizer: heap-use-after-free ... bugs.c:29 in heap_uaf

===== leak =====
SUMMARY: AddressSanitizer: 64 byte(s) leaked in 1 allocation(s).

===== overflow =====
bugs.c:41:7: runtime error: signed integer overflow: 2147483647 + 1 cannot be represented in type 'int'

===== shift =====
bugs.c:49:22: runtime error: shift exponent 40 is too large for 32-bit type 'int'
```

- `oob` 被 **UBSan** 先抓住（越界索引 + 地址空间不足）。
- `uaf`/`leak` 由 **ASan/LSan** 抓。
- `overflow`/`shift` 是 **UBSan** 的典型用武之地。

## 3. 编译期静态分析：`-fanalyzer`

```bash
gcc -std=c11 -Wall -Wextra -g -O0 -fanalyzer -c analyzer.c -o /dev/null
```

本机输出（节选）：

```text
warning: pointer 'p' used after 'free' [-Wuse-after-free]
warning: use after 'free' of 'p' [CWE-416] [-Wanalyzer-use-after-free]
warning: dereference of NULL 'q' [CWE-476] [-Wanalyzer-null-dereference]
```

- **不需要运行**程序，编译器“读代码”就发现路径上的错误。
- 会给出 CWE 编号（如 CWE-416 use-after-free、CWE-476 NULL deref）。
- 比较慢，适合 CI 或关键模块；可能有误报/漏报。

## 4. 两者怎么配合

```mermaid
flowchart LR
    A["写代码"] --> B["-fanalyzer 静态检查"]
    B --> C["编译 + 单元测试"]
    C --> D["ASan/UBSan 跑测试"]
    D --> E["gdb 定位（必要时）"]
    E --> F["修复 + 回归"]
```

- 静态分析：早、快、覆盖面广，但可能误报。
- Sanitizer：运行真实路径，证据确凿，但有运行时开销、只覆盖“跑到的代码”。

## 5. 编译与观察

```bash
cd study/T06_sanitizer
make
make run          # 普通运行（可能崩/UB）
make asan         # 五种错误的 Sanitizer 摘要
make analyzer     # -fanalyzer 静态分析
make inspect      # 两者一起
```

## 6. 常见坑

- **ASan 有开销**：一般 2 倍左右内存、明显变慢；发布版不要开。
- **只测“跑到的路径”**：没执行到的 bug 抓不到。
- **`detect_leaks` 默认开关因平台而异**：显式设 `ASAN_OPTIONS=detect_leaks=1`。
- **优化 + Sanitizer**：可以一起用，但行号/内联会变复杂；初学用 `-O0 -g`。
- **`-fanalyzer` 不是万能**：复杂跨函数/并发问题可能漏报，仍需测试与人工审查。
- **觉得“没报错=没问题”**：UB 不一定崩，Sanitizer 也只覆盖执行路径。

## 7. 练习（答案在 `answer/`）

1. 修掉 `bugs.c` 里的五个 bug，重新跑 `make asan` 确认干净。
2. 对修复后的代码跑 `-fanalyzer`，确认没有 use-after-free/空指针警告。
3. 解释 UBSan 与 ASan 的分工，各举一个只有它能抓的例子。

<details>
<summary>参考答案</summary>

1. 循环改 `i < n`；`free` 后不再用；`free(q)`；用无符号或检查边界避免溢出；移位次数 `< 32`。
2. `gcc -fanalyzer` 无相关警告。
3. ASan 抓堆越界/UAF/泄漏；UBSan 抓有符号溢出、非法移位、空指针等“语言层 UB”。

</details>

## 8. 小结

- ASan/UBSan/LSan 是运行时的“照妖镜”，能给出类型+行号。
- `-fanalyzer` 是编译期静态分析，能给出 CWE 分类。
- 两者互补：静态早发现，动态证事实。
- 下一课 T07：binutils 与 ELF 实战。

## 🍎🧩 跨平台差异

- GCC/Clang 都支持 `-fsanitize=...`；MSVC 用 `/fsanitize=address`。
- `-fanalyzer` 是 GCC 特有；Clang 有 `--analyze`（scan-build）。
- UBSan 的部分检查（如对齐）与平台 ABI 有关。
