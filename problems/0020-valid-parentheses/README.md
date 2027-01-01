[20] Valid Parentheses is on the run...


Given a string s containing just the characters '(', ')', '{', '}', '[' and ']', determine if the input string is valid.

An input string is valid if:


	Open brackets must be closed by the same type of brackets.
	Open brackets must be closed in the correct order.
	Every close bracket has a corresponding open bracket of the same type.



Example 1:


Input: s = "()"

Output: true


Example 2:


Input: s = "()[]{}"

Output: true


Example 3:


Input: s = "(]"

Output: false


Example 4:


Input: s = "([])"

Output: true


Example 5:


Input: s = "([)]"

Output: false



Constraints:


	1 <= s.length <= 10⁴
	s consists of parentheses only '()[]{}'.

## C 模板与本地验证

- [力扣中国站](https://leetcode.cn/problems/valid-parentheses/)
- 训练点：NUL 终止字符串、数组栈、空栈检查。
- C 本地测试覆盖 5 个官方样例。C 模板待实现。

```sh
./scripts/test-c 20
./scripts/test-c --sanitize 20
```

在仓库根目录运行 `./scripts/practice show lc:20` 查看本题的各语言入口。其他题目见[训练导航](../../TRAINING.md)。
