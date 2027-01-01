# AGENTS.md

## 通用沟通

- 始终使用简体中文与用户沟通。
- 先给结论和真实验证结果，再说明实现细节。
- 不得把“命令看起来成功”当成验收；需要报告实际退出状态、测试数量或远端结果。

## Agent Skill

- Codex 与 OpenCode 共用 `.agents/skills/leetcode-local-training-workflow/SKILL.md`，链接到 canonical 个人 Skill 仓库，不维护项目副本。
- 拉题、审查、实现、样例验证、提交、复盘、训练片段或 CLI 诊断时，按需读取共享 Skill 和手册对应小节。缺失时按仓库合同继续可确定的工作。
- 仅在排查 Skill 发现或准备获授权的部署时，按个人 Skill 仓库说明诊断和预览。安装须获授权，不复制旧副本。

## 仓库目标

本仓库是个人编程训练环境，包含两个相互独立的模块：`problems/` 保存 LeetCode 函数式题目，`external-problems/` 保存其他来源的标准输入/输出题目。各原题平台负责隐藏测试和最终判题，本地按能力点与算法组织练习，每题允许独立的 C11、C++17 和 Rust 实现，共用题目资料与官方样例。Agent 可以推荐题目、分析代码、给出改进建议和整理进度，但不得默认自动解题。

## 选题与复盘

- 统一入口为 `TRAINING.md`。用 `./scripts/practice list --skill 名称` 或 `--algorithm 名称` 找题，`./scripts/practice show 题目标识` 查看题目。力扣用 `lc:1`，卡码网用原站编号如 `kama:1076`。
- 按要验证的能力选择合适题目，同一道题只建一个目录。切换实现时保留已有解答、驱动、样例与真实练习记录。用户明确要新增实现时，可用 `./scripts/practice add 题目标识 --lang cpp` 等命令只补缺少的骨架。
- 能力点、算法和复盘问题维护在 `config/training.json`，用 `./scripts/practice index` 同步索引。单题只记录本题的思路、卡点、实现和实际测试，区分模板存在、编译成功、样例通过与平台回执。

## 命令语义

- `scripts/leetcode` 是工作区兼容层，不是 Homebrew 上游 CLI 本体。
- `leetcode show <id> [--lang c|cpp|rust]` 和 `leetcode submit` 是本仓库定义的兼容命令。在线提交只支持 C，多种实现并存时必须明确传入 `c/solution.c`。
- Homebrew 上游原生命令是 `pick/edit/test/exec`。
- 调用上游时使用 `leetcode upstream ...` 或绝对路径 `/opt/homebrew/bin/leetcode`。
- 兼容层禁止直接使用原生 `exec`；真实提交统一走 `./scripts/leetcode submit`，由它完成平台兼容检查、本地测试、快照哈希和缓存逐字节校验。
- 上游原生 `test` 是在线解释执行，不代替本地 Clang 与 Sanitizer。

## 文件边界

- 正式解题代码位于 `problems/NNNN-slug/<language>/solution.*`。
- C 的 `solution.c` 只包含 LeetCode 可提交函数，不放 `main`、本地断言或调试输出。
- 各语言驱动只编排题目官方 Examples，不能生成隐藏测试、随机测试或通用判题框架。C++ 使用 `cpp/test.cpp` 引用 `solution.cpp`，Rust 使用 `rust/test.rs` 和同目录 `solution.rs`。
- `.cache/leetcode-cli/`、所有语言的 `.build/` 和本机 Cookie 不得提交。
- 不要把 `~/.leetcode/leetcode.toml` 复制进仓库；仓库只维护 `config/leetcode.toml.example`。
- 不要修改无关 VS Code 用户配置或其他仓库文件。

## 外部输入题目

- 外部题目位于 `external-problems/<source>/<collection>/NNNN-slug/`，不得放入 `problems/`。
- 外部 C 解答使用包含 `main` 的 `c/main.c`；样例使用成对的 `samples/NN.in` 与 `samples/NN.out`。
- 外部题目通过 `scripts/practice build` 和 `scripts/practice test` 验证。C/C++ 仍委托 `scripts/build-external-c` 和 `scripts/test-external-c`。Rust 使用 `rust/main.rs`。所有实现共用 `samples/`，不得调用 LeetCode CLI、缓存或提交命令。
- 只保存原页面实际提供的样例，不生成或推测隐藏测试；没有明确解题授权时不要创建 `c/main.c`。
- `metadata.json` 必须保留来源、原站编号、原始链接、输入协议和样例数量。
- 付费或受限题面只用于用户获授权的本地训练；提交或推送前重新确认仓库可见性与内容授权，不得保存登录态或 Cookie。

