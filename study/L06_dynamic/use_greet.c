/*
 * ============================================================================
 * L06 use_greet.c —— 使用共享库 libgreet.so 的程序
 * ============================================================================
 *
 * 这个文件只 include 声明，编译成 use_greet.o 时 greet 是 U（未定义）。
 * 链接时 -lgreet 会找到 libgreet.so，但由于是动态库：
 *   - 可执行文件里不会把 greet 的代码“拷进来”；
 *   - 只记录一条 NEEDED: libgreet.so；
 *   - 对 greet 的调用变成 call greet@plt（先跳到 PLT 跳板）。
 * greet 的真实地址由动态链接器在【程序启动时/首次调用时】填进 GOT。
 */

#include "greet.h"

int main(void)
{
    greet("dynamic linking");
    return 0;
}
