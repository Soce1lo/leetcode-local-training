# 0056. 合并区间（Merge Intervals）

力扣中国站：[合并区间](https://leetcode.cn/problems/merge-intervals/)

对区间按起点排序，再合并所有重叠区间并返回互不重叠的结果。

## 官方 Examples

1. `[[1,3],[2,6],[8,10],[15,18]]` → `[[1,6],[8,10],[15,18]]`
2. `[[1,4],[4,5]]` → `[[1,5]]`

本地 `test.c` 只覆盖以上 2 个官方 Examples；隐藏测试由力扣提交负责。

## C 训练点

- 使用 `qsort` 排序二级指针数组；
- 编写不依赖整数相减的安全比较函数；
- 处理 `int **`、`returnSize` 和 `returnColumnSizes`；
- 分配、扩展和释放二维结果数组。

## 验证

```sh
make test PROBLEM=56
make sanitize PROBLEM=56
```

当前状态：2/2 Examples 通过，AddressSanitizer 与 UndefinedBehaviorSanitizer 通过。
