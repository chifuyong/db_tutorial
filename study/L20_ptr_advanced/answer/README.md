# L20 练习参考答案

## 练习 1：按运算符返回函数指针

```c
typedef int (*binop)(int, int);

static int add(int a, int b) { return a + b; }
static int sub(int a, int b) { return a - b; }
static int mul(int a, int b) { return a * b; }

binop choose(char op)
{
    switch (op) {
        case '+': return add;
        case '-': return sub;
        case '*': return mul;
        default:  return NULL;
    }
}

int main(void)
{
    binop f = choose('*');
    if (f != NULL) {
        printf("%d\n", f(6, 7));   /* 42 */
    }
    return 0;
}
```

注意 `choose` 的声明 `int (*choose(char op))(int,int)` 读起来绕，用 `typedef` 清爽很多：
`binop choose(char op)`。

## 练习 2：三种 const

```c
const int *p;          /* p 可改指向；不能通过 p 改 *p */
int * const p = &x;    /* p 不能改指向；可以改 *p */
const int * const p = &x; /* 两者都不能改 */
```

从右往左读：

- `const int *p` → `p` is pointer to `const int`。
- `int * const p` → `p` is const pointer to `int`。
- `const int * const p` → `p` is const pointer to `const int`。

## 练习 3：修改调用者的指针

```c
void set_ptr(int **pp, int *target)
{
    *pp = target;   /* 改的是调用者那个指针变量本身 */
}

int main(void)
{
    int a = 1, b = 2;
    int *p = &a;
    set_ptr(&p, &b);
    printf("*p = %d\n", *p);   /* 2 */
    return 0;
}
```

`pp` 的类型是 `int**`，它存的是 `&p`；`*pp` 就是 `p` 本身，所以 `*pp = target` 修改了 `p`。
这就是多级指针的经典用途：**在函数里改变调用者的指针指向**。
