# T04 · gdb 进阶：watchpoint / 条件断点 / commands / display

## 学习目标

- 用 **watchpoint** 监视变量何时被修改。
- 用**条件断点**只在满足条件时停下（如 `i == 3`）。
- 用 `commands` 给断点绑定自动动作（打印参数后自动继续）。
- 用 `display` 让每次停下自动显示某个变量。
- 会用 `x` 看内存、`set var` 改值。

## 前置知识

- T03 gdb 基础。

## 1. 本课 gdb 脚本

完整脚本见 `gdb_cmds.txt`，核心片段：

```gdb
watch total                 # 监视 total 被写
continue
break advanced.c:25 if i == 3   # 只有 i==3 才停
continue
display i                   # 每次停下自动打印 i
break sum_to
commands
silent
printf "hit sum_to: n=%d\n", n
continue
end
continue
```

运行：

```bash
make gdb
# 等价于 gdb -q -batch -x gdb_cmds.txt ./advanced.out
```

## 2. watchpoint：变量被改就停

```text
Hardware watchpoint 2: total
Old value = 0
New value = 1
main () at advanced.c:24
```

- `watch total` 会在 `total` 被写时停下，非常适合抓“谁偷偷改了它”。
- 硬件 watchpoint 数量有限（通常 4 个），超出会用软件模拟（更慢）。
- 变量被优化掉时 watch 可能失效，所以用 `-O0 -g`。

## 3. 条件断点：只在特定迭代停

```text
Breakpoint 3 at ... advanced.c, line 25.
$2 = 3          # i
$3 = 6          # total（此时已累加 1+2+3）
0x...: 1 2 3 4 5
```

`break 文件:行 if 条件`，条件在每次命中时求值，只有为真才真正停下。

## 4. `commands`：断点自动动作

```gdb
break sum_to
commands
silent
printf "hit sum_to: n=%d\n", n
continue
end
```

效果：

```text
hit sum_to: n=10
```

适合“记录日志但不打断程序”的调试方式。

## 5. `display`：每次停下自动显示

```text
24    for (int i = 0; i < 5; i++) {
1: i = 3
25        total += a[i];
1: i = 4
```

`display i` 之后，每次停下都会多打印一行 `1: i = ...`。

## 6. 其它常用

| 命令 | 作用 |
|---|---|
| `x/5dw a` | 以十进制字（4 字节）查看 5 个元素 |
| `x/16gx arr` | 以 8 字节十六进制查看 |
| `set var it.id = 99` | 运行时改变量值 |
| `print *p` | 查看指针指向的结构体 |
| `delete` | 删除所有断点/watchpoint |
| `disable N` / `enable N` | 暂时禁用/启用某个断点 |
| `tui enable` | 打开源码窗口（交互模式） |

## 7. 真实输出（本机实测）

```text
Hardware watchpoint 2: total
Old value = 0
New value = 1
...
$2 = 3
$3 = 6
0x7fffffffd6c0: 1 2 3 4
0x7fffffffd6d0: 5
...
hit sum_to: n=10
total = 15
```

## 8. 常见坑

- **watch 优化后的变量**：可能提示 `optimized out` 或行为异常；用 `-O0`。
- **条件断点有副作用**：条件表达式里别写 `i++`，会改变程序状态。
- **`delete` 不带参数删除所有**：想删一个要写编号 `delete 3`。
- **`commands` 忘记 `end`**：gdb 会一直等输入。
- **批处理里程序提前退出**：后面的 `print` 会报 “No symbol”，注意脚本顺序。

## 9. 练习（答案在 `answer/`）

1. 用 `set var` 把 `it.id` 改成 99，再打印。
2. 用 `watch a[i]`（或 `watch a[2]`）观察某元素何时被写。
3. 给 `sum_to` 写一个 `commands`：打印 `n` 和 `s` 后继续。

<details>
<summary>参考答案</summary>

1. 断在 `printf("item...")` 前，`set var it.id = 99`，`print it.id` 得 99。
2. `watch a[2]`，运行后当 `total += a[2]` 读它时不触发（watch 监视写），可配合 `rwatch`（读）/`awatch`（读写）。
3. `commands` 里 `silent` + `printf` + `continue`，见 answer。

</details>

## 10. 小结

- watchpoint 抓“谁改了变量”，条件断点抓“特定时刻”。
- `commands` 让断点自动化，`display` 持续观察。
- `x` 看内存，`set var` 改运行状态。
- 下一课 T05：崩溃现场与 core dump。

## 🍎🧩 跨平台差异

- lldb 对应：`watchpoint set variable`、`breakpoint set -c`、`breakpoint command add`、`frame variable`。
- 硬件 watchpoint 数量因 CPU 而异。
- core dump 机制各系统不同（见 T05）。
