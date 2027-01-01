[104] Maximum Depth of Binary Tree is on the run...


Given the root of a binary tree, return its maximum depth.

A binary tree's maximum depth is the number of nodes along the longest path from the root node down to the farthest leaf node.


Example 1:

Input: root = [3,9,20,null,null,15,7]
Output: 3


Example 2:

Input: root = [1,null,2]
Output: 2



Constraints:


	The number of nodes in the tree is in the range [0, 10⁴].
	-100 <= Node.val <= 100

## C 模板与本地验证

- [力扣中国站](https://leetcode.cn/problems/maximum-depth-of-binary-tree/)
- 训练点：树节点指针、空树基例、递归返回值。
- C 本地测试覆盖 2 个官方样例。C 模板待实现。

```sh
./scripts/test-c 104
./scripts/test-c --sanitize 104
```

在仓库根目录运行 `./scripts/practice show lc:104` 查看本题的各语言入口。其他题目见[训练导航](../../TRAINING.md)。
