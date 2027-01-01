# 0206. 反转链表

来源：[力扣中国站](https://leetcode.cn/problems/reverse-linked-list/)。2026-11-06 通过公开 GraphQL 获取；不代表账号认证成功。

## 官方题面

给你单链表的头节点 <code>head</code> ，请你反转链表，并返回反转后的链表。
<div class="original__bRMd">
<div>
<p> </p>

<p><strong>示例 1：</strong></p>
<img alt="" src="https://assets.leetcode.com/uploads/2021/02/19/rev1ex1.jpg" style="width: 542px; height: 222px;" />
<pre>
<strong>输入：</strong>head = [1,2,3,4,5]
<strong>输出：</strong>[5,4,3,2,1]
</pre>

<p><strong>示例 2：</strong></p>
<img alt="" src="https://assets.leetcode.com/uploads/2021/02/19/rev1ex2.jpg" style="width: 182px; height: 222px;" />
<pre>
<strong>输入：</strong>head = [1,2]
<strong>输出：</strong>[2,1]
</pre>

<p><strong>示例 3：</strong></p>

<pre>
<strong>输入：</strong>head = []
<strong>输出：</strong>[]
</pre>

<p> </p>

<p><strong>提示：</strong></p>

<ul>
	<li>链表中节点的数目范围是 <code>[0, 5000]</code></li>
	<li><code>-5000 <= Node.val <= 5000</code></li>
</ul>

<p> </p>

<p><strong>进阶：</strong>链表可以选用迭代或递归方式完成反转。你能否用两种方法解决这道题？</p>
</div>
</div>


## C 模板与本地验证

- 训练点：结构体指针、原地修改 next、空指针与节点所有权。
- 官方 Example 数量：3；`test.c` 只覆盖这些样例。
- C 模板 `solution.c` 保留官方接口，函数体为 TODO 占位。C 样例测试预期失败。
- 节点定义由平台提供，本地由 `test.c` 提供；正式源码不重复定义。

```sh
./scripts/test-c 206
./scripts/test-c --sanitize 206
./scripts/check-final-newline
```

在仓库根目录运行 `./scripts/practice show lc:206` 查看本题的各语言入口。其他题目见[训练导航](../../TRAINING.md)。
