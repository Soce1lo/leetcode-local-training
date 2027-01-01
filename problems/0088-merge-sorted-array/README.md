# 0088. 合并两个有序数组

力扣中国站：[合并两个有序数组](https://leetcode.cn/problems/merge-sorted-array/)

把两个非递减数组合并到 `nums1` 已预留的空间中，不返回新的数组。

## 官方 Examples

1. `nums1 = [1,2,3,0,0,0], m = 3, nums2 = [2,5,6], n = 3` → `[1,2,2,3,5,6]`
2. `nums1 = [1], m = 1, nums2 = [], n = 0` → `[1]`
3. `nums1 = [0], m = 0, nums2 = [1], n = 1` → `[1]`

本地 `test.c` 只应覆盖以上 3 个官方 Examples；隐藏测试由力扣提交负责。

## C 实作要点

- 同时管理两个数组及其有效长度；
- 区分 `nums1Size` 与 `m`：前者是容量，后者是已有有效元素数；
- 从数组尾部写入，避免覆盖 `nums1` 中尚未读取的数据；
- 正确处理任意一个输入有效区间为空的情况。

## 基础用法

三个下标可以分别指向两个输入的末尾和目标写入位置：

```c
int leftIndex = m - 1;
int rightIndex = n - 1;
int writeIndex = m + n - 1;
```

下标可能递减到 `-1`，因此这里使用有符号 `int`。写入前始终检查对应的读取下标仍然有效。

更完整的数组与边界说明见[C 基础参考](../../docs/phase-1-c-foundations.md#1-一维数组与长度)。

## C 版验证

```sh
./scripts/test-c 88
./scripts/test-c --sanitize 88
```

C 实作已完成。Git 记录：`5062a11`（2026-07-15）。2026-09-05 复核：`./scripts/test-c 88` 与 `./scripts/test-c --sanitize 88` 均为 `3/3 Examples passed`，正式源码通过 `LEETCODE_C_COMPAT_OK`。未记录力扣在线提交回执。

在仓库根目录运行 `./scripts/practice show lc:88` 查看本题的各语言入口。其他题目见[训练导航](../../TRAINING.md)。
