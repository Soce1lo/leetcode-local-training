# 0102. 二叉树的层序遍历

来源：[力扣中国站](https://leetcode.cn/problems/binary-tree-level-order-traversal/)。2026-11-06 通过公开 GraphQL 获取；不代表账号认证成功。

## 官方题面

<p>给你二叉树的根节点 <code>root</code> ，返回其节点值的 <strong>层序遍历</strong> 。 （即逐层地，从左到右访问所有节点）。</p>

<p>&nbsp;</p>

<p><strong>示例 1：</strong></p>
<img alt="" src="https://assets.leetcode.com/uploads/2021/02/19/tree1.jpg" style="width: 277px; height: 302px;" />
<pre>
<strong>输入：</strong>root = [3,9,20,null,null,15,7]
<strong>输出：</strong>[[3],[9,20],[15,7]]
</pre>

<p><strong>示例 2：</strong></p>

<pre>
<strong>输入：</strong>root = [1]
<strong>输出：</strong>[[1]]
</pre>

<p><strong>示例 3：</strong></p>

<pre>
<strong>输入：</strong>root = []
<strong>输出：</strong>[]
</pre>

<p>&nbsp;</p>

<p><strong>提示：</strong></p>

<ul>
	<li>树中节点数目在范围 <code>[0, 2000]</code> 内</li>
	<li><code>-1000 &lt;= Node.val &lt;= 1000</code></li>
</ul>


## C 模板与本地验证

- 训练点：树节点指针、队列、动态二维结果和每行列数。
- 官方 Example 数量：3；`test.c` 只覆盖这些样例。
- C 模板 `solution.c` 保留官方接口，函数体为 TODO 占位。C 样例测试预期失败。
- 节点定义由平台提供，本地由 `test.c` 提供；正式源码不重复定义。

```sh
./scripts/test-c 102
./scripts/test-c --sanitize 102
./scripts/check-final-newline
```

在仓库根目录运行 `./scripts/practice show lc:102` 查看本题的各语言入口。其他题目见[训练导航](../../TRAINING.md)。
