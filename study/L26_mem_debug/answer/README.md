# L26 练习参考答案

## 练习 1：修复越界

```c
for (int i = 0; i < n; i++) {   /* 原来是 i <= n */
    s += a[i];
}
```

重新编译并运行：

```bash
make
./debug_demo_asan.out oob
```

本机输出：

```text
sum = 10
```

没有 ASan 报错，说明不再越界。

## 练习 2：用 watchpoint 观察 `s`

```text
$ gdb -q ./debug_demo.out
(gdb) break sum_array
(gdb) run oob
(gdb) watch s
(gdb) continue
```

每次 `s` 被修改，gdb 都会停下来，打印类似：

```text
Hardware watchpoint 2: s
Old value = 0
New value = 1
...
```

可以连续 `continue`，看到 `s` 依次变成 `1, 3, 6, 10`（对应累加 `1,2,3,4`）。
在修好边界后，`s` 不会再多加一个越界值。

## 练习 3：为什么普通运行是垃圾值，ASan 能精确报错

- 普通运行：`a[4]` 落在数组后面的栈内存里，那块内存不属于 `a`。
  读它属于未定义行为，读到的只是当时栈上的残留数据（本机 `-10272`），
  所以 `sum` 是随机结果，但程序可能照常结束。
- ASan：在数组周围插入红区（redzone），并在每次内存访问时检查是否踩到红区。
  一旦 `a[4]` 被访问，立即报告 `stack-buffer-overflow`，并给出源文件:行号。

这就是“运行时检测工具”比“肉眼看结果”可靠的原因。
