# T06 练习参考答案

## 练习 1：修复五个 bug

```c
/* oob：i < n */
for (int i = 0; i < n; i++) a[i] = i;

/* uaf：free 后不要再读 */
int v = *p;
free(p);
printf("%d\n", v);

/* leak：用完后 free */
void *q = malloc(64);
free(q);

/* overflow：改用无符号或先检查边界 */
unsigned int u = UINT_MAX;
u = u + 1;            /* 无符号回绕，定义良好 */

/* shift：移位次数必须 < 位宽 */
int x = 1;
int n = 3;            /* 而不是 40 */
printf("%d\n", x << n);
```

重新构建并跑：

```bash
make clean && make
make asan
```

不再出现 `heap-use-after-free`、`leaked`、`signed integer overflow`、`shift exponent`。

## 练习 2：对修复后的代码跑 `-fanalyzer`

```bash
gcc -std=c11 -Wall -Wextra -g -O0 -fanalyzer -c fixed.c -o /dev/null
```

没有 `CWE-416`（use after free）和 `CWE-476`（NULL deref）的警告，说明静态分析也过了。

## 练习 3：UBSan vs ASan

- **ASan** 擅长“内存边界/生命周期”：
  - 例：`int *p = malloc(4); p[4] = 1;` → heap-buffer-overflow；
  - 例：`free(p); *p = 1;` → heap-use-after-free。
- **UBSan** 擅长“语言层未定义行为”：
  - 例：`INT_MAX + 1` → signed integer overflow；
  - 例：`1 << 40` → shift exponent too large；
  - 例：`*(int *)NULL = 1` → store to null pointer。

两者都用 `-fsanitize=...` 开启，常常一起开（`address,undefined`）。
