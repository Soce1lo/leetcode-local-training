# 0349. 两个数组的交集

力扣中国站：[两个数组的交集](https://leetcode.cn/problems/intersection-of-two-arrays/)

返回两个整数数组共有的不同元素，结果顺序不限。

## 官方 Examples

1. `[1,2,2,1]` 与 `[2,2]` → `[2]`
2. `[4,9,5]` 与 `[9,4,9,8,4]` → `[9,4]`，`[4,9]` 也有效

本地 `test.c` 只应覆盖以上 2 个官方 Examples；隐藏测试由力扣提交负责。测试无序结果时不要依赖唯一排列。

## C 实作要点

- 用 `uthash` 建立整数集合；
- 添加前使用 `HASH_FIND_INT` 检查元素是否存在；
- 保证结果中的每个值只写入一次；
- 分配一维结果数组；
- 使用 `HASH_ITER`、`HASH_DEL` 和 `free` 清理所有节点。

## 基础用法

整数集合仍然使用结构体节点，只是除键以外不一定需要额外业务字段：

```c
struct NumberEntry
{
    int number;
    UT_hash_handle hh;
};
```

查找时传入键的地址：

```c
struct NumberEntry *found = NULL;
HASH_FIND_INT(table, &number, found);
```

`uthash` 的添加和释放模板见[C 基础参考](../../docs/phase-1-c-foundations.md#6-uthash-整数键节点)。

## C 版验证

```sh
./scripts/test-c 349
./scripts/test-c --sanitize 349
```

C 实作已完成。Git 记录：`fb98e82`（2026-07-26）。2026-09-05 复核：`./scripts/test-c 349` 与 `./scripts/test-c --sanitize 349` 均为 `2/2 Examples passed`，正式源码通过 `LEETCODE_C_COMPAT_OK`。未记录力扣在线提交回执。

在仓库根目录运行 `./scripts/practice show lc:349` 查看本题的各语言入口。其他题目见[训练导航](../../TRAINING.md)。
