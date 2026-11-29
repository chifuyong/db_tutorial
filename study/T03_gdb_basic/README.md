# T03 · gdb 基础

## 学习目标

- 会用 `gdb` 启动、下断点、单步、查看变量与调用栈。
- 分清 `next / step / finish / continue`。
- 知道为什么调试要 `-g -O0`。

## 1. 调试前：带 `-g` 编译

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -g -O0 debug.c -o debug.out
```

- `-g`：生成调试信息（变量名、行号、类型）。
- `-O0`：关闭优化，变量不会被优化掉，执行顺序与源码一致。

## 2. 常用命令速查

| 命令 | 作用 |
|---|---|
| `gdb ./prog` | 启动 |
| `run [args]` | 运行 |
| `break 文件:行` / `break 函数` | 下断点 |
| `tbreak ...` | 临时断点（命中一次后删除） |
| `next`（`n`） | 下一行（不进入函数） |
| `step`（`s`） | 下一行（进入函数） |
| `finish` | 运行到当前函数返回 |
| `continue`（`c`） | 继续到下一个断点 |
| `print 表达式`（`p`） | 查看值 |
| `info locals` / `info args` | 局部变量 / 参数 |
| `bt` | 调用栈 |
| `list`（`l`） | 看源码 |
| `quit`（`q`） | 退出 |

## 3. 实跑：断点 → next → step → finish

```text
Breakpoint 1, main () at debug.c:12
12	    int x = 3;

===== 刚进入 main =====
#0  main () at debug.c:12

===== 即将调用 add =====
x = 3
y = 4
z = -10256          # 尚未赋值，暂时是垃圾值

add (a=3, b=4) at debug.c:6
6	    int s = a + b;

===== 进入 add =====
#0  add (a=3, b=4) at debug.c:6
#1  main () at debug.c:14
a = 3
b = 4

7	    return s;
$1 = 7              # print s

0x... in main () at debug.c:14
Value returned is $2 = 7
16	    for (int i = 0; i < 3; i++) {
$3 = 7              # next 执行完赋值后 print z
z = 10
```

要点：

- `next` 两次走到 `int z = add(x,y);` 这一行（还没执行）。
- `step` 进入 `add`，`bt` 显示两层调用栈。
- `finish` 回到 `main` 的调用点，此时 `z` 可能**还没被赋值**，要再 `next` 一次。
- `print z` 得到 `7`。

## 4. 编译与观察

```bash
cd study/T03_gdb_basic
make            # 带 -g -O0 构建
make run        # 普通运行
make gdb        # 批处理演示整个会话
```

## 5. 常见坑

- **没有 `-g`**：gdb 看不到变量名/行号，只能看汇编。
- **`-O2` 下变量被优化掉**：`print x` 可能报 `optimized out`。
- **`next` 和 `step` 混用**：想进函数用 `step`，想跳过用 `next`。
- **`finish` 后立刻 `print` 返回值**：先看 `Value returned is ...`，赋值语句可能还没执行。
- **断点行号错位**：优化/多语句一行时，断点可能落在别的语句；用 `list` 确认。

## 6. 练习（答案在 `answer/`）

1. 直接在 `add` 上下断点，运行后打印 `a`、`b`。
2. 用 `tbreak` 在循环体内停一次，再用 `continue` 观察后续。
3. 解释 `next`、`step`、`finish` 的区别。

<details>
<summary>参考答案</summary>

1. `break add` → `run` → `info args` / `print a` / `print b`。
2. `tbreak 17` → `run` → 命中一次后自动删除；`continue` 不会在同一行再停。
3. `next` 执行到下一行但不进入被调用函数；`step` 会进入函数；`finish` 运行到当前函数返回。

</details>

## 7. 小结

- 调试用 `-g -O0`；gdb 能做断点、单步、看变量/栈。
- `next/step/finish/continue` 是四种最常用的“前进方式”。
- 下一课 T04：watchpoint、条件断点、gdb 脚本。

## 🍎🧩 跨平台差异

- macOS 常用 `lldb`：`breakpoint set -n main`、`thread step-over/in/out`、`frame variable`。
- Windows 用 Visual Studio 调试器 / WinDbg；MinGW 下也可用 gdb。
- 调试信息格式（DWARF）在 Linux/macOS 通用，MSVC 用 PDB。
