# C 实现与样例验证

题目和能力点见[编程训练题库](../TRAINING.md)。本页只说明选择 C 实现时使用的接口、工具与验证。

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
- 只引用 C 标准头文件，不引用 Homebrew 或仓库本地头文件；
- 可以直接由兼容层同步并提交；
- 返回数组、二维数组和长度字段遵循题目要求的内存所有权。

### `test.c`

- 包含 `solution.c`；
- 提供本地 `main`；
- 只实现题面中的官方 Examples；
- 对返回值、长度和关键内容使用显式断言；
- 释放测试驱动和解答分配的内存。
- 需要 `uthash` 时由 `test.c` 包含 `<uthash.h>`，模拟 LeetCode 评测环境提供的能力。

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

`.clangd` 会预加载该头文件，使不显式包含 `uthash.h` 的正式 `solution.c` 在编辑器中仍能获得正确诊断和补全。

正式解答直接使用 `uthash` 类型和宏，不在 `solution.c` 中引用本机头文件；本地驱动在包含解答前加载头文件：

```c
#include <uthash.h>
#include "solution.c"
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
2. 核对题目 README 的 CN 链接和 Example，为新题补充 [训练配置](../config/training.json)，再运行 `./scripts/practice index`；
3. 运行普通测试；
4. 运行 Sanitizer；
5. 运行 `./scripts/check-final-newline`，确保 C 源文件以换行结束；
6. 需要完整隐藏测试时再提交力扣。

## 编辑器与文件结尾

工作区的 `.editorconfig` 和 `.vscode/settings.json` 会在保存时使用 LF，并自动补齐文件末尾换行。不要依赖编辑器提示：`./scripts/check-final-newline` 会扫描C、C++、Rust 源文件及头文件（包括尚未 Git 跟踪的练习文件）；发现任一文件缺少末尾换行时会返回非零。`./scripts/doctor` 也会执行同一检查。

## 全局 VS Code 算法片段

片段源文件位于 `config/vscode/c.json`。运行一次以下命令，会把它安装到 VS Code 的用户 C 片段目录，因此无论打开哪个工作区，只要当前文件语言是 C，都可输入前缀并按 Tab 展开：

```sh
make install-vscode-snippets
```

安装后若已打开 VS Code，执行 `Developer: Reload Window` 使片段立即刷新。重复安装时，脚本会先备份内容不同的全局 `c.json`。

| 前缀 | 用途 |
| --- | --- |
| `cincludealgo` | 常用算法题头文件 |
| `cqsortasc`、`cqsortdesc`、`cqsortcall` | 安全整数比较器与 `qsort` 调用 |
| `cqsortstruct`、`cqsortrows` | 结构体双关键字与 `int **` 行排序 |
| `clowerbound`、`cupperbound` | 有序数组边界二分 |
| `cprefixsum`、`csaferealloc` | 前缀和与安全扩容 |
| `cuhentry`、`cuhfind`、`cuhadd`、`cuhfree` | `uthash` 整数键节点、查找、添加和释放 |

这些是通用算法片段，不包含 LeetCode 函数签名或 `test.c` 骨架。uthash 片段需要本地 `test.c` 提供 `<uthash.h>`，同时处理分配失败并遵守题目的内存所有权约定。

## 本地验证边界

本地测试的目的只是缩短“编辑—编译—调试”循环。它不会：

- 模拟隐藏测试；
- 自动推导边界用例；
- 判断时间或空间复杂度是否满足全部数据；
- 代替力扣最终判题。

一次普通测试、Sanitizer、格式和末尾换行的结果可在审查、总结或 Git 提交时复用，但必须能对应到同一最终 `solution.c`、`test.c`、编译选项和依赖快照。任一项变化后，只重跑受影响的检查；真实提交仍由 `scripts/leetcode submit` 的冻结快照和平台回执判定。
