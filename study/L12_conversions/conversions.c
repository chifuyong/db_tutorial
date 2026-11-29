/*
 * ============================================================================
 * L12 conversions.c —— 类型转换：提升 / 截断 / 符号扩展 / 对齐初探
 * ============================================================================
 *
 * C 的转换分两类：
 *   1) 隐式转换（编译器自动做）：整型提升、通常算术转换、赋值转换……
 *   2) 显式转换（你写 cast）：(int)x、(unsigned char)y……
 *
 * 本节重点看“位是怎么变的”：
 *   - 窄化：取低位字节（截断）；
 *   - 拓宽：符号扩展（signed）或零扩展（unsigned）；
 *   - 有符号 <-> 无符号：位不变，解释变；
 *   - 浮点 -> 整数：向零截断；
 *   - 整型提升：小类型先变 int 再运算。
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>

static void dump(const char *label, const void *p, size_t n)
{
    const unsigned char *b = (const unsigned char *)p;
    printf("%-22s:", label);
    for (size_t i = 0; i < n; i++) {
        printf(" %02x", b[i]);
    }
    printf("\n");
}

int main(void)
{
    printf("==== 窄化：截断到低位 ====\n");
    int i = 300;
    unsigned char uc = (unsigned char)i;   /* 300 = 0x12c，取低 8 位 0x2c = 44 */
    signed char   sc = (signed char)i;     /* 同样取低 8 位，0x2c = 44 */
    printf("int 300 -> unsigned char %u, signed char %d\n", uc, sc);

    int big = 0x12345678;
    short sh = (short)big;                 /* 取低 16 位 0x5678 = 22136 */
    printf("0x12345678 -> short 0x%04x (%d)\n", (unsigned short)sh, sh);
    dump("int 0x12345678 字节", &big, sizeof big);
    dump("short 0x5678 字节", &sh, sizeof sh);

    printf("\n==== 拓宽：符号扩展 vs 零扩展 ====\n");
    int8_t  s8 = -1;      /* 8 位全 1：0xff */
    uint8_t u8 = 255;     /* 8 位全 1：0xff */
    int xs = s8;          /* signed 拓宽：高位补符号位 1 -> 0xffffffff */
    int xu = u8;          /* unsigned 拓宽：高位补 0 -> 0x000000ff */
    printf("int8_t  -1 (0xff) -> int 0x%08x (%d)\n", (unsigned)xs, xs);
    printf("uint8_t 255(0xff) -> int 0x%08x (%d)\n", (unsigned)xu, xu);

    printf("\n==== 有符号 <-> 无符号：位不变 ====\n");
    int neg = -1;
    unsigned int uneg = (unsigned int)neg;
    printf("(unsigned)-1 = %u  (即 0x%08x)\n", uneg, uneg);
    printf("同一串位按 int 解释 = %d\n", (int)uneg);

    printf("\n==== 有符号/无符号混合比较的坑 ====\n");
    int a = -1;
    unsigned int b = 1;
    /* a 会被转成 unsigned，-1 变成 4294967295，于是 -1 < 1 为假 */
    printf("(-1 < 1u) = %d\n", a < b);

    printf("\n==== sizeof 的陷阱（size_t 是无符号）====\n");
    printf("sizeof(int) - 5 = %zu  (下溢成巨大的无符号数)\n", sizeof(int) - 5);

    printf("\n==== 浮点 -> 整数：向零截断 ====\n");
    double d = 3.99;
    double nd = -3.99;
    printf("(int)3.99  = %d\n", (int)d);
    printf("(int)-3.99 = %d\n", (int)nd);

    printf("\n==== 整型提升 ====\n");
    unsigned char c1 = 200, c2 = 100;
    printf("unsigned char 200 + 100 = %d （提升为 int）\n", c1 + c2);
    unsigned short us = 65535;
    printf("unsigned short 65535 + 1 = %d\n", us + 1);

    printf("\n==== 对齐（alignment）初探 ====\n");
    printf("_Alignof: char=%zu short=%zu int=%zu long=%zu double=%zu void*=%zu\n",
           _Alignof(char), _Alignof(short), _Alignof(int),
           _Alignof(long), _Alignof(double), _Alignof(void *));

    char  c;
    int   ii;
    double dd;
    printf("&c = %p, &ii = %p, &dd = %p\n", (void *)&c, (void *)&ii, (void *)&dd);
    printf("地址是否按各自对齐要求取模为 0: char=%lu int=%lu double=%lu\n",
           (unsigned long)((uintptr_t)&c  % _Alignof(char)),
           (unsigned long)((uintptr_t)&ii % _Alignof(int)),
           (unsigned long)((uintptr_t)&dd % _Alignof(double)));

    return 0;
}
