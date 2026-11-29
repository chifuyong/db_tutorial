# L16 练习参考答案

## 练习 1：`x/4gx $rbp`

在 `callee` 断下后（本机实测）：

```text
(gdb) x/4gx $rbp
0x7fffffffd6c0: 0x00007fffffffd6e0  0x000055555555519d
0x7fffffffd6d0: 0x0000000000000000  0x0000000a00000003
```

- `[rbp+0] = 0x00007fffffffd6e0`：保存的**调用者 rbp**（saved rbp）。
- `[rbp+8] = 0x000055555555519d`：**返回地址**，正是 `bt` 里 `#1 caller` 的地址。

`[rbp+16]` 开始则是调用者压入的额外参数（本函数没有）。

## 练习 2：在 caller 里看返回地址

```text
(gdb) break stack_frame.c:38
(gdb) run
(gdb) x/1gx $rbp+8
```

得到的地址指向 `main` 中 `call caller` 的下一条指令，`bt` 会显示：

```text
#0  caller () at stack_frame.c:38
#1  main () at stack_frame.c:43
```

每层 `[rbp+8]` 都存着「返回到上一层哪里」，这就是栈回溯链。

## 练习 3：stack canary

```bash
gcc -std=c11 -O0 -fstack-protector-all -S -masm=intel stack_frame.c -o sf_canary.s
```

本机在 `callee` 里可看到：

```asm
sub	rsp, 32
mov	rax, QWORD PTR fs:40      # 从 %fs:0x28 读取 canary
...
sub	rdx, QWORD PTR fs:40      # 返回前比较 canary
```

`fs:0x28` 是线程本地的「栈保护值」。函数序里把 canary 放到栈上（通常在局部变量和保存的 rbp 之间），
返回前检查它是否被改：

- 如果缓冲区溢出写过了头，canary 被改；
- 检查失败就调用 `__stack_chk_fail` 终止程序，而不是乖乖 `ret` 到一个被篡改的地址。

注意：本课主示例用 `-fno-stack-protector` 是为了让栈帧更干净、便于观察；
真实工程应开启栈保护。
