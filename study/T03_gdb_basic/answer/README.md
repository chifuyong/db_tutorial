# T03 练习参考答案

## 练习 1：直接在 add 下断点

```text
$ gdb -q ./debug.out
(gdb) break add
(gdb) run
(gdb) info args
a = 3
b = 4
(gdb) print a
$1 = 3
(gdb) print b
$2 = 4
```

`break add` 会在函数入口停下，`info args` 直接列出参数。

## 练习 2：`tbreak` 在循环体停一次

```text
(gdb) list 15,18
15
16    for (int i = 0; i < 3; i++) {
17        z += i;
18    }
(gdb) tbreak 17
(gdb) run
Breakpoint ... at debug.c:17
17        z += i;
(gdb) continue
```

`tbreak` 命中一次后会自动删除，所以后续循环迭代不会再次停下；
要观察每次迭代可以改用 `break 17`（永久断点）或 `watch z`（T04）。

## 练习 3：next / step / finish

- `next`：执行当前行，若其中有函数调用，**整体执行完**，停在下一行。
- `step`：执行当前行，若其中有函数调用，**进入被调用函数**第一条可执行语句。
- `finish`：继续运行直到**当前函数返回**，停在调用者的下一处。

调试时：先 `next` 快速走过不关心的代码，遇到可疑调用再 `step` 进去，`finish` 快速跳出。
