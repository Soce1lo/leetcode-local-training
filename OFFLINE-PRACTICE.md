# 离线练习入口

从[训练索引](TRAINING.md)按能力和算法找题。每题共用一份材料，按这次要验证的问题选择实现。

目前优先练习[工厂方法：积木工厂](external-problems/kamacoder/course-0014-design-patterns/FOCUS-PRACTICE.md#当前先看)。历史 C 基础题可以按需复盘，题目材料见[历史 C 基础训练与速查](docs/phase-1-c-foundations.md)。

## 按能力点和算法选题

在仓库根目录查询和查看本地题目：

```sh
./scripts/practice list
./scripts/practice list --skill 对象创建
./scripts/practice list --algorithm 哈希表
./scripts/practice show kama:1076
./scripts/practice show lc:1
```

`lc:1` 使用力扣题号，`kama:1076` 使用卡码网原站题号。打开题目 README 确认题意、接口与官方样例。选择语言后按题目协议编写。如果该语言还没有练习文件，可以显式运行 `./scripts/practice add <题目标识> --lang <语言>` 创建空练习骨架。

## 每题怎么刷

以「积木工厂」为例，可以在题目目录的 `cpp/main.cpp` 中完成标准输入和输出程序，再运行以下命令。

```sh
./scripts/practice build kama:1076 --lang cpp
./scripts/practice test kama:1076 --lang cpp
./scripts/practice test kama:1076 --lang cpp --sanitize
```

用 C 或 Rust 实现同题时分别选择 `--lang c` 或 `--lang rust`，共用 `samples/`。力扣题按题目约定编写函数和本地测试文件，例如 C 的 `c/solution.c` 和 `c/test.c`。C 的 `solution.c` 只放提交所需的函数。

## 离线验证边界

- 本地测试使用仓库中的页面样例，平台另有隐藏测试。
- C 使用 C11、`-Wall -Wextra -Wpedantic`，C++ 使用 C++17，Rust 需要本机的 `rustc`。
- C 和 C++ 的 `--sanitize` 同时启用 AddressSanitizer 与 UndefinedBehaviorSanitizer。
- 外部题使用仓库本地工具和样例。力扣题的本地构建与样例测试无需登录。
- 使用 `uthash` 的 C 题依赖本机的 `uthash.h`，可在断网前用 `./scripts/doctor` 检查本地环境。

## 历史 C 基础轮次的离线记录

| 题目 | 训练点 | 历史记录 |
| --- | --- | --- |
| [0349. 两个数组的交集](problems/0349-intersection-of-two-arrays/README.md) | `uthash` 整数集合、去重、节点释放 | 已完成，有 2 个官方样例 |
| [0350. 两个数组的交集 II](problems/0350-intersection-of-two-arrays-ii/README.md) | `uthash` 计数表、计数递减、删除节点 | 已完成，含 2026-08-10 力扣 Success 回执，有 2 个官方样例 |
| [0001. 两数之和](problems/0001-two-sum/README.md) | `uthash` 值到下标映射、提前返回、清理路径 | 2026-08-11 复核确认为完成，含力扣 Success 回执，沿用原实现，有 3 个官方样例 |
| [1636. 按照频率将数组升序排序](problems/1636-sort-array-by-increasing-frequency/README.md) | `uthash` 频率统计、结构体、双排序键 | 已完成，含 2026-08-11 力扣 Success 回执，有 3 个官方样例 |
| [0056. 合并区间](problems/0056-merge-intervals/README.md) | 指针数组 `qsort`、二维返回值、区间合并 | 2026-11-08 已独立完成，含力扣 Success 回执。本地驱动覆盖当时的 2 个样例，现有输入文件有 3 组 |
