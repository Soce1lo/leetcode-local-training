# 0203. 移除链表元素

[力扣中国站题面](https://leetcode.cn/problems/remove-linked-list-elements/)

删除链表中值等于 `val` 的所有节点，返回剩余链表的头指针。链表可为空，最多有 10⁴ 个节点，节点值为 1 到 50，`val` 为 0 到 50。

## 官方样例（3 个）

| 样例 | 输入 | 预期结果 |
| --- | --- | --- |
| 1 | `head = [1,2,6,3,4,5,6]`，`val = 6` | `[1,2,3,4,5]` |
| 2 | `head = []`，`val = 1` | `[]` |
| 3 | `head = [7,7,7,7]`，`val = 7` | `[]` |

## C 模板与本地验证

练习删除表头、连续删除和节点的释放。本地测试逐个分配节点，约定解答释放摘下的节点，驱动验证并释放返回链。

C 模板 `c/solution.c` 待实现。`struct ListNode` 由力扣提供，本地定义在 `c/test.c`。在仓库根目录运行以下命令。

```sh
./scripts/test-c 203
./scripts/test-c --sanitize 203
```

在仓库根目录运行 `./scripts/practice show lc:203` 查看本题的各语言入口。其他题目见[训练导航](../../TRAINING.md)。
