# 0026. 删除有序数组中的重复项

力扣中国站：[删除有序数组中的重复项](https://leetcode.cn/problems/remove-duplicates-from-sorted-array/)

在有序数组中原地保留每个不同的值，并返回有效区间的新长度。

## 官方 Examples

1. `[1,1,2]` → 长度为 `2`，有效区间为 `[1,2]`
2. `[0,0,1,1,1,2,2,3,3,4]` → 长度为 `5`，有效区间为 `[0,1,2,3,4]`

本地 `test.c` 只应覆盖以上 2 个官方 Examples；隐藏测试由力扣提交负责。

## C 实作要点

- 使用 `int *nums` 和 `numsSize` 表示一维数组；
- 用两个下标分别表示“正在读取的位置”和“下一个写入位置”；
- 原地写入 `nums[writeIndex]`，不额外分配结果数组；
- 分清数组容量、输入长度和函数返回的有效长度。

## 基础用法

通过下标读取和原地写入数组：

```c
int value = nums[readIndex];
nums[writeIndex] = value;
```

`nums[i]` 等价于 `*(nums + i)`。只能访问 `[0, numsSize)`，返回值表示修改后数组前部有多少个元素有效。

更完整的数组与指针说明见[C 基础参考](../../docs/phase-1-c-foundations.md#1-一维数组与长度)。

## C 版验证

```sh
./scripts/test-c 26
./scripts/test-c --sanitize 26
```

C 实作已完成。Git 记录：`5062a11`（2026-07-15）。2026-09-05 复核：`./scripts/test-c 26` 与 `./scripts/test-c --sanitize 26` 均为 `2/2 Examples passed`，正式源码通过 `LEETCODE_C_COMPAT_OK`。未记录力扣在线提交回执。

在仓库根目录运行 `./scripts/practice show lc:26` 查看本题的各语言入口。其他题目见[训练导航](../../TRAINING.md)。
