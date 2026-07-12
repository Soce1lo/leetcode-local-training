# 0350. 两个数组的交集 II

力扣中国站：[两个数组的交集 II](https://leetcode.cn/problems/intersection-of-two-arrays-ii/)

返回两个数组的交集，并让每个值出现两边共有次数中的较小值那么多次。

## 官方 Examples

1. `[1,2,2,1]` 与 `[2,2]` → `[2,2]`
2. `[4,9,5]` 与 `[9,4,9,8,4]` → `[4,9]`，顺序可以不同

本地 `test.c` 只应覆盖以上 2 个官方 Examples；隐藏测试由力扣提交负责。测试无序结果时不要依赖唯一排列。

## 本阶段训练点

- 从整数集合升级到“整数 → 出现次数”映射；
- 已有键递增 `count`，新键才分配节点；
- 命中交集后递减计数；
- 计数归零时练习 `HASH_DEL`；
- 处理哈希节点和返回数组两类内存所有权。

## 基础用法

计数节点把键和出现次数放在一起：

```c
struct CountEntry
{
    int number;
    int count;
    UT_hash_handle hh;
};
```

`HASH_DEL(table, entry)` 只会把节点移出哈希表；如果该节点不再使用，随后仍要 `free(entry)`。

安全删除与完整释放见[第一阶段复习计划](../../docs/phase-1-c-foundations.md#7-删除并释放整个-uthash-表)。

## 验证

完成 `solution.c` 和官方 Example 驱动后运行：

```sh
./scripts/test-c 350
./scripts/test-c --sanitize 350
```

当前状态：题面、C 模板和 2 个官方 Example 输入已拉取，等待练习。
