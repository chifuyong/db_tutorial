# L01 练习参考答案

## 练习 1 + 2：改字符串并返回 7

源码见 [`ex1.c`](./ex1.c)：

```c
#include <stdio.h>

int main(void)
{
    printf("Hello, 内存!\n");
    return 7;
}
```

编译运行与观察：

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -g -O0 ex1.c -o ex1.out
./ex1.out            # 输出: Hello, 内存!
echo $?              # 输出: 7   （退出码）
objdump -s -j .rodata ex1.out
```

实测 `.rodata`：

```text
Contents of section .rodata:
 2000 01000200 48656c6c 6f2c20e5 8685e5ad  ....Hello, .....
 2010 982100                               .!.
```

`e5 86 85 e5 ad 98` 正是 `内` `存` 两个字的 UTF-8 编码，末尾 `21` 是 `!`，`00` 是 `\0`。

## 练习 3：`printf` 的声明来自哪个头文件

```bash
make temps           # 生成 hello.i
```

在 `hello.i` 中搜索 `printf`，可以看到类似：

```c
extern int printf (const char *__restrict __format, ...);
```

它来自系统的 `/usr/include/stdio.h`。预处理阶段把整份 `stdio.h`（以及它 `#include` 的头文件）
都粘贴进了 `hello.i`，这就是为什么 `hello.i` 比 `hello.c` 大很多。
