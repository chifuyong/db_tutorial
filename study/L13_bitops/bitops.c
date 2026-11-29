/*
 * ============================================================================
 * L13 bitops.c —— 位运算：直接操作二进制位
 * ============================================================================
 *
 * 位运算直接作用于整数的“位模式”，是底层编程的日常工具：
 *   &  与：清零某些位（用掩码）
 *   |  或：置位某些位
 *   ^  异或：翻转某些位 / 判断不同
 *   ~  取反：0/1 互换
 *   << 左移：乘以 2 的幂（低位补 0）
 *   >> 右移：除以 2 的幂（逻辑/算术取决于类型）
 *
 * 位编号约定：最低位是 bit 0，最高位是 bit 31（对 32 位而言）。
 */

#include <stdio.h>
#include <stdint.h>

/* 把 32 位整数的位模式打印成 0/1，最高位在左 */
static void bits32(const char *label, uint32_t x)
{
    printf("%-22s 0x%08x ", label, x);
    for (int i = 31; i >= 0; i--) {
        putchar(((x >> i) & 1u) ? '1' : '0');
    }
    putchar('\n');
}

int main(void)
{
    printf("==== 置位 / 清位 / 翻转 / 检查 ====\n");
    const uint32_t READ  = 1u << 0;   /* 0b001 */
    const uint32_t WRITE = 1u << 1;   /* 0b010 */
    const uint32_t EXEC  = 1u << 2;   /* 0b100 */

    uint32_t flags = 0;
    flags |= READ | WRITE;            /* 置位：用 | */
    bits32("set READ|WRITE", flags);
    flags |= EXEC;
    bits32("set EXEC", flags);
    flags &= ~WRITE;                  /* 清位：用 & ~ */
    bits32("clear WRITE", flags);
    flags ^= READ;                    /* 翻转：用 ^ */
    bits32("toggle READ", flags);

    printf("has EXEC?  %d\n", (flags & EXEC) != 0);
    printf("has WRITE? %d\n", (flags & WRITE) != 0);

    printf("\n==== 掩码与移位 ====\n");
    uint32_t x = 0x12345678u;
    bits32("x", x);
    bits32("x & 0x000000ff", x & 0xffu);      /* 取最低字节 */
    bits32("x >> 8", x >> 8);                 /* 右移 8 位 */
    bits32("x << 4", x << 4);                 /* 左移 4 位 */
    bits32("(x >> 8) & 0xff", (x >> 8) & 0xffu); /* 取第 1 个字节 */

    printf("\n==== 逻辑运算 vs 位运算 ====\n");
    uint32_t a = 0x0f0fu, b = 0x00ffu;
    printf("a & b  = 0x%08x\n", a & b);
    printf("a | b  = 0x%08x\n", a | b);
    printf("a ^ b  = 0x%08x\n", a ^ b);
    printf("~a     = 0x%08x\n", ~a);
    printf("a && b = %d, a || b = %d, !a = %d\n", a && b, a || b, !a);

    printf("\n==== 短路求值（&& / ||）====\n");
    int i = 0;
    if (0 && ++i) { /* 左边为假，右边不执行 */ }
    printf("after (0 && ++i): i = %d\n", i);
    if (1 || ++i) { /* 左边为真，右边不执行 */ }
    printf("after (1 || ++i): i = %d\n", i);

    printf("\n==== 负数右移：算术右移 ====\n");
    int neg = -16;
    printf("-16 >> 2 = %d\n", neg >> 2);       /* gcc: 高位补 1，-16/4 = -4 */
    uint32_t uneg = (uint32_t)neg;
    bits32("(uint32_t)-16", uneg);
    bits32("(uint32_t)-16 >> 2", uneg >> 2); /* 无符号：高位补 0 */

    return 0;
}
