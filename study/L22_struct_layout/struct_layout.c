/*
 * ============================================================================
 * L22 struct_layout.c —— 结构体内存布局：对齐、padding、offsetof
 * ============================================================================
 *
 * 结构体成员不是“紧挨着”排的，编译器会为了让每个成员满足对齐要求而插入空隙，
 * 这些空隙叫 padding（填充）。结果：
 *
 *   sizeof(struct) >= 所有成员大小之和
 *
 * 规则（简化版，x86-64 System V）：
 *   - 每个成员放在“它自身对齐值”的整数倍偏移处；
 *   - 结构体总大小要补齐到“最大成员对齐值”的整数倍；
 *   - 用 offsetof(struct, member) 查成员偏移，用 _Alignof 查对齐。
 *
 * 调整成员顺序可以显著减少 padding。
 */

#include <stdio.h>
#include <stddef.h>   /* offsetof */
#include <string.h>   /* memset */

/* 不好：char 后接 int，会插 3 字节 padding */
struct Bad {
    char a;   /* offset 0 */
    int  b;   /* 需要 4 对齐 -> offset 4，1..3 是 padding */
    char c;   /* offset 8 */
};

/* 好：把大对齐的放前面，减少 padding */
struct Good {
    int  b;   /* offset 0 */
    char a;   /* offset 4 */
    char c;   /* offset 5 */
    /* 6..7 是尾部 padding，使总大小是 4 的倍数 */
};

/* 混合：double 需要 8 对齐 */
struct Mixed {
    char   a;   /* offset 0 */
    double d;   /* offset 8，1..7 是 padding */
    char   b;   /* offset 16 */
};

/* GNU 扩展：取消填充，让成员紧挨（可能产生非对齐访问，慎用） */
struct Packed {
    char a;
    int  b;
    char c;
} __attribute__((packed));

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
    printf("==== 基本类型 ====\n");
    printf("sizeof(char)=%zu  align=%zu\n", sizeof(char), _Alignof(char));
    printf("sizeof(int) =%zu  align=%zu\n", sizeof(int), _Alignof(int));
    printf("sizeof(double)=%zu align=%zu\n", sizeof(double), _Alignof(double));

    printf("\n==== struct Bad ====\n");
    printf("sizeof=%zu  align=%zu\n", sizeof(struct Bad), _Alignof(struct Bad));
    printf("offsetof a=%zu b=%zu c=%zu\n",
           offsetof(struct Bad, a), offsetof(struct Bad, b),
           offsetof(struct Bad, c));

    struct Bad bad;
    memset(&bad, 0, sizeof bad);
    bad.a = 0x11;
    bad.b = 0x22334455;
    bad.c = 0x66;
    dump_bytes("Bad 的字节", &bad, sizeof bad);

    printf("\n==== struct Good（重排后）====\n");
    printf("sizeof=%zu  align=%zu\n", sizeof(struct Good), _Alignof(struct Good));
    printf("offsetof b=%zu a=%zu c=%zu\n",
           offsetof(struct Good, b), offsetof(struct Good, a),
           offsetof(struct Good, c));

    struct Good good;
    memset(&good, 0, sizeof good);
    good.b = 0x22334455;
    good.a = 0x11;
    good.c = 0x66;
    dump_bytes("Good 的字节", &good, sizeof good);

    printf("\n==== struct Mixed ====\n");
    printf("sizeof=%zu  align=%zu\n", sizeof(struct Mixed), _Alignof(struct Mixed));
    printf("offsetof a=%zu d=%zu b=%zu\n",
           offsetof(struct Mixed, a), offsetof(struct Mixed, d),
           offsetof(struct Mixed, b));

    printf("\n==== struct Packed（GNU 扩展，无 padding）====\n");
    printf("sizeof=%zu  align=%zu\n",
           sizeof(struct Packed), _Alignof(struct Packed));
    printf("offsetof a=%zu b=%zu c=%zu\n",
           offsetof(struct Packed, a), offsetof(struct Packed, b),
           offsetof(struct Packed, c));

    return 0;
}
