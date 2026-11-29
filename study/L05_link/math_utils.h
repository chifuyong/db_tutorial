/*
 * math_utils.h —— 对外“声明”接口
 *
 * 头文件里通常只放【声明】（告诉编译器有这么个东西），
 * 真正的【定义】（分配存储 / 写出函数体）放在 .c 里。
 *
 * 使用 include guard 防止重复包含（L02 学过）。
 */
#ifndef MATH_UTILS_H
#define MATH_UTILS_H

/* 函数声明：只是告诉编译器“add 收两个 int、返回 int”，没有函数体 */
int add(int a, int b);
int mul(int a, int b);

/* extern：声明“这个变量在别处定义”，这里不分配存储 */
extern int math_calls;

#endif /* MATH_UTILS_H */
