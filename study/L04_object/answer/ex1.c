/* L04 练习 1 参考答案：观察 const 数组与非 const 数组落在哪个节 */
const char A[] = "hi";   /* 只读数组 -> .rodata，符号类型 R */
char B[] = "hi";         /* 可写数组 -> .data，  符号类型 D */

int main(void)
{
    return A[0] + B[0];
}
