# 1365. 有多少小于当前数字的数字

力扣中国站：[有多少小于当前数字的数字](https://leetcode.cn/problems/how-many-numbers-are-smaller-than-the-current-number/)

为每个输入元素计算数组中严格小于它的元素数量，并按原顺序返回结果。

## 官方 Examples

1. `[8,1,2,2,3]` → `[4,0,1,1,3]`
2. `[6,5,4,8]` → `[2,1,0,3]`
3. `[7,7,7,7]` → `[0,0,0,0]`

本地 `test.c` 只应覆盖以上 3 个官方 Examples；隐藏测试由力扣提交负责。

## C 实作要点

- 定义包含数值与原始下标的结构体；
- 使用 `qsort` 排序结构体数组；
- 排序后仍能把结果写回原始下标；
- 正确处理连续的重复值；
- 分配并返回一维结果数组。

## 基础用法

用结构体把排序值和原始位置绑定：

```c
struct Item
{
    int value;
    int originalIndex;
};
```

排序结构体数组时，元素大小应写为 `sizeof(*items)`。比较函数先把 `const void *` 转成 `const struct Item *`，再访问 `value` 字段。

结构体和排序模板见[C 基础参考](../../docs/phase-1-c-foundations.md#4-qsort-排序结构体数组)。

## C 版验证

```sh
./scripts/test-c 1365
./scripts/test-c --sanitize 1365
```

C 实作已完成。Git 记录：`5062a11`（2026-07-15）。2026-09-05 复核：`./scripts/test-c 1365` 与 `./scripts/test-c --sanitize 1365` 均为 `3/3 Examples passed`，正式源码通过 `LEETCODE_C_COMPAT_OK`。未记录力扣在线提交回执。

在仓库根目录运行 `./scripts/practice show lc:1365` 查看本题的各语言入口。其他题目见[训练导航](../../TRAINING.md)。
