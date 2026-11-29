/*
 * ============================================================================
 * L16 stack_frame.c —— 用 gdb 亲眼看清“栈帧”
 * ============================================================================
 *
 * 栈帧（stack frame）是每次函数调用在栈上开辟的一块区域，通常包含：
 *
 *   高地址
 *   ┌──────────────────────┐
 *   │ 第 7/8... 个参数      │  调用者压入（本函数不需要）
 *   ├──────────────────────┤
 *   │ 返回地址 return addr  │  call 指令自动压入
 *   ├──────────────────────┤
 *   │ 保存的旧 rbp          │  push rbp
 *   ├──────────────────────┤  <-- rbp 指向这里（帧指针）
 *   │ 局部变量 / 临时变量    │  sub rsp, N 开辟
 *   └──────────────────────┘  <-- rsp 指向栈顶
 *   低地址
 *
 * 本文件故意放一个中间函数 caller，再调用 callee，
 * 这样可以在 gdb 里用 bt 看到两层调用、用 info frame 看当前帧、
 * 用 x/ 看内存、用 x/8i 看正在执行的指令。
 */

#include <stdio.h>

static int callee(int a, int b)
{
    int sum = a + b;
    int diff = a - b;
    return sum * diff;
}

static int caller(void)
{
    int x = 10;
    int y = 3;
    return callee(x, y);
}

int main(void)
{
    int r = caller();
    printf("r = %d\n", r);
    return 0;
}
