# T04 练习参考答案

## 练习 1：用 `set var` 改值

```text
(gdb) break advanced.c:31
(gdb) run
(gdb) print it.id
$1 = 42
(gdb) set var it.id = 99
(gdb) print it.id
$2 = 99
(gdb) continue
item = 99 widget
```

`set var` 直接修改运行中的变量，适合验证“如果这个值变了，程序会怎样”。

## 练习 2：监视数组元素

```text
(gdb) watch a[2]
(gdb) continue
```

`watch` 默认监视**写**。`total += a[2]` 是读操作，不会触发；
如果要抓读，用 `rwatch a[2]`；读写都抓用 `awatch a[2]`。

## 练习 3：给 `sum_to` 绑定 commands

```gdb
break sum_to
commands
silent
printf "sum_to(n=%d), s=%d\n", n, s
continue
end
```

注意：`s` 在函数开头还没初始化，若想在循环结束后打印，可把断点下在 `return s;` 那行，
或者用 `finish` 后打印返回值（`Value returned is ...`）。

更稳妥的写法（停在 return 前）：

```gdb
break advanced.c:13
commands
silent
printf "sum_to n=%d s=%d\n", n, s
continue
end
```
