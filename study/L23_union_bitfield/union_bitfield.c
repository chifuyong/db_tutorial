/*
 * ============================================================================
 * L23 union_bitfield.c —— 联合体 union、枚举 enum、位域 bit-field
 * ============================================================================
 *
 * 1) union：所有成员共用同一块内存（从偏移 0 开始叠加）。
 *    union 的大小 = 最大成员的大小（再按最大对齐取整）。
 *    典型用途：同一块数据的不同“视角”（整数 <-> 字节 <-> 高低位）。
 *
 * 2) enum：给整数常量起名字，底层就是 int（通常）。
 *
 * 3) 位域（bit-field）：在结构体里按“位”分配成员，例如 a:1 表示 a 只占 1 位。
 *    注意：位域的内存布局（谁在高位、如何打包）是【实现定义】的，不可跨平台假设。
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>

/* 联合体：u32 / 4 个字节 / 两个 16 位部分，全部叠在同一块 4 字节上 */
union U {
    uint32_t u32;
    uint8_t  bytes[4];
    struct {
        uint16_t lo;
        uint16_t hi;
    } parts;
};

/* 位域：总共 1+2+3+2(padding)+4 = 12 位，通常占 4 字节 */
struct Flags {
    unsigned int a : 1;   /* 1 位 */
    unsigned int b : 2;   /* 2 位 */
    unsigned int c : 3;   /* 3 位 */
    unsigned int   : 2;   /* 无名位域：占 2 位，仅用于对齐/留空 */
    unsigned int d : 4;   /* 4 位 */
};

/* 枚举：底层是整数 */
enum Color {
    RED = 0,
    GREEN = 5,
    BLUE          /* 前一个 +1 = 6 */
};

int main(void)
{
    printf("==== union：同一块内存的不同视角 ====\n");
    union U u;
    u.u32 = 0x11223344u;

    printf("u.u32        = 0x%08x\n", u.u32);
    printf("字节（小端） : ");
    for (int i = 0; i < 4; i++) {
        printf("%02x ", u.bytes[i]);
    }
    printf("\n");
    printf("lo=0x%04x  hi=0x%04x\n", u.parts.lo, u.parts.hi);
    printf("sizeof(union U) = %zu（最大成员 4 字节）\n", sizeof(union U));

    printf("\n==== 位域 ====\n");
    struct Flags f;
    memset(&f, 0, sizeof f);

    f.a = 1;        /* 1 位：0/1 */
    f.b = 2;        /* 2 位：0..3 */
    f.c = 5;        /* 3 位：0..7 */
    f.d = 9;        /* 4 位：0..15 */

    printf("sizeof(struct Flags) = %zu\n", sizeof f);
    printf("a=%u b=%u c=%u d=%u\n", f.a, f.b, f.c, f.d);

    /* 把位域结构体按原始字节/整数打印，看看位是怎么摆的（实现定义） */
    uint32_t raw = 0;
    memcpy(&raw, &f, sizeof f);
    printf("原始位模式 raw = 0x%08x\n", raw);

    /* 位域宽度决定了能存的范围：3 位最大 7，赋 8 会被截断 */
    f.c = 7;
    printf("f.c = 7  -> %u\n", f.c);
    unsigned int big = 8;
    f.c = big;      /* 8 二进制 1000，只保留低 3 位 -> 0 */
    printf("f.c = 8  -> %u（被截断）\n", f.c);

    printf("\n==== enum ====\n");
    printf("RED=%d GREEN=%d BLUE=%d\n", RED, GREEN, BLUE);
    printf("sizeof(enum Color) = %zu\n", sizeof(enum Color));

    return 0;
}
