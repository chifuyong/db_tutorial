# T05 练习参考答案

## 练习 1：分析 `crash.out oob`

```text
$ gdb -q --args ./crash.out oob
(gdb) run
Program received signal SIGSEGV, Segmentation fault.
...

(gdb) bt
#0  crash_oob () at crash.c:31
#1  main (...) at crash.c:43

(gdb) x/i $pc
=> ...  mov %eax,(%rdx)   # 往越界地址写
```

`crash_oob` 里 `for (i=0; i<100000; i++) a[i]=i;` 很快写出 `a[4]` 之外，
破坏栈帧/触碰到不可写页，最终 SIGSEGV。用 `print i` 能看到越界时的下标。

## 练习 2：`addr2line` 翻译 `main` 的地址

在 gdb 里从 `bt` 拿到 `#1` 的地址（例如 `0x4012b3`），然后：

```bash
addr2line -e crash.out -f -C 0x4012b3
```

输出类似：

```text
main
/path/to/crash.c:41
```

说明该返回地址对应 `main` 中调用 `crash_null()` 的那一行。

## 练习 3：为什么当前目录没有 core

两个原因：

1. `ulimit -c` 为 `0`：shell 不允许生成 core 文件。
2. `/proc/sys/kernel/core_pattern` 是管道（`|/usr/share/apport/apport ...`）：
   内核把 core 交给 apport 处理，而不是写到当前目录的 `core`。

所以本课用 gdb 的 `generate-core-file` 手动生成，或者需要改系统配置/用 `coredumpctl`。
