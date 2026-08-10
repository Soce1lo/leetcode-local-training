# 第一阶段后五题：离线刷题入口

这 5 道题已经完整保存在仓库中。断网后不需要运行 `leetcode show`、在线测试或登录力扣；直接阅读题目 README，编辑对应的 `c/solution.c`，再运行本地官方 Example 测试。

## 训练队列

按第一阶段计划，先完成当前工作集，再进入后续两题。一次专注一道题即可，不需要同时展开 5 份解答。

| 顺序 | 题目 | 训练点 | 本地材料 | 当前状态 |
| --- | --- | --- | --- | --- |
| 1 | [0349. 两个数组的交集](problems/0349-intersection-of-two-arrays/README.md) | `uthash` 整数集合、去重、节点释放 | 题目摘要、函数签名、2 个官方 Examples、测试驱动 | 已完成，可复盘 |
| 2 | [0350. 两个数组的交集 II](problems/0350-intersection-of-two-arrays-ii/README.md) | `uthash` 计数表、计数递减、删除节点 | 题目摘要、空白函数、2 个官方 Examples、测试驱动 | 待实现 |
| 3 | [0001. 两数之和](problems/0001-two-sum/README.md) | `uthash` 值到下标映射、提前返回、清理路径 | 题目摘要、3 个官方 Examples、测试驱动 | 有初始参考实现，需独立重写 |
| 4 | [1636. 按照频率将数组升序排序](problems/1636-sort-array-by-increasing-frequency/README.md) | `uthash` 频率统计、结构体、双排序键 | 题目摘要、空白函数、3 个官方 Examples、测试驱动 | 待实现 |
| 5 | [0056. 合并区间](problems/0056-merge-intervals/README.md) | 指针数组 `qsort`、二维返回值、区间合并 | 题目摘要、2 个官方 Examples、测试驱动 | 有初始参考实现，需独立重写 |

`0349` 是刚完成的集合练习，适合作为 `0350` 的复盘起点。`0001` 和 `0056` 的仓库初始代码可以通过本地样例，但它们不是独立练习记录；刷题时应自己重新实现，不把现成代码当作完成。

## 每题怎么刷

1. 打开题目 README，确认训练点、官方 Examples 和输入输出要求。
2. 只编辑该题的 `c/solution.c`；不要把 `main`、断言或调试输出放进去。
3. 先运行普通测试，再运行 Sanitizer：

```sh
./scripts/test-c <题号>
./scripts/test-c --sanitize <题号>
```

例如练习 `0350`：

```sh
code problems/0350-intersection-of-two-arrays-ii/README.md
code problems/0350-intersection-of-two-arrays-ii/c/solution.c
./scripts/test-c 350
./scripts/test-c --sanitize 350
```

当前空白的 `0350` 和 `1636` 在实现前运行测试会失败，这是测试驱动已经就绪、解答尚未开始的正常状态。

## 离线验证边界

- 本地编译固定使用 C11、`-Wall -Wextra -Wpedantic`。
- `test.c` 只覆盖题面官方 Examples，不生成隐藏测试。
- Sanitizer 检查 AddressSanitizer 与 UndefinedBehaviorSanitizer。
- 本地测试通过不等于力扣 Accepted；恢复网络后再按需提交隐藏测试。
- `uthash.h` 由本机 Homebrew 安装提供，断网前可运行一次 `./scripts/doctor` 确认环境。
