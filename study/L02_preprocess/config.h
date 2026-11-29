/*
 * config.h —— 演示“头文件卫哨”(include guard)
 *
 * 为什么需要卫哨？
 *   如果同一个 .c 里多次 #include 同一个头文件，或者两个头文件互相包含，
 *   头文件内容会被重复粘贴，导致“重复定义”等编译错误。
 *
 * 卫哨的原理：
 *   第一次进来时 STUDY_CONFIG_H 还没定义 -> 进入 #ifndef，定义它，并展开内容；
 *   第二次进来时 STUDY_CONFIG_H 已定义 -> #ifndef 为假，整份内容被预处理跳过。
 */
#ifndef STUDY_CONFIG_H   /* 如果没有定义过 STUDY_CONFIG_H ... */
#define STUDY_CONFIG_H   /* ... 就定义它，防止下次再进来 */

#define PROJECT_NAME "study-c"

/* 放一个类型定义进来：这样一旦重复展开，就会报“重复定义”，
 * 更能体现头文件卫哨的必要性（宏重复定义相同内容其实不报错）。 */
typedef struct {
    int x;
    int y;
} StudyPoint;

#endif /* STUDY_CONFIG_H */
