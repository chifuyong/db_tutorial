# L26 · 内存调试：gdb + AddressSanitizer 工作流

## 学习目标

- 形成一套固定的调试流程：**复现 → 观察 → 定位 → 修复 → 回归**。
- 用 **gdb 条件断点**停在“出错的那一次迭代”，查看变量与越界访问。
- 用 **ASan/UBSan** 让内存错误在运行时“当场报错”，而不是默默跑飞。
- 分清“能跑但结果错（UB）”和“直接崩”的区别。

## 前置知识

- L16 gdb 栈帧；L25 堆错误；L17 ASan。

## 1. 调试工作流

```mermaid
flowchart LR
    A["复现问题<br/>固定输入/命令"] --> B["选择合适的工具"]
    B --> C1["gdb<br/>断点/观察/单步"]
    B --> C2["ASan/UBSan<br/>运行时检测"]
    C1 --> D["定位到行/变量"]
    C2 --> D
    D --> E["修复"]
    E --> F["回归：Sanitizer 全绿 + 测试通过"]
```

- **gdb**：适合“逻辑在哪一步错了”“这个值什么时候变的”。
- **Sanitizer**：适合“越界/释放后使用/泄漏”这类内存错误，直接给出类型和行号。

## 2. 本例的 bug

```c
static int sum_array(const int *a, int n)
{
    int s = 0;
    for (int i = 0; i <= n; i++) {   /* BUG: 应为 i < n */
        s += a[i];
    }
    return s;
}
```

`i <= n` 会多读一个 `a[n]`（越界）。普通运行时可能：

- 读到相邻栈内存，结果是一个**随机垃圾值**（本机 `sum = -1627166006`）；
- 也可能恰好不崩，于是 bug 被掩盖。

## 3. 用 gdb 条件断点停在越界那一次

在 `s += a[i];` 这行下条件断点，条件 `i == n`：

```text
Breakpoint 1 at 0x11e8: file debug_demo.c, line 27.

Breakpoint 1, sum_array (a=0x7fffffffd6e0, n=4) at debug_demo.c:27
27	        s += a[i];

===== bt =====
#0  sum_array (a=..., n=4) at debug_demo.c:27
#1  main (...) at debug_demo.c:66

===== info args =====
a = 0x7fffffffd6e0
n = 4

===== info locals =====
i = 4
s = 10

===== a[0..3] =====
$1 = {1, 2, 3, 4}

===== a[n]（越界读）=====
$2 = -10272
0x7fffffffd6e0:	1	2	3	4
```

一眼看出：**`i == 4 == n`，但数组只有 `a[0..3]`**，下一句 `s += a[4]` 就是越界。

## 4. 🧠 内存视角：越界到底踩到了什么

```mermaid
block-beta
  columns 1
  x0["a[0] = 1"]
  x1["a[1] = 2"]
  x2["a[2] = 3"]
  x3["a[3] = 4"]
  x4["a[4]：不属于数组！<br/>可能是别的局部变量/填充/红区"]
  x0 --> x1 --> x2 --> x3 --> x4
```

- 越界读不会改坏别人，但拿到的是“别人的数据”，结果不可信。
- 越界**写**更危险：会改坏相邻变量、返回地址或堆块头。

## 5. 用 Sanitizer 让错误现形

编译：

```bash
gcc -g -O0 -fsanitize=address,undefined -fno-omit-frame-pointer debug_demo.c -o debug_demo_asan.out
```

本机四类错误的摘要：

```text
--- oob ---
ERROR: AddressSanitizer: stack-buffer-overflow ...
SUMMARY: AddressSanitizer: stack-buffer-overflow ... debug_demo.c:27 in sum_array

--- null ---
debug_demo.c:35:8: runtime error: store to null pointer of type 'int'
ERROR: AddressSanitizer: SEGV on unknown address 0x000000000000
SUMMARY: AddressSanitizer: SEGV ... debug_demo.c:35 in null_deref

--- uaf ---
ERROR: AddressSanitizer: heap-use-after-free ...
SUMMARY: AddressSanitizer: heap-use-after-free ... debug_demo.c:48 in use_after_free

--- leak ---
SUMMARY: AddressSanitizer: 100 byte(s) leaked in 1 allocation(s).
```

- `stack-buffer-overflow`：栈数组越界。
- `SEGV`：空指针解引用（UBSan 先报 `store to null pointer`）。
- `heap-use-after-free`：堆内存释放后使用。
- `leaked`：LeakSanitizer 在退出时统计泄漏。

ASan 会在越界处放**红区（redzone）**，一碰就报错，所以能精确定位到行。

## 6. 编译与观察

```bash
cd study/L26_mem_debug
make            # 正常版 + ASan 版
make run        # 普通运行（结果可能随机）
make gdb        # gdb 条件断点看越界
make asan       # 四种错误的 Sanitizer 摘要
make inspect    # gdb + sanitizer 一起
```

## 7. 真实输出（本机实测）

普通运行（UB，结果不可信）：

```text
$ ./debug_demo.out oob
sum = -1627166006
```

gdb 观察见第 3 节；Sanitizer 摘要见第 5 节。

## 8. 常见坑

- **“能跑”不代表正确**：越界读可能只是读到垃圾，结果错了却不崩。
- **只在一个优化等级测试**：UB 在 `-O2` 下可能被“优化掉”，更隐蔽。
- **开了 ASan 还开 `-O2`**：可以，但报错位置可能因内联而变；初学先用 `-O0 -g`。
- **忘记 `ASAN_OPTIONS=detect_leaks=1`**：不同环境 LeakSanitizer 默认开关不同。
- **gdb 断点行号不对**：用 `break 文件:行`，条件断点要写在该行变量已可见的位置。
- **修完不回归**：修完必须再跑一遍 Sanitizer + 测试，确认没有引入新问题。

## 9. 练习（答案在 `answer/`）

1. 把 `i <= n` 改成 `i < n`，重新用 ASan 运行 `oob`，确认不再报错。
2. 在 gdb 里对 `s` 下 watchpoint，观察它每次累加的变化（给出命令）。
3. 解释：为什么普通运行时 `sum` 是垃圾值，而 ASan 能准确说“stack-buffer-overflow 在 debug_demo.c:27”。

<details>
<summary>参考答案</summary>

1. 修改后 `./debug_demo_asan.out oob` 正常输出 `sum = 10`，无 ASan 报错。
2. `break sum_array` → `run oob` → `watch s` → `continue`，每次停下看 `s` 的变化。
3. 普通运行时越界读只是读相邻栈内存，是 UB，值随机；ASan 在数组边界插入红区并检查访问，
   一旦访问红区立即报错，所以能定位到具体行。

</details>

## 10. 小结

- 固定工作流：复现 → 选工具 → 定位 → 修复 → 回归。
- gdb 条件断点能停在“出错那次迭代”，看清变量。
- ASan/UBSan 能把隐蔽的内存错误变成明确的报错+行号。
- 越界读可能只是垃圾值；越界写可能破坏栈/堆元数据。
- 下一课 L27：文件 IO。

## 🍎🧩 跨平台差异

- ASan/UBSan：GCC/Clang 用 `-fsanitize=...`，MSVC 用 `/fsanitize=address`。
- gdb 在 macOS 常换 `lldb`（`breakpoint set -f file -l line -c 'i==n'`）。
- LeakSanitizer 在部分平台默认关闭，需显式开启。
