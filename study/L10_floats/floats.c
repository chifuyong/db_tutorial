/*
 * ============================================================================
 * L10 floats.c —— 浮点数的内存真相：IEEE-754
 * ============================================================================
 *
 * float / double 不是“精确的小数”，而是按 IEEE-754 标准打包的：
 *
 *   float  (32 位) = 1 位符号 + 8 位阶码 + 23 位尾数
 *   double (64 位) = 1 位符号 + 11 位阶码 + 52 位尾数
 *
 * 本文件做三件事：
 *   1) 把 float/double 的位模式打印成十六进制，肉眼对照 IEEE-754；
 *   2) 展示二进制浮点的精度误差（0.1 + 0.2 != 0.3）；
 *   3) 展示特殊值：+0 / -0 / inf / nan。
 *
 * 查看位模式用 memcpy 把 float 的字节拷进整数，这是标准、无别名问题的做法。
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

/* 把 float 的 32 位位模式取出来 */
static uint32_t f2u(float f)
{
    uint32_t u;
    memcpy(&u, &f, sizeof u);
    return u;
}

/* 把 double 的 64 位位模式取出来 */
static uint64_t d2u(double d)
{
    uint64_t u;
    memcpy(&u, &d, sizeof u);
    return u;
}

/* 按字节打印（小端机器上会看到低位字节在前） */
static void dump_bytes(const char *label, const void *p, size_t n)
{
    const unsigned char *b = (const unsigned char *)p;
    printf("%-22s:", label);
    for (size_t i = 0; i < n; i++) {
        printf(" %02x", b[i]);
    }
    printf("\n");
}

static void show_float(const char *label, float f)
{
    printf("%-12s float = %-14.9g  bits = 0x%08x\n", label, (double)f, f2u(f));
}

static void show_double(const char *label, double d)
{
    printf("%-12s double= %-20.15g bits = 0x%016llx\n",
           label, d, (unsigned long long)d2u(d));
}

int main(void)
{
    printf("==== 大小 ====\n");
    printf("sizeof(float)  = %zu\n", sizeof(float));
    printf("sizeof(double) = %zu\n", sizeof(double));

    printf("\n==== 常见 float 的位模式 ====\n");
    show_float("1.0f", 1.0f);
    show_float("-1.0f", -1.0f);
    show_float("0.0f", 0.0f);
    show_float("-0.0f", -0.0f);
    show_float("0.5f", 0.5f);
    show_float("0.1f", 0.1f);
    show_float("inf", INFINITY);
    show_float("-inf", -INFINITY);
    show_float("nan", NAN);

    printf("\n==== float 1.0f 的内存字节（小端）====\n");
    float one = 1.0f;
    dump_bytes("float 1.0f", &one, sizeof one);   /* 00 00 80 3f */

    printf("\n==== double 的位模式 ====\n");
    show_double("1.0", 1.0);
    show_double("0.1", 0.1);

    printf("\n==== 精度误差：0.1 + 0.2 != 0.3 ====\n");
    printf("0.1f + 0.2f == 0.3f ? %d\n", (0.1f + 0.2f) == 0.3f);
    printf("0.1  + 0.2  == 0.3  ? %d\n", (0.1 + 0.2) == 0.3);
    printf("0.1f + 0.2f = %.9g\n", (double)(0.1f + 0.2f));
    printf("0.1  + 0.2  = %.17g\n", 0.1 + 0.2);

    printf("\n==== 有效位数：加 1 也加不上去 ====\n");
    float  bigf = 16777216.0f;         /* 2^24，float 尾数只能精确到 2^24 */
    printf("float  2^24 + 1 == 2^24 ? %d\n", (bigf + 1.0f) == bigf);
    double bigd = 9007199254740992.0;  /* 2^53，double 尾数上限 */
    printf("double 2^53 + 1 == 2^53 ? %d\n", (bigd + 1.0) == bigd);

    printf("\n==== 特殊值判断 ====\n");
    printf("isinf(INFINITY) = %d\n", isinf(INFINITY) != 0);
    printf("isnan(NAN)      = %d\n", isnan(NAN) != 0);
    printf("NAN == NAN      = %d   (NaN 不等于任何值，包括自己)\n", NAN == NAN);

    return 0;
}
