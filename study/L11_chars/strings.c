/*
 * ============================================================================
 * L11 strings.c —— 字符与字符串的字节真相
 * ============================================================================
 *
 * 关键点：
 *   1) char 是 1 字节的整数；ASCII 只是给它约定的编码（'A'=65）。
 *   2) C 字符串 = 一串字节 + 结尾的 '\0'（0 号字节）。
 *   3) char[] 和 char* 看似都能表示字符串，但内存布局完全不同：
 *        - char s[] = "hello";  -> 数组在栈/数据段，内容可改；
 *        - char *p = "hello";   -> 指针在栈，指向 .rodata 里的字面量，内容不可改。
 *   4) 中文在 UTF-8 里是“多字节”，一个汉字通常 3 字节。
 *   5) char 是否带符号是实现定义的：>127 的值在 signed/unsigned 下解释不同。
 */

#include <stdio.h>
#include <string.h>

/* 按字节打印一段内存 */
static void dump(const char *label, const void *p, size_t n)
{
    const unsigned char *b = (const unsigned char *)p;
    printf("%-16s:", label);
    for (size_t i = 0; i < n; i++) {
        printf(" %02x", b[i]);
    }
    printf("\n");
}

int main(void)
{
    printf("==== 字符就是小整数 ====\n");
    printf("'A' = %d (0x%02x)\n", 'A', (unsigned)'A');
    printf("'0' = %d, ' ' = %d, '\\n' = %d\n", '0', ' ', '\n');

    printf("\n==== 数组 vs 指针 ====\n");
    char s[] = "hello";        /* 数组：6 个字节都在数组自己的存储里 */
    const char *p = "hello";   /* 指针：指向 .rodata 的只读字面量 */
    printf("sizeof(s) = %zu  strlen(s) = %zu\n", sizeof s, strlen(s));
    printf("sizeof(p) = %zu  strlen(p) = %zu\n", sizeof p, strlen(p));
    dump("s 的内存", s, sizeof s);   /* 68 65 6c 6c 6f 00 */

    printf("\n==== 中文 = UTF-8 多字节 ====\n");
    const char *zh = "内存";
    printf("sizeof(\"内存\") = %zu  strlen(\"内存\") = %zu\n",
           sizeof "内存", strlen("内存"));
    dump("zh 的内存", zh, strlen(zh) + 1);   /* e5 86 85 e5 ad 98 00 */

    printf("\n==== char 的符号性 ====\n");
    unsigned char uc = 0x80;          /* 无符号：128 */
    signed char sc = (signed char)uc; /* 有符号：按补码解释为 -128 */
    char ch = (char)200;              /* 本平台 char 默认 signed */
    printf("unsigned char 0x80 = %u\n", uc);
    printf("signed   char 0x80 = %d\n", sc);
    printf("(char)200 = %d\n", ch);

    printf("\n==== sizeof(buf) 与 strlen(buf) 的区别 ====\n");
    char buf[16] = "abc";             /* 只初始化前 4 字节，其余补 0 */
    printf("sizeof(buf) = %zu  strlen(buf) = %zu\n", sizeof buf, strlen(buf));
    dump("buf", buf, sizeof buf);

    printf("\n==== 字符串比较 ====\n");
    printf("strcmp(\"abc\", \"abd\") = %d\n", strcmp("abc", "abd"));

    return 0;
}
