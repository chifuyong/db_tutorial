/*
 * ============================================================================
 * L28 xmacro.c —— 预处理进阶：X-macro、可变参数宏、编译期断言
 * ============================================================================
 *
 * 1) X-macro：用一张“列表宏”同时生成 enum、名字表、遍历代码，
 *    避免多处重复维护同一份列表。
 *
 * 2) 可变参数宏：__VA_ARGS__。
 *
 * 3) do { ... } while (0)：让多语句宏在 if/else 里也安全。
 *
 * 4) _Static_assert：编译期断言，条件不满足直接编译失败。
 *
 * 预处理阶段全部是“文本生成”，运行时不占任何存储。
 */

#include <stdio.h>

/* ---------------------------------------------------------------------------
 * X-macro：一处定义颜色列表，后面用不同 X 展开成不同东西
 * ------------------------------------------------------------------------- */
#define COLOR_LIST(X) \
    X(RED)            \
    X(GREEN)          \
    X(BLUE)

/* 展开成 enum：COLOR_RED, COLOR_GREEN, COLOR_BLUE, COLOR_COUNT */
typedef enum {
#define AS_ENUM(name) COLOR_##name,
    COLOR_LIST(AS_ENUM)
#undef AS_ENUM
    COLOR_COUNT
} Color;

/* 展开成“名字表”：下标就是枚举值 */
static const char *const color_name[] = {
#define AS_NAME(name) [COLOR_##name] = #name,
    COLOR_LIST(AS_NAME)
#undef AS_NAME
};

/* ---------------------------------------------------------------------------
 * 可变参数宏（C99）
 * ------------------------------------------------------------------------- */
#define LOG(fmt, ...)  printf("[LOG] " fmt "\n", __VA_ARGS__)
#define LOG0(fmt)      printf("[LOG] " fmt "\n")

/* ---------------------------------------------------------------------------
 * 多语句宏：用 do { } while (0) 包起来，避免 if/else 悬挂问题
 * ------------------------------------------------------------------------- */
#define CHECK(cond)                       \
    do {                                  \
        if (!(cond)) {                    \
            printf("FAIL: %s (line %d)\n", #cond, __LINE__); \
        }                                 \
    } while (0)

/* 编译期断言：如果 sizeof(int) != 4，编译直接失败 */
_Static_assert(sizeof(int) == 4, "this lesson assumes 32-bit int");

int main(void)
{
    printf("==== X-macro 生成的枚举与名字表 ====\n");
    for (Color c = COLOR_RED; c < COLOR_COUNT; c++) {
        printf("color[%d] = %s\n", (int)c, color_name[c]);
    }

    printf("\n==== 可变参数宏 ====\n");
    LOG("x = %d, y = %d", 1, 2);
    LOG0("no extra args");

    printf("\n==== do-while(0) 宏 ====\n");
    CHECK(1 + 1 == 2);   /* 通过，不打印 */
    CHECK(1 + 1 == 3);   /* 失败，打印 FAIL */

    printf("\n==== 编译器内建宏 ====\n");
    printf("__FILE__ = %s\n", __FILE__);
    printf("__LINE__ = %d\n", __LINE__);
    printf("__func__ = %s\n", __func__);

    printf("\n==== 条件编译 ====\n");
#if defined(__x86_64__)
    printf("target: x86-64\n");
#elif defined(__aarch64__)
    printf("target: arm64\n");
#else
    printf("target: other\n");
#endif

    return 0;
}
