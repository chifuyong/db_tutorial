/*
 * ============================================================================
 * L25 heap.c —— 动态内存：malloc / calloc / realloc / free 与堆
 * ============================================================================
 *
 * 栈上的对象大小在编译时确定，生命周期随函数结束。
 * 需要“运行时可大可小、跨函数存活”的内存时，就要用【堆】。
 *
 *   malloc(n)      : 申请 n 字节，内容未初始化
 *   calloc(n, size): 申请 n*size 字节，并清零
 *   realloc(p, n)  : 把 p 指向的块调整到 n 字节（可能搬移），返回新地址
 *   free(p)        : 释放；free(NULL) 是安全的
 *
 * glibc 的堆里，每个块(chunk)前面有元数据，且返回地址是对齐的，
 * 所以相邻两次 malloc 的地址差通常大于请求大小（见下面的实验）。
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>   /* malloc_usable_size：glibc 扩展 */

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
    printf("==== malloc / free ====\n");
    int *p = malloc(4 * sizeof(int));
    if (p == NULL) {
        return 1;
    }
    for (int i = 0; i < 4; i++) {
        p[i] = i + 1;
    }
    printf("p = %p\n", (void *)p);
    printf("请求 4*sizeof(int) = %zu 字节\n", 4 * sizeof(int));
    printf("malloc_usable_size(p) = %zu 字节（块的实际可用大小）\n",
           malloc_usable_size(p));
    dump_bytes("p 的内容", p, 4 * sizeof(int));
    free(p);

    free(NULL);   /* 合法且安全的空操作 */
    printf("free(NULL) 安全执行\n");

    printf("\n==== calloc：申请并清零 ====\n");
    int *c = calloc(4, sizeof(int));
    if (c == NULL) {
        return 1;
    }
    int all_zero = 1;
    for (int i = 0; i < 4; i++) {
        if (c[i] != 0) {
            all_zero = 0;
        }
    }
    printf("calloc 后全部为 0 ? %d\n", all_zero);
    free(c);

    printf("\n==== realloc：扩容并保留旧数据 ====\n");
    int *r = malloc(2 * sizeof(int));
    if (r == NULL) {
        return 1;
    }
    r[0] = 10;
    r[1] = 20;
    printf("扩容前 r = %p, r[0]=%d, r[1]=%d\n", (void *)r, r[0], r[1]);

    int *nr = realloc(r, 5 * sizeof(int));
    if (nr == NULL) {
        free(r);       /* realloc 失败时原指针仍然有效 */
        return 1;
    }
    printf("扩容后 nr = %p, nr[0]=%d, nr[1]=%d\n", (void *)nr, nr[0], nr[1]);
    /* 新增的 nr[2..4] 内容未初始化，需要自己写 */
    nr[2] = 30;
    nr[3] = 40;
    nr[4] = 50;
    dump_bytes("nr 的内容", nr, 5 * sizeof(int));
    free(nr);

    printf("\n==== 连续分配的间距：chunk 开销 + 对齐 ====\n");
    void *a = malloc(16);
    void *b = malloc(16);
    void *d = malloc(16);
    printf("a = %p\nb = %p\nd = %p\n", a, b, d);
    printf("b - a = %td 字节（请求 16，实际差更多）\n", (char *)b - (char *)a);
    printf("d - b = %td 字节\n", (char *)d - (char *)b);
    printf("a %% 16 = %lu, b %% 16 = %lu（对齐）\n",
           (unsigned long)((size_t)a % 16), (unsigned long)((size_t)b % 16));

    /* glibc 特定：指针前面一个 size_t 是 chunk 的 size 字段，低 3 位是标志位 */
    size_t *chunk_size = (size_t *)a - 1;
    printf("chunk size 字段 = 0x%zx（低 3 位是标志位）\n", *chunk_size);

    free(a);
    free(b);
    free(d);

    return 0;
}