## C 语言约束

- 使用 C11。
- 必须通过 `-Wall -Wextra -Wpedantic`。
- 涉及动态内存时同时运行 AddressSanitizer 与 UndefinedBehaviorSanitizer。
- `qsort` 比较函数不要通过直接相减比较可能溢出的整数。
- 使用 `uthash` 时由本地 `test.c` 包含 `<uthash.h>`；正式 `solution.c` 不得引用本机头文件，以保持为 LeetCode 可直接运行的提交源码。
- LeetCode 返回值、`returnSize`、`returnColumnSizes` 和内存所有权必须与题目签名一致。

## 新增题目

1. 先检查是否有相同来源、题号的目录。已有题按需添加实现。新力扣题可用 `./scripts/leetcode show <id> --lang <语言>` 导入。
2. 保持四位题号目录，例如 `problems/0001-two-sum/`。保留已有人工作品和官方样例，题目 README 记录来源与本题信息。
3. 补齐训练配置与索引。只给选定实现补充官方样例驱动，运行对应的本地检查。未完成的模板不能标记为通过。

## 按改动类型验证

有文件改动时运行 `git diff --check`，按下表检查受影响的接口。只读审查和线上核验不触发额外回归、认证探针或题目提交。

| 改动类型 | 必需验证 |
| --- | --- |
| Markdown 文档 | 核对改动中的命令、路径和链接；不运行脚本、在线认证或题目提交 |
| C 解答、测试或官方样例 | 目标题目的格式检查、普通测试、Sanitizer 和 `./scripts/check-final-newline` |
| 外部题目的 C 解答或样例 | 目标题目的格式检查、普通测试、Sanitizer 和 `./scripts/check-final-newline` |
| 能力配置、索引或练习工具 | `./scripts/practice check` 和 `python3 tests/test-practice.py`，新增或变更入口补充离线验证 |
| C++ 或 Rust 实现 | 目标题目的 `./scripts/practice test`，C++ 追加 `--sanitize`，核对末尾换行和实际样例数 |
| Shell 脚本 | 已改脚本的 `bash -n`、`shellcheck -x` 和相关功能验证；改动公共、CLI 或提交链路时补相应隔离回归 |
| JSON 配置 | `python3 -m json.tool`，再验证直接使用该配置的入口 |
| CLI、认证或缓存链路 | 静态 `./scripts/doctor`；只有需要证明当前联网或认证状态时再运行 `./scripts/doctor --online` 或 `./scripts/leetcode auth-check` |

`./scripts/doctor`、`./tests/test-leetcode-submit.sh`、`./tests/test-leetcode-languages.sh` 以及完整脚本列表只在改动其覆盖的脚本、CLI/提交行为或基础设施时运行；不要把它们当成所有文档改动的门禁。脚本语法与 ShellCheck 的对象应为已改脚本及其直接调用链，而不是无关脚本。

修改 C 解答或测试时，普通题用 `./scripts/test-c <id>`，外部题用 `./scripts/test-external-c <外部题目目录>`。各运行普通版和 `--sanitize`（参数放在题号或目录前）。按 `.clang-format` 检查格式，`solution.c`、`test.c` 和本地头文件保留末尾换行。

审查、平台提交、总结和 Git 阶段可复用同一份本地验证记录，前提是最终源码、相关测试、编译/测试选项与依赖均未变化，且记录能对应到该快照。任何一项变化都重新运行受影响的验证；`./scripts/leetcode submit` 仍执行自身的提交前完整性门禁并以真实远端回执为准。

## Git 与发布

- 提交前检查完整文件列表、尾随空白，并按改动类型完成受影响验证；不要为纯文档或未变化的题目快照重复运行脚本语法或题目测试。
- 不提交 `.cache`、构建产物、Cookie、浏览器数据或静态分析临时文件。
- 不覆盖用户未要求的改动。
- 只有用户明确要求时才提交代码到 LeetCode 或推送 GitHub。
- 远端提交后报告仓库、分支、提交哈希和真实验证结果。
