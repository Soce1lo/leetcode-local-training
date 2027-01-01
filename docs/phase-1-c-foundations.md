# 历史 C 基础训练与速查：数组、`qsort`、结构体与 `uthash`

这份文档保留已停止推进的 C 基础题单、练习方法和技术速查。现在从[按能力点和算法选题](../TRAINING.md)挑选练习，再按训练目标选择实现语言。

## 阶段目标

这一轮用十道题复习 LeetCode C11 接口中常见的基础编程方式。

- 使用指针和长度参数遍历、修改一维数组；
- 使用 `qsort` 排序整数、结构体和指针数组；
- 定义结构体并正确访问结构体对象与结构体指针；
- 使用 `uthash` 实现整数集合、计数表和“值 → 信息”映射；
- 使用 `malloc`、`calloc`、`realloc` 和 `free` 管理结果与临时数据；
- 正确维护 `returnSize`、`returnColumnSizes` 和二维返回值；
- 让代码通过 C11 编译警告、官方 Examples 和 Sanitizer。

当时每道题先自己实现，再按题目 README 的训练点和验证方式检查。

## 训练顺序

以下是这一轮选题时使用的顺序。

| 顺序 | 题目 | 主要训练点 | 阶段定位 |
| --- | --- | --- | --- |
| 1 | [0026. 删除有序数组中的重复项](../problems/0026-remove-duplicates-from-sorted-array/README.md) | 一维数组、原地修改、快慢指针 | 数组基础 |
| 2 | [0088. 合并两个有序数组](../problems/0088-merge-sorted-array/README.md) | 双数组、从后向前写入、边界 | 数组基础 |
| 3 | [0217. 存在重复元素](../problems/0217-contains-duplicate/README.md) | 整数数组 `qsort`、相邻扫描 | `qsort` 入门 |
| 4 | [1365. 有多少小于当前数字的数字](../problems/1365-how-many-numbers-are-smaller-than-the-current-number/README.md) | 结构体数组、原始下标、重复值 | `qsort` + 结构体 |
| 5 | [1200. 最小绝对差](../problems/1200-minimum-absolute-difference/README.md) | 排序后扫描、`int **` 结果 | `qsort` + 动态内存 |
| 6 | [0349. 两个数组的交集](../problems/0349-intersection-of-two-arrays/README.md) | 整数集合、去重、节点释放 | `uthash` 集合 |
| 7 | [0350. 两个数组的交集 II](../problems/0350-intersection-of-two-arrays-ii/README.md) | 值到次数、计数递减、删除节点 | `uthash` 计数表 |
| 8 | [0001. 两数之和](../problems/0001-two-sum/README.md) | 值到下标、提前返回、清理路径 | `uthash` 映射 |
| 9 | [1636. 按照频率将数组升序排序](../problems/1636-sort-array-by-increasing-frequency/README.md) | 频率统计、结构体、双排序键 | `uthash` + `qsort` |
| 10 | [0056. 合并区间](../problems/0056-merge-intervals/README.md) | 指针数组排序、二维结果、区间合并 | 综合复习 |

## 每题训练要求

复盘 C 实现时可沿用当时的检查流程。

1. 阅读题目 README 和 C 函数签名，先判断输入是否允许原地修改；
2. 写出涉及的数组、结构体和动态内存所有权；
3. 独立完成 `solution.c`，不在其中加入 `main`、断言或调试输出；
4. 在 `test.c` 中只编排题目官方 Examples；
5. 运行普通测试和 Sanitizer；
6. 检查每个正常返回、提前返回和分配失败分支的内存清理；
7. 需要验证隐藏测试时，再明确执行力扣提交。

## 基础用法速查

### 1. 一维数组与长度

LeetCode 的数组参数通常表现为指针和单独的长度：

```c
void inspect(const int *nums, int numsSize)
{
    for (int i = 0; i < numsSize; ++i)
    {
        int value = nums[i];
        (void)value;
    }
}
```

- `nums[i]` 等价于 `*(nums + i)`；
- 只读参数优先在本地辅助函数中写成 `const int *`；
- 写入前确认题目允许修改输入数组；
- 循环条件使用 `i < numsSize`，不要访问 `nums[numsSize]`。

### 2. 结构体与结构体指针

结构体把排序键、原始下标或哈希表值放在同一个对象中：

```c
struct Item
{
    int value;
    int originalIndex;
};

struct Item item = {.value = 7, .originalIndex = 2};
struct Item *itemPointer = &item;

int valueFromObject = item.value;
int valueFromPointer = itemPointer->value;
```

- 对象使用 `.` 访问成员；
- 结构体指针使用 `->` 访问成员；
- 初始化所有会被读取的字段；
- `sizeof(struct Item)` 是整个结构体的大小，不是结构体指针的大小。

### 3. `qsort` 排序整数数组

`qsort` 的比较函数接收两个元素地址：

```c
#include <stdlib.h>

static int compareIntAscending(const void *left, const void *right)
{
    int leftValue = *(const int *)left;
    int rightValue = *(const int *)right;

    if (leftValue < rightValue)
    {
        return -1;
    }
    if (leftValue > rightValue)
    {
        return 1;
    }
    return 0;
}

qsort(nums, (size_t)numsSize, sizeof(*nums), compareIntAscending);
```

