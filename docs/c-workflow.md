# C 训练工作流

## 每道题的文件合同

```text
problems/NNNN-slug/
├── README.md
├── examples.txt
└── c/
    ├── solution.c
    └── test.c
```

### `solution.c`

- 保持 LeetCode C 模板的函数签名；
- 不包含 `main`；
- 不包含本地断言、交互输入或调试输出；
- 可以直接由兼容层同步并提交；
- 返回数组、二维数组和长度字段遵循题目要求的内存所有权。

### `test.c`

- 包含 `solution.c`；
- 提供本地 `main`；
- 只实现题面中的官方 Examples；
- 对返回值、长度和关键内容使用显式断言；
- 释放测试驱动和解答分配的内存。

### `examples.txt`

由 CLI 保存的官方 Example 原始输入，便于对照题面。它不是本地测试框架，也不会自动转成 C 调用。

## 编译与运行

脚本接受数字题号、目录、slug 或题内文件：

```sh
./scripts/build-c 1
./scripts/test-c 0001
./scripts/test-c two-sum
./scripts/test-c problems/0001-two-sum/c/solution.c
```

普通编译参数：

```text
-std=c11 -Wall -Wextra -Wpedantic -g -O0
```

Sanitizer：

```sh
./scripts/test-c --sanitize 1
```

额外启用：

```text
-fsanitize=address,undefined -fno-omit-frame-pointer
```

二进制写入 `problems/<problem>/c/.build/test-c`，不会进入 Git。

## qsort 训练约定

- 比较函数参数使用 `const void *`；
- 根据元素实际类型正确解引用；
- 避免使用 `left - right` 比较可能溢出的整数；
- 明确 `qsort` 会原地改变元素顺序；
- 二级指针数组排序时，比较对象通常是指针元素本身。

示例见 `problems/0056-merge-intervals/c/solution.c`。

## uthash 训练约定

本地头文件由 Homebrew 提供：

```sh
brew install uthash
brew --prefix uthash
```

代码使用：

```c
#include "uthash.h"
```

训练时需要关注：

- `UT_hash_handle` 字段；
- key 字段和 `HASH_FIND_*` / `HASH_ADD_*` 的匹配；
- 删除时使用安全迭代；
- 正常返回、分配失败和提前返回都要释放表节点。

示例见 `problems/0001-two-sum/c/solution.c`。

## 新增一道题

```sh
leetcode show 56
code problems/0056-merge-intervals/c/solution.c
```

然后：

1. 根据官方 Examples 编写 `c/test.c`；
2. 更新题目 README 的 CN 链接、训练点和 Example；
3. 运行普通测试；
4. 运行 Sanitizer；
5. 需要完整隐藏测试时再提交力扣。

## 本地验证边界

本地测试的目的只是缩短“编辑—编译—调试”循环。它不会：

- 模拟隐藏测试；
- 自动推导边界用例；
- 判断时间或空间复杂度是否满足全部数据；
- 代替力扣最终判题。
