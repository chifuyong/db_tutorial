/*
 * ============================================================================
 * L08 memory_layout.c —— 一次看清进程的各个内存区域
 * ============================================================================
 *
 * 本程序同时打印各类对象的地址，并把它自己的 /proc/self/maps 打出来。
 * 用 -fno-pie -no-pie 编译，让 .text/.data/.bss 的地址固定、便于观察。
 *
 * 你会看到大致这样的分布（x86-64 Linux）：
 *
 *   高地址  0x7fff...  栈 stack        &local
 *           0x7f...    共享库 / mmap
 *           0x...      堆 heap         malloc 返回的地址
 *           0x404...   .bss            &g_zero, &s_local_zero
 *           0x404...   .data           &g_init, &s_local
 *           0x402...   .rodata         "RODATA" 字面量, &g_const
 *           0x401...   .text           main 等函数
 *   低地址  0x400000
 *
 * 注意：栈向【低地址】生长，堆向【高地址】生长，两者相向而行。
 */

#include <stdio.h>
#include <stdlib.h>

/* 已初始化全局变量 -> .data */
int g_init = 42;

/* 未初始化全局变量 -> .bss（文件里不占空间） */
int g_zero;

/* const 全局变量 -> .rodata（只读） */
const int g_const = 7;

int main(void)
{
    /* 普通局部变量 -> 栈 */
    int local = 5;

    /* static 局部变量：生命周期是全程 -> 住 .data / .bss，不在栈上 */
    static int s_local = 9;      /* .data */
    static int s_local_zero;     /* .bss  */

    /* 指针 lit 本身在栈上；它指向的 "RODATA" 字面量在 .rodata */
    const char *lit = "RODATA";

    /* malloc 从堆上分配 */
    int *heap = malloc(sizeof(int));
    if (heap == NULL) {
        return 1;
    }
    *heap = 123;

    printf("==== 各类对象地址 ====\n");
    printf("&g_const      = %p   (.rodata)\n", (void *)&g_const);
    printf("literal       = %p   (.rodata)\n", (void *)lit);
    printf("&g_init       = %p   (.data)\n",   (void *)&g_init);
    printf("&s_local      = %p   (.data)\n",   (void *)&s_local);
    printf("&g_zero       = %p   (.bss)\n",    (void *)&g_zero);
    printf("&s_local_zero = %p   (.bss)\n",    (void *)&s_local_zero);
    printf("&local        = %p   (stack)\n",   (void *)&local);
    printf("heap          = %p   (heap)\n",    (void *)heap);

    printf("\n==== 本进程的 /proc/self/maps ====\n");
    /* /proc/self/maps 列出当前进程所有映射：地址范围、权限、偏移、设备、inode、名字 */
    FILE *maps = fopen("/proc/self/maps", "r");
    if (maps != NULL) {
        char line[512];
        while (fgets(line, sizeof(line), maps) != NULL) {
            fputs(line, stdout);
        }
        fclose(maps);
    } else {
        printf("(无法打开 /proc/self/maps，可能不是 Linux)\n");
    }

    free(heap);   /* 释放堆内存，避免泄漏 */
    return 0;
}
