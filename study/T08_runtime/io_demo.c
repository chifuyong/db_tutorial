/* T08 io_demo.c —— 供 strace / gprof / gcov / perf 观察的小程序 */
#include <stdio.h>
#include <stdlib.h>

/* 递归 fib：故意慢，方便 profiler 看到热点 */
static unsigned long fib(int n)
{
    if (n < 2) {
        return (unsigned long)n;
    }
    return fib(n - 1) + fib(n - 2);
}

int main(void)
{
    const char *path = "t08_demo.txt";

    /* 写 1000 行，制造一批 write 系统调用 */
    FILE *f = fopen(path, "w");
    if (f == NULL) {
        perror("fopen");
        return 1;
    }
    for (int i = 0; i < 1000; i++) {
        fprintf(f, "line %d\n", i);
    }
    fclose(f);

    /* 读回并数行 */
    f = fopen(path, "r");
    if (f == NULL) {
        perror("fopen");
        return 1;
    }
    char buf[128];
    int lines = 0;
    while (fgets(buf, sizeof buf, f) != NULL) {
        lines++;
    }
    fclose(f);
    remove(path);

    printf("lines = %d, fib(35) = %lu\n", lines, fib(35));
    puts("done");   /* 供 LD_PRELOAD 演示 */
    return 0;
}
