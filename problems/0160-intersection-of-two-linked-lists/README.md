# 0160. 相交链表

[力扣中国站题面](https://leetcode.cn/problems/intersection-of-two-linked-lists/)

从两条无环单链表中找出第一个共享节点，若两链不相交则返回 `NULL`。调用结束时，两条链表须保持原样。每条链长为 1 到 3 × 10⁴，节点值为 1 到 10⁵。进阶目标为 O(m + n) 时间、O(1) 额外空间。

## 官方样例（3 个）

| 样例 | 输入 | 预期结果 |
| --- | --- | --- |
| 1 | `intersectVal = 8`，`listA = [4,1,8,4,5]`，`listB = [5,6,1,8,4,5]`，`skipA = 2`，`skipB = 3` | `两链共享的节点，值为 8` |
| 2 | `intersectVal = 2`，`listA = [1,9,1,2,4]`，`listB = [3,2,4]`，`skipA = 3`，`skipB = 1` | `两链共享的节点，值为 2` |
| 3 | `intersectVal = 0`，`listA = [2,6,4]`，`listB = [1,5]`，`skipA = 3`，`skipB = 2` | `NULL` |

## C 模板与本地验证

练习比较节点地址与借用共享尾部。驱动按 `skipA`、`skipB` 构造共享节点，函数只接收两个头指针；验证时按地址检查返回节点。

C 模板 `c/solution.c` 待实现。`struct ListNode` 由力扣提供，本地定义在 `c/test.c`。在仓库根目录运行以下命令。

```sh
./scripts/test-c 160
./scripts/test-c --sanitize 160
```

在仓库根目录运行 `./scripts/practice show lc:160` 查看本题的各语言入口。其他题目见[训练导航](../../TRAINING.md)。
