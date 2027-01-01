# 0001. 两数之和（Two Sum）

力扣中国站：[两数之和](https://leetcode.cn/problems/two-sum/)

给定整数数组和目标值，返回两个和为目标值的元素下标。题目保证恰好存在一个答案，并且同一元素不能重复使用。

## 官方 Examples

1. `nums = [2,7,11,15], target = 9` → `[0,1]`
2. `nums = [3,2,4], target = 6` → `[1,2]`
3. `nums = [3,3], target = 6` → `[0,1]`

本地 `test.c` 只覆盖以上 3 个官方 Examples；隐藏测试由力扣提交负责。

## C 实作要点

- 使用 `uthash` 建立“数值 → 下标”映射；
- 理解 `HASH_FIND_INT`、`HASH_ADD_INT` 和安全释放；
- 处理 `int *` 返回值与 `returnSize`；
- 覆盖成功、分配失败和无结果路径的内存释放。

## 基础用法

`uthash` 的整数映射节点由键、业务数据和哈希句柄组成：

```c
struct NumberIndex
{
    int number;
    int index;
    UT_hash_handle hh;
};
```

使用 `HASH_FIND_INT(table, &number, found)` 查找键，使用 `HASH_ADD_INT(table, number, entry)` 添加新节点。提前返回答案前，也需要遍历、删除并释放表内所有节点。

完整的 `uthash` 基础说明见[C 基础参考](../../docs/phase-1-c-foundations.md#6-uthash-整数键节点)。

## C 版验证

```sh
make test PROBLEM=1 IMPL=c
make sanitize PROBLEM=1 IMPL=c
```

C 实作已完成。2026-08-11 复核确认并在线提交 `Success`；本题未做独立重写，解答沿用仓库实现（`1e47902` 移除本机 `uthash.h` 引用）。2026-09-05 复核：`./scripts/test-c 1` 与 `./scripts/test-c --sanitize 1` 均为 `3/3 Examples passed`，正式源码通过 `LEETCODE_C_COMPAT_OK`。

在仓库根目录运行 `./scripts/practice show lc:1` 查看本题的各语言入口。其他题目见[训练导航](../../TRAINING.md)。
