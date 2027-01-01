# 1636. 按照频率将数组升序排序

力扣中国站：[按照频率将数组升序排序](https://leetcode.cn/problems/sort-array-by-increasing-frequency/)

先按元素出现频率升序排序；频率相同时，再按元素值降序排序。

## 官方 Examples

1. `[1,1,2,2,2,3]` → `[3,1,1,2,2,2]`
2. `[2,3,1,3,2]` → `[1,3,3,2,2]`
3. `[-1,1,-6,4,5,-6,1,4,1]` → `[5,-1,4,4,-6,-6,1,1,1]`

本地 `test.c` 只应覆盖以上 3 个官方 Examples；隐藏测试由力扣提交负责。

## C 实作要点

- 用 `uthash` 统计每个整数的出现频率；
- 用结构体把待排序值与频率绑定；
- 使用 `qsort` 实现两个排序键；
- 第一键频率升序，第二键数值降序；
- 返回新分配的一维数组并释放哈希表和临时排序对象。

## 基础用法

可以为排序阶段准备明确的数据结构：

```c
struct FrequencyItem
{
    int value;
    int frequency;
};
```

比较函数先比较 `frequency`；只有频率相等时才比较 `value`。两个方向不同，写条件分支时需要分别确认“小于”应返回 `-1` 还是 `1`。

双排序键和结构体排序见[C 基础参考](../../docs/phase-1-c-foundations.md#4-qsort-排序结构体数组)。

## C 版验证

```sh
./scripts/test-c 1636
./scripts/test-c --sanitize 1636
```

C 实作已完成。Git 记录：`d409280`（2026-08-11）。2026-08-28 复核：`./scripts/test-c 1636` 与 `./scripts/test-c --sanitize 1636` 均为 `3/3 Examples passed`，正式源码通过 `LEETCODE_C_COMPAT_OK`，并与 CLI 缓存 `EXACT_MATCH`（SHA-256：`10fbe4a5ec53b29f2f048eb45d12ff50bf5aaeb46181640a70388969cb980359`）；在线认证复核：`./scripts/leetcode auth-check 1636` 返回 735 字节题面。既有力扣提交（2026-08-11）回执为 `Success`（Runtime `0 ms`，提交前快照 `EXACT_MATCH: yes`）。

在仓库根目录运行 `./scripts/practice show lc:1636` 查看本题的各语言入口。其他题目见[训练导航](../../TRAINING.md)。
