# 0350. 两个数组的交集 II

力扣中国站：[两个数组的交集 II](https://leetcode.cn/problems/intersection-of-two-arrays-ii/)

返回两个数组的交集，并让每个值出现两边共有次数中的较小值那么多次。

## 官方 Examples

1. `[1,2,2,1]` 与 `[2,2]` → `[2,2]`
2. `[4,9,5]` 与 `[9,4,9,8,4]` → `[4,9]`，顺序可以不同

本地 `test.c` 只应覆盖以上 2 个官方 Examples；隐藏测试由力扣提交负责。测试无序结果时不要依赖唯一排列。

## C 实作要点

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

安全删除与完整释放见[C 基础参考](../../docs/phase-1-c-foundations.md#7-删除并释放整个-uthash-表)。

## C 版验证

```sh
./scripts/test-c 350
./scripts/test-c --sanitize 350
```

C 实作已完成。Git 记录：`1e47902`（2026-08-10）。2026-08-28 复核：`./scripts/test-c 350` 与 `./scripts/test-c --sanitize 350` 均为 `2/2 Examples passed`，正式源码通过 `LEETCODE_C_COMPAT_OK`，并与 CLI 缓存 `EXACT_MATCH`（SHA-256：`0dbe37618460d53a6d707367789218f2e8b89d93f67567267beafcd675a07b90`）；在线认证复核：`./scripts/leetcode auth-check 350` 返回 858 字节题面。既有力扣提交（2026-08-10）回执为 `Success`（Runtime `3 ms`，Memory `11.2 MB`）。

在仓库根目录运行 `./scripts/practice show lc:350` 查看本题的各语言入口。其他题目见[训练导航](../../TRAINING.md)。
