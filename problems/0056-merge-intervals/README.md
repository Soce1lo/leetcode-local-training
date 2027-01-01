# 0056. 合并区间（Merge Intervals）

力扣中国站：[合并区间](https://leetcode.cn/problems/merge-intervals/)

对区间按起点排序，再合并所有重叠区间并返回互不重叠的结果。

## 官方 Examples

1. `[[1,3],[2,6],[8,10],[15,18]]` → `[[1,6],[8,10],[15,18]]`
2. `[[1,4],[4,5]]` → `[[1,5]]`

本地 `test.c` 只覆盖以上 2 个官方 Examples；隐藏测试由力扣提交负责。

## C 实作要点

- 使用 `qsort` 排序二级指针数组；
- 编写不依赖整数相减的安全比较函数；
- 处理 `int **`、`returnSize` 和 `returnColumnSizes`；
- 分配、扩展和释放二维结果数组。

## 基础用法

`intervals` 是指针数组；`qsort` 传给比较函数的参数指向数组元素，因此需要多解引用一层：

```c
const int *interval = *(const int *const *)element;
```

返回结果时，行指针数组、每一行和 `returnColumnSizes` 分别拥有独立内存。任何中途失败路径都需要释放此前已经成功分配的部分。

指针数组排序和二维返回值说明见[C 基础参考](../../docs/phase-1-c-foundations.md#5-qsort-排序指针数组)。

## C 版验证

```sh
make test PROBLEM=56 IMPL=c
make sanitize PROBLEM=56 IMPL=c
```

C 实作已独立完成。2026-11-08，普通测试和 Sanitizer 均通过 2/2 个本地官方样例，力扣返回 `Success`（7 ms，18.4 MB），提交前源码与缓存逐字节一致。重新拉题后 `examples.txt` 包含 3 个官方样例输入，本地 `test.c` 当前覆盖前 2 个。

在仓库根目录运行 `./scripts/practice show lc:56` 查看本题的各语言入口。其他题目见[训练导航](../../TRAINING.md)。
