# 0142. 环形链表 II

[力扣中国站题面](https://leetcode.cn/problems/linked-list-cycle-ii/)

返回单链表的入环节点，无环时返回 `NULL`，保持输入链表结构。链长为 0 到 10⁴，节点值为 −10⁵ 到 10⁵。进阶目标为 O(1) 额外空间。

## 官方样例（3 个）

| 样例 | 输入 | 预期结果 |
| --- | --- | --- |
| 1 | `head = [3,2,0,-4]`，`pos = 1` | `下标 1 的原节点` |
| 2 | `head = [1,2]`，`pos = 0` | `下标 0 的原节点` |
| 3 | `head = [1]`，`pos = -1` | `NULL` |

## C 模板与本地验证

练习判断节点身份、识别无环终止条件。样例中的 `pos` 是尾节点连接的下标，从 0 开始计数；−1 表示无环。驱动用它造链，函数只接收头指针。

C 模板 `c/solution.c` 待实现。`struct ListNode` 由力扣提供，本地定义在 `c/test.c`。在仓库根目录运行以下命令。

```sh
./scripts/test-c 142
./scripts/test-c --sanitize 142
```

在仓库根目录运行 `./scripts/practice show lc:142` 查看本题的各语言入口。其他题目见[训练导航](../../TRAINING.md)。
