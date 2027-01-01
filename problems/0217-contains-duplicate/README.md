# 0217. 存在重复元素

力扣中国站：[存在重复元素](https://leetcode.cn/problems/contains-duplicate/)

判断整数数组中是否至少有一个值出现两次。

## 官方 Examples

1. `[1,2,3,1]` → `true`
2. `[1,2,3,4]` → `false`
3. `[1,1,1,3,3,4,3,2,4,2]` → `true`

本地 `test.c` 只应覆盖以上 3 个官方 Examples；隐藏测试由力扣提交负责。

## C 实作要点

- 第一次使用标准库 `qsort`；
- 编写 `const void *` 形式的整数比较函数；
- 排序后扫描相邻元素；
- 明确这种写法会改变输入数组顺序。

## 基础用法

整数数组的排序调用：

```c
qsort(nums, (size_t)numsSize, sizeof(*nums), compareIntAscending);
```

四个参数依次是数组首地址、元素个数、单个元素大小和比较函数。比较函数用条件分支返回 `-1`、`0` 或 `1`，不要直接返回两个整数之差。

比较函数模板见[C 基础参考](../../docs/phase-1-c-foundations.md#3-qsort-排序整数数组)。

## C 版验证

```sh
./scripts/test-c 217
./scripts/test-c --sanitize 217
```

C 实作已完成。Git 记录：`5062a11`（2026-07-15）。2026-09-05 复核：`./scripts/test-c 217` 与 `./scripts/test-c --sanitize 217` 均为 `3/3 Examples passed`，正式源码通过 `LEETCODE_C_COMPAT_OK`。未记录力扣在线提交回执。

在仓库根目录运行 `./scripts/practice show lc:217` 查看本题的各语言入口。其他题目见[训练导航](../../TRAINING.md)。
