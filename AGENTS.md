# AGENTS.md

## 通用沟通

- 始终使用简体中文与用户沟通。
- 先给结论和真实验证结果，再说明实现细节。
- 不得把“命令看起来成功”当成验收；需要报告实际退出状态、测试数量或远端结果。

## Agent Skill

- Codex 与 OpenCode 共用 `.agents/skills/leetcode-local-training-workflow/SKILL.md`，链接到 canonical 个人 Skill 仓库，不维护项目副本。
- 涉及本仓库训练工作时加载该 Skill；OpenCode 使用原生 `skill` 工具，Codex 按可用 Skill 路由读取。操作细节按需读取 Skill 的 `references/playbooks.md`。
- Skill 缺失时，先运行 `codex debug prompt-input` 或 `opencode debug skill --pure` 核对发现结果，再按个人 Skill 仓库 `inventory.json` 预览并执行已授权的安装，不临时复制旧副本。

## 仓库目标

本仓库是个人编程训练环境，包含两个相互独立的模块：`problems/` 保存 LeetCode 函数式题目，`external-problems/` 保存其他来源的标准输入/输出题目。各原题平台负责隐藏测试和最终判题，本地负责 C11 编写、编译、页面样例测试和调试。Agent 可以推荐题目、分析代码、给出改进建议和整理进度，但不得默认自动解题。

## 命令语义

- `scripts/leetcode` 是工作区兼容层，不是 Homebrew 上游 CLI 本体。
- `leetcode show <id>` 和 `leetcode submit` 是本仓库定义的兼容命令。
- Homebrew 上游原生命令是 `pick/edit/test/exec`。
- 调用上游时使用 `leetcode upstream ...` 或绝对路径 `/opt/homebrew/bin/leetcode`。
- 兼容层禁止直接使用原生 `exec`；真实提交统一走 `./scripts/leetcode submit`，由它完成平台兼容检查、本地测试、快照哈希和缓存逐字节校验。
- 上游原生 `test` 是在线解释执行，不代替本地 Clang 与 Sanitizer。

## 文件边界

- 正式解题代码位于 `problems/NNNN-slug/<language>/solution.*`。
- C 的 `solution.c` 只包含 LeetCode 可提交函数，不放 `main`、本地断言或调试输出。
- C 的 `test.c` 只编排题目官方 Examples；不要生成隐藏测试、随机测试或通用判题框架。
- `.cache/leetcode-cli/`、`problems/**/c/.build/` 和本机 Cookie 不得提交。
- 不要把 `~/.leetcode/leetcode.toml` 复制进仓库；仓库只维护 `config/leetcode.toml.example`。
- 不要修改无关 VS Code 用户配置或其他仓库文件。

## 外部输入题目

- 外部题目位于 `external-problems/<source>/<collection>/NNNN-slug/`，不得放入 `problems/`。
- 外部 C 解答使用包含 `main` 的 `c/main.c`；样例使用成对的 `samples/NN.in` 与 `samples/NN.out`。
- 外部题目只使用 `scripts/build-external-c` 和 `scripts/test-external-c`，不得调用 LeetCode CLI、缓存或提交命令。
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

1. 优先运行 `leetcode show <id>` 拉取题面和 C 模板。
2. 保持目录名为四位题号：`problems/0001-two-sum/`。
3. 只在 `test.c` 中添加官方 Examples。
4. 运行普通测试和 Sanitizer。
5. 更新题目 README，写明 CN 题目链接、训练点、Example 数量和验证命令。

已有题目再次执行 `leetcode show` 时，不得覆盖人工整理的 README 或已有 `solution.c`。

## 按改动类型验证

先验证直接受影响的接口，不把纯文档维护、只读审查或线上核验扩展成脚本全量回归、题目提交或认证探针。每次都运行：

```sh
git diff --check
```

再按实际改动补充：

| 改动类型 | 必需验证 |
| --- | --- |
| Markdown 文档 | 核对改动中的命令、路径和链接；不运行脚本、在线认证或题目提交 |
| C 解答、测试或官方样例 | 目标题目的格式检查、普通测试、Sanitizer 和 `./scripts/check-final-newline` |
| 外部题目的 C 解答或样例 | 目标题目的格式检查、普通测试、Sanitizer 和 `./scripts/check-final-newline` |
| Shell 脚本 | 已改脚本的 `bash -n`、`shellcheck -x` 和相关功能验证；改动公共、CLI 或提交链路时补相应隔离回归 |
| JSON 配置 | `python3 -m json.tool`，再验证直接使用该配置的入口 |
| CLI、认证或缓存链路 | 静态 `./scripts/doctor`；只有需要证明当前联网或认证状态时再运行 `./scripts/doctor --online` 或 `./scripts/leetcode auth-check` |

`./scripts/doctor`、`./tests/test-leetcode-submit.sh` 以及完整脚本列表只在改动其覆盖的脚本、CLI/提交行为或基础设施时运行；不要把它们当成所有文档改动的门禁。脚本语法与 ShellCheck 的对象应为已改脚本及其直接调用链，而不是无关脚本。

C 代码修改后还需运行目标题目的：

```sh
./scripts/test-c <id>
./scripts/test-c --sanitize <id>
```

外部 C 代码修改后运行：

```sh
./scripts/test-external-c <外部题目目录>
./scripts/test-external-c --sanitize <外部题目目录>
```

JSON 配置修改后使用 `python3 -m json.tool` 验证；C 文件修改后使用项目 `.clang-format` 检查格式。`solution.c`、`test.c` 和本地头文件必须以换行结束；VS Code 保存会自动补齐，`./scripts/check-final-newline` 负责硬性校验。

审查、平台提交、总结和 Git 阶段可复用同一份本地验证记录，前提是最终源码、相关测试、编译/测试选项与依赖均未变化，且记录能对应到该快照。任何一项变化都重新运行受影响的验证；`./scripts/leetcode submit` 仍执行自身的提交前完整性门禁并以真实远端回执为准。

## Git 与发布

- 提交前检查完整文件列表、尾随空白，并按改动类型完成受影响验证；不要为纯文档或未变化的题目快照重复运行脚本语法或题目测试。
- 不提交 `.cache`、构建产物、Cookie、浏览器数据或静态分析临时文件。
- 不覆盖用户未要求的改动。
- 只有用户明确要求时才提交代码到 LeetCode 或推送 GitHub。
- 远端提交后报告仓库、分支、提交哈希和真实验证结果。
