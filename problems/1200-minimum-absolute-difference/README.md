# 1200. 最小绝对差

力扣中国站：[最小绝对差](https://leetcode.cn/problems/minimum-absolute-difference/)

返回具有全局最小绝对差的所有数对，每个数对和结果整体均按升序排列。

## 官方 Examples

1. `[4,2,1,3]` → `[[1,2],[2,3],[3,4]]`
2. `[1,3,6,10,15]` → `[[1,3]]`
3. `[3,8,-10,23,19,-4,-14,27]` → `[[-14,-10],[19,23],[23,27]]`

本地 `test.c` 只应覆盖以上 3 个官方 Examples；隐藏测试由力扣提交负责。

## C 实作要点

- 使用 `qsort` 排序整数数组；
- 理解排序后最小差值只可能出现在相邻元素之间；
- 分配 `int **` 行指针数组和每一行的两个整数；
- 设置 `returnSize` 与 `returnColumnSizes`；
- 分配失败时释放此前已分配的所有行。

## 基础用法

二维结果通常分为三层内存：

```c
int **result = malloc((size_t)capacity * sizeof(*result));
int *columnSizes = malloc((size_t)capacity * sizeof(*columnSizes));
result[row] = malloc(2U * sizeof(*result[row]));
```

成功后把 `columnSizes` 写入 `*returnColumnSizes`。失败时要依次释放已分配的行、`result` 和 `columnSizes`。

二维返回值说明见[C 基础参考](../../docs/phase-1-c-foundations.md#9-动态二维结果)。

## C 版验证

```sh
./scripts/test-c 1200
./scripts/test-c --sanitize 1200
```

C 实作已完成。Git 记录：`5062a11`（2026-07-15）。2026-09-05 复核：`./scripts/test-c 1200` 与 `./scripts/test-c --sanitize 1200` 均为 `3/3 Examples passed`，正式源码通过 `LEETCODE_C_COMPAT_OK`。未记录力扣在线提交回执。

在仓库根目录运行 `./scripts/practice show lc:1200` 查看本题的各语言入口。其他题目见[训练导航](../../TRAINING.md)。
