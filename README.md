# 编程训练

[按能力点选题](TRAINING.md) · [按算法和设计模式找题](TRAINING.md#按算法和设计方法查找) · [离线练习](OFFLINE-PRACTICE.md) · [设计模式九题](external-problems/kamacoder/course-0014-design-patterns/FOCUS-PRACTICE.md)

先确定这次要练什么，再选题和实现方式。一道题只有一个目录，共用题面、来源和官方样例。可以只做一种实现，也可以在同题下增加其他实现，比较它们的约束与取舍。

## 从一道题开始

**练习隔离对象创建的变化**，可以从卡码网的[积木工厂](external-problems/kamacoder/course-0014-design-patterns/0002-factory-method-block-factory/README.md)开始。新增一种积木时，直接创建和工厂方法各要修改哪些地方？订单处理逻辑能否保持不变？

在仓库根目录运行以下命令。查询只读本地文件，需要 Python 3.9 或更高版本。

```sh
./scripts/practice list --skill 对象创建
./scripts/practice list --algorithm 工厂方法
./scripts/practice show kama:1076
```

`show` 会列出题面、样例、已有源码入口和复盘问题。`kama:1076` 是卡码网原站编号，课程第 2 题的目录仍以 `0002-` 开头。`lc:1` 是力扣第 1 题，纯数字也按力扣题号处理。

例如，本次选用现有的 C++ 模板。先编译，再独立完成实现，最后执行样例。

```sh
./scripts/practice build kama:1076 --lang cpp
# 在题目目录的 cpp/main.cpp 中完成练习后再运行
./scripts/practice test kama:1076 --lang cpp
./scripts/practice test kama:1076 --lang cpp --sanitize
```

模板编译成功只说明工具链可用。样例是否通过取决于实际输出。在线判题结果由原平台提供。

## 同一题的多种实现

例如，练习索引与查找时，可以复用[两数之和](problems/0001-two-sum/README.md)的题目资料。

```sh
./scripts/practice show lc:1
./scripts/practice test lc:1 --lang c
# 希望尝试另一种实现时才添加
./scripts/practice add lc:1 --lang cpp
./scripts/practice add lc:1 --lang rust
```

`add` 只补缺少的文件，保留已有源码、题面、测试和样例。空骨架不包含答案，未补完的测试驱动会失败。按原题函数签名编写解答，在本地驱动中只验证官方 Examples。需要上游提供的原始函数模板时，先参照[拉题流程](docs/cli.md)导入，再用 `add` 补测试驱动。

| 实现 | 力扣函数与本地驱动 | 外部标准输入输出程序 | 工具 |
| --- | --- | --- | --- |
| `c` | `c/solution.c`、`c/test.c` | `c/main.c` | Clang C11，力扣脚本依赖 Homebrew 和 uthash |
| `cpp` | `cpp/solution.cpp`、`cpp/test.cpp` | `cpp/main.cpp` | Clang++ C++17 |
| `rust` | `rust/solution.rs`、`rust/test.rs` | `rust/main.rs` | rustc，Edition 2021 |

- 力扣共用 `README.md` 和 `examples.txt`。不同签名需要各自的调用代码与断言。C/C++ 驱动引用同目录的解答，Rust 驱动使用 `mod solution;` 和 `#[test]`。
- 外部题共用 `metadata.json` 和 `samples/NN.in`、`samples/NN.out`，按标准输入运行，并逐字节核对输出。
- `build` 和 `test` 可以接收文件路径。传入 `cpp/main.cpp` 等具体路径时自动选实现。题号对应多个实现时需指定 `--lang`。`--sanitize` 用于 C 和 C++，同时启用 ASan 与 UBSan。
- 编译器可通过 `CC`、`CXX` 或 `RUSTC` 指定。构建产物仅存放在各实现的 `.build/` 中。

## 维护训练题库

[config/training.json](config/training.json) 只保存能力点、方法和验收问题。题面、代码和历史验证留在原题目录。选题不产生额外的任务或完成状态。

1. 新增力扣题可用 `./scripts/leetcode show 题号 --lang cpp` 等兼容命令，或按[目录约定](docs/architecture.md)离线准备题面和官方样例。外部题见[外部输入题目工作流](docs/external-problems.md)。
2. 在配置中按来源和原站题号添加一条记录。`skills` 首项用于主分组，其余能力也参与查询。`algorithms` 可填多种方法，`question` 写下做完应能回答的具体问题。
3. 运行 `./scripts/practice index` 生成 [TRAINING.md](TRAINING.md)，再用 `./scripts/practice check` 检查分类覆盖、题号冲突、样例配对及索引同步。给已有题增加实现无需改分类。

```json
{
  "kama:1076": {
    "skills": ["对象创建", "接口协作"],
    "algorithms": ["工厂方法模式"],
    "question": "积木工厂新增一种积木时，哪些创建逻辑需要扩展，哪些订单处理逻辑可以继续复用？"
  }
}
```

## 编辑器与快捷命令

VS Code 打开对应实现的源文件，选择“编程训练”任务即可查看题目、编译、运行样例。力扣的三个调试配置使用 CodeLLDB，请选择与当前文件相符的配置。

```sh
make show PROBLEM=kama:1076
make build PROBLEM=kama:1076 IMPL=cpp
make test PROBLEM=1 IMPL=c
make sanitize PROBLEM=56 IMPL=c
make check
make test-practice
```

既有 `scripts/build-c`、`scripts/test-c` 和外部题的 `build-external-c`、`test-external-c` 仍可直接使用。

## 在线操作与边界

训练索引、练习骨架和本地测试都不需要账号。联网拉题与提交使用单独的 [LeetCode 兼容层](docs/cli.md)。上游 CLI、认证和配置详见[常见问题](docs/troubleshooting.md)。静态检查用 `./scripts/doctor`，它检查原有 C 和 CLI 环境。

**在线提交仅支持原有 C 链路。** 一道题有多个实现时，必须明确传入该题的 `c/solution.c`。提交前仍执行平台兼容检查、普通与 Sanitizer 测试、快照及缓存一致性检查。外部题不进入力扣 CLI 或缓存。真实提交和推送需要明确授权。

## 参考资料

- [仓库架构与扩展](docs/architecture.md) · [本地 C 实现和验证](docs/c-workflow.md) · [历史 C 基础题单与技术速查](docs/phase-1-c-foundations.md)
- [外部输入题目](external-problems/README.md) · [设计模式课程 23 题](external-problems/kamacoder/course-0014-design-patterns/README.md)
- [Agent 协作规则](AGENTS.md) · [CLI 与平台操作](docs/cli.md)

## Codex 与 OpenCode

两端从仓库启动后读取 `AGENTS.md`，共用仓库级 `.agents/skills/leetcode-local-training-workflow` 链接。Skill 的唯一源码在 `~/Documents/Project/codex-personal-skills/skills/leetcode-local-training-workflow/`，安装范围由该仓库 `inventory.json` 维护，本仓库不再分发另一份 `.opencode/skills` 副本。

首次使用或换设备时，在个人 Skill 仓库运行 `scripts/install.sh` 预览，获授权后运行 `scripts/install.sh --apply`；Windows 使用同仓库的 `scripts/install.ps1` / `-Apply`，通过 `deployment.local.json` 覆写仓库位置。源码与安装入口详见个人 Skill 仓库 README。

本机链接不纳入 Git。可在工作区中核对两个工具读取的 Skill 来源。

```sh
codex debug prompt-input
opencode debug skill --pure
```

Skill 汇总训练边界、CLI 分层、官方 Example、验证与授权流程；`AGENTS.md` 定义本仓库的当前约束。
