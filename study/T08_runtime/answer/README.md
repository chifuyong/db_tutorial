# T08 练习参考答案

## 练习 1：`strace` 观察文件操作

```bash
strace -e trace=openat,read,write,unlink ./io_demo.out
```

本机输出（节选）：

```text
openat(AT_FDCWD, "t08_demo.txt", O_WRONLY|O_CREAT|O_TRUNC, 0666) = 3
write(3, "line 0\nline 1\n...", 8192) = ...
read(3, "line 0\n...", 4096) = ...
unlink("t08_demo.txt") = 0
```

可以看到：

- `fopen(path, "w")` → `openat(..., O_WRONLY|O_CREAT|O_TRUNC)`；
- `fprintf` 先写到 stdio 缓冲区，缓冲满时才 `write`；
- `fgets` 背后是 `read`；
- `remove` → `unlink`。

## 练习 2：给 `puts` 加前缀

```c
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>

int puts(const char *s)
{
    printf("[T08] %s\n", s);
    return 0;
}
```

```bash
gcc -fPIC -shared preload.c -o libpreload.so
LD_PRELOAD=./libpreload.so ./io_demo.out
```

输出最后一行变成：

```text
[T08] done
```

`puts` 的返回值和错误处理这里从简；真实插桩要注意保持原函数语义。

## 练习 3：用 `gcov` 找未执行行

```bash
gcov -b io_demo_cov.o
less io_demo.c.gcov
```

`.gcov` 文件里每行前面有执行次数，`#####` 表示没执行。例如错误分支：

```c
#####:    if (f == NULL) {
```

要覆盖它，可以故意让 `fopen` 失败（例如路径不可写/不存在、或用一个测试接口注入失败），
再重新运行 `./io_demo_cov.out` 并 `gcov` 查看。