不要直接 `return leftValue - rightValue`，因为较大的整数可能发生有符号溢出。还要记住 `qsort` 会原地改变数组顺序。

### 4. `qsort` 排序结构体数组

比较结构体时，先把元素地址还原为结构体指针：

```c
static int compareItem(const void *left, const void *right)
{
    const struct Item *leftItem = left;
    const struct Item *rightItem = right;

    if (leftItem->value < rightItem->value)
    {
        return -1;
    }
    if (leftItem->value > rightItem->value)
    {
        return 1;
    }
    return 0;
}
```

需要两个排序键时，先比较第一键；第一键相等后再比较第二键。比较结果为 `0` 表示两个元素在当前排序规则下相等。

### 5. `qsort` 排序指针数组

如果数组元素本身是 `int *`，比较函数收到的是“指向数组元素的指针”，因此需要多解引用一层：

```c
static int compareRows(const void *left, const void *right)
{
    const int *leftRow = *(const int *const *)left;
    const int *rightRow = *(const int *const *)right;

    if (leftRow[0] < rightRow[0])
    {
        return -1;
    }
    if (leftRow[0] > rightRow[0])
    {
        return 1;
    }
    return 0;
}
```

`0056` 可以用于复习这一层指针关系。

### 6. `uthash` 整数键节点

一个最小的整数键哈希节点需要包含键、业务数据和 `UT_hash_handle`：

```c
struct NumberEntry
{
    int number;
    int count;
    UT_hash_handle hh;
};
```

正式 `solution.c` 不显式包含本机 `uthash.h`；本地 `test.c` 在包含 `solution.c` 前加载该头文件，使本地编译入口与 LeetCode 提交源码保持分离。

`number` 是键，`count` 是与键关联的数据，`hh` 由 `uthash` 管理。

查找整数键：

```c
struct NumberEntry *found = NULL;
HASH_FIND_INT(table, &number, found);
```

添加节点：

```c
struct NumberEntry *entry = malloc(sizeof(*entry));
if (entry != NULL)
{
    entry->number = number;
    entry->count = 1;
    HASH_ADD_INT(table, number, entry);
}
```

添加前要先决定重复键的处理方式：集合通常忽略重复值，计数表通常递增已有节点的 `count`。

### 7. 删除并释放整个 `uthash` 表

`HASH_ITER` 允许在遍历过程中安全删除当前节点：

```c
static void freeTable(struct NumberEntry **table)
{
    struct NumberEntry *entry = NULL;
    struct NumberEntry *temporary = NULL;

    HASH_ITER(hh, *table, entry, temporary)
    {
        HASH_DEL(*table, entry);
        free(entry);
    }
}
```

哈希表变量最初设为 `NULL`。`HASH_DEL` 只把节点移出表，节点本身仍需调用 `free`。

### 8. 动态一维结果

返回动态数组时，使用元素类型推导分配大小：

```c
int *result = malloc((size_t)capacity * sizeof(*result));
if (result == NULL)
{
    *returnSize = 0;
    return NULL;
}
```

- 成功时设置实际的 `*returnSize`；
- 失败时不要留下非零的返回长度；
- `capacity` 是可容纳元素数，`returnSize` 是实际写入元素数；
- 返回后的内存通常由调用者释放。

### 9. 动态二维结果

LeetCode 的二维返回值通常需要同时分配行指针和列长度：

```c
int **result = malloc((size_t)rowCapacity * sizeof(*result));
int *columnSizes = malloc((size_t)rowCapacity * sizeof(*columnSizes));
```

每一行再单独分配：

```c
result[row] = malloc(2U * sizeof(*result[row]));
columnSizes[row] = 2;
```

任何一行分配失败时，都要释放此前已经成功分配的行、行指针数组和列长度数组。

### 10. `malloc`、`calloc` 与 `realloc`

- `malloc` 分配未初始化内存；
- `calloc` 分配并清零，适合计数数组或指针数组；
- `realloc` 调整已有内存大小，失败时原指针仍然有效；
- `free(NULL)` 是安全的。

安全使用 `realloc` 时先保存临时结果：

```c
int *expanded = realloc(result, newCapacity * sizeof(*result));
if (expanded == NULL)
{
    free(result);
    return NULL;
}
result = expanded;
```

## 验证清单

完成单题后运行：

```sh
./scripts/test-c <id>
./scripts/test-c --sanitize <id>
```

检查格式：

```sh
clang-format --dry-run --Werror problems/NNNN-slug/c/solution.c \
  problems/NNNN-slug/c/test.c
```

提交前再确认：

- `solution.c` 中没有 `main`、断言或调试输出；
- `test.c` 只包含官方 Examples；
- 比较函数没有使用可能溢出的整数相减；
- 哈希表的每个节点最终都被删除并释放；
- 返回长度和内存所有权符合题目签名；
- `.cache/` 和 `.build/` 没有进入 Git。
