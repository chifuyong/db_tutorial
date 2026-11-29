/*
 * app.h —— 多文件工程的公共接口
 *
 * 这里只放【声明】：
 *   - 函数声明（让别的 .c 知道“有这个函数”）
 *   - extern 变量声明（让别的 .c 知道“有这个全局变量”，但不在这里分配存储）
 *
 * 定义（真正分配存储 / 写函数体）分别放在 counter.c 和 helper.c。
 */
#ifndef APP_H
#define APP_H

void counter_inc(void);      /* 定义在 counter.c */
int  counter_get(void);      /* 定义在 counter.c */

int  helper(void);           /* 定义在 helper.c */
extern int helper_value;     /* 定义在 helper.c（这里只是声明） */

#endif /* APP_H */
