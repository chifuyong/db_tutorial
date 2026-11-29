/*
 * expand.c —— 专门用来“干净地”观察宏展开的最小例子
 *
 * 它不 include 任何头文件，所以 gcc -E -P expand.c 的输出很短，
 * 能一眼看清预处理把宏替换成了什么。
 */

#define PI 3.14159
#define SQUARE(x) ((x) * (x))
#define CONCAT(a, b) a##b

int CONCAT(var, 1) = SQUARE(1 + 2);
double circle = PI * SQUARE(2);
