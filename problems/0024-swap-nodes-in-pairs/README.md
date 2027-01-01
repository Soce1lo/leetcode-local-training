# 0024. 两两交换链表中的节点

[力扣中国站题面](https://leetcode.cn/problems/swap-nodes-in-pairs/)

把相邻节点两两交换，返回新的头指针。节点值须保持原样。链表长度为 0 到 100，节点值为 0 到 100。

## 官方样例（4 个）

| 样例 | 输入 | 预期结果 |
| --- | --- | --- |
| 1 | `head = [1,2,3,4]` | `[2,1,4,3]` |
| 2 | `head = []` | `[]` |
| 3 | `head = [1]` | `[1]` |
| 4 | `head = [1,2,3]` | `[2,1,3]` |

中文题面展示前 3 例。第 4 例同时见于中国站接口的官方样例输入和[力扣英文题面](https://leetcode.com/problems/swap-nodes-in-pairs/)。

## C 模板与本地验证

练习成对重连与奇数长度的尾节点。测试会核对节点地址、节点值和链尾。

C 模板 `c/solution.c` 待实现。`struct ListNode` 由力扣提供，本地定义在 `c/test.c`。在仓库根目录运行以下命令。

```sh
./scripts/test-c 24
./scripts/test-c --sanitize 24
```

在仓库根目录运行 `./scripts/practice show lc:24` 查看本题的各语言入口。其他题目见[训练导航](../../TRAINING.md)。
