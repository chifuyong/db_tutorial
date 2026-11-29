/*
 * ============================================================================
 * L09 integers.c —— 整数的内存真相：大小、补码、字节序、提升
 * ============================================================================
 *
 * 本课要把这些“感觉”变成可验证的事实：
 *   1) 每种整型到底几字节（sizeof）；
 *   2) 负数在内存里是“补码”，-1 就是全 1；
 *   3) 多字节整数在内存里的字节顺序（字节序 / endianness）；
 *   4) unsigned 的回绕是“定义良好的”，signed 溢出是“未定义行为”；
 *   5) 小于 int 的类型参与运算时会被“整型提升”成 int。
 */

#include <stdio.h>
#include <limits.h>   /* INT_MAX、UINT_MAX 等 */
#include <stdint.h>   /* int32_t、uint8_t 等定长类型 */
#include <stddef.h>   /* size_t */

/*
 * 把一段内存按“字节”打印出来。
 * 关键技巧：用 unsigned char* 逐字节查看“对象表示(object representation)”，
 * 这是 C 标准允许的合法做法（char 家族可以别名任何对象）。
 */
static void dump_bytes(const char *label, const void *p, size_t n)
{
    const unsigned char *b = (const unsigned char *)p;

    printf("%-18s:", label);
    for (size_t i = 0; i < n; i++) {
        printf(" %02x", b[i]);
    }
    printf("\n");
}

int main(void)
{
    printf("==== sizeof（单位：字节）====\n");
    printf("char        = %zu\n", sizeof(char));
    printf("short       = %zu\n", sizeof(short));
    printf("int         = %zu\n", sizeof(int));
    printf("long        = %zu\n", sizeof(long));
    printf("long long   = %zu\n", sizeof(long long));
    printf("void *      = %zu\n", sizeof(void *));
    printf("size_t      = %zu\n", sizeof(size_t));
    printf("int32_t     = %zu\n", sizeof(int32_t));
    printf("int64_t     = %zu\n", sizeof(int64_t));

    printf("\n==== 取值范围 ====\n");
    printf("CHAR_BIT  = %d\n", CHAR_BIT);
    printf("SCHAR_MIN = %d, SCHAR_MAX = %d, UCHAR_MAX = %u\n",
           SCHAR_MIN, SCHAR_MAX, (unsigned)UCHAR_MAX);
    printf("INT_MIN   = %d, INT_MAX = %d, UINT_MAX = %u\n",
           INT_MIN, INT_MAX, UINT_MAX);
    printf("LLONG_MIN = %lld, LLONG_MAX = %lld, ULLONG_MAX = %llu\n",
           (long long)LLONG_MIN, (long long)LLONG_MAX,
           (unsigned long long)ULLONG_MAX);

    printf("\n==== 负数 = 补码 ====\n");
    int neg1 = -1;
    int neg2 = -2;
    printf("int  -1 -> 0x%08x\n", (unsigned)neg1);
    printf("int  -2 -> 0x%08x\n", (unsigned)neg2);
    dump_bytes("int -1 的字节", &neg1, sizeof neg1);
    dump_bytes("int -2 的字节", &neg2, sizeof neg2);

    printf("\n==== 字节序（endianness）====\n");
    /* 0x01020304 拆成 4 个字节：01 02 03 04（高位 -> 低位） */
    int32_t v = 0x01020304;
    dump_bytes("0x01020304", &v, sizeof v);
    printf("若内存里是 04 03 02 01，就是【小端 little-endian】\n");

    printf("\n==== 无符号回绕（定义良好）====\n");
    unsigned int u = UINT_MAX;
    printf("UINT_MAX       = %u\n", u);
    u = u + 1;                 /* 无符号溢出：按 2^32 取模，回绕到 0 */
    printf("UINT_MAX + 1   = %u\n", u);

    printf("\n==== 有符号 vs 无符号的同一串位 ====\n");
    unsigned int bits = 0xffffffffu;
    printf("作为 unsigned : %u\n", bits);
    printf("as int (位不变): %d\n", (int)bits);   /* 同一串位，按有符号解释是 -1 */

    printf("\n==== 整型提升（integer promotion）====\n");
    unsigned char a = 200;
    unsigned char b = 100;
    /* a、b 会先被提升为 int，再做加法，所以 200+100=300 不会在 8 位里回绕 */
    int sum = a + b;
    printf("unsigned char a=%u b=%u, a+b=%d (提升为 int 后计算)\n", a, b, sum);

    printf("\n==== 窄类型截断/符号解释 ====\n");
    uint8_t u8 = 200;
    int8_t s8 = (int8_t)u8;    /* 200 超出 int8_t 范围；本平台按二进制补码解释为 -56 */
    printf("uint8_t 200 -> int8_t %d, 0x%02x\n", s8, (unsigned)(uint8_t)s8);

    return 0;
}
