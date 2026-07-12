# 0001. 两数之和（Two Sum）

力扣中国站：[两数之和](https://leetcode.cn/problems/two-sum/)

给定整数数组和目标值，返回两个和为目标值的元素下标。题目保证恰好存在一个答案，并且同一元素不能重复使用。

## 官方 Examples

1. `nums = [2,7,11,15], target = 9` → `[0,1]`
2. `nums = [3,2,4], target = 6` → `[1,2]`
3. `nums = [3,3], target = 6` → `[0,1]`

本地 `test.c` 只覆盖以上 3 个官方 Examples；隐藏测试由力扣提交负责。

## C 训练点

- 使用 `uthash` 建立“数值 → 下标”映射；
- 理解 `HASH_FIND_INT`、`HASH_ADD_INT` 和安全释放；
- 处理 `int *` 返回值与 `returnSize`；
- 覆盖成功、分配失败和无结果路径的内存释放。

## 验证

```sh
make test PROBLEM=1
make sanitize PROBLEM=1
```

当前状态：3/3 Examples 通过，AddressSanitizer 与 UndefinedBehaviorSanitizer 通过。
