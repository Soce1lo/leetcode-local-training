# 架构与扩展边界

## 能力、题目与实现

[训练题库](../TRAINING.md)将能力和方法映射到题目。`scripts/practice_catalog.py` 从力扣目录或外部题元数据读取稳定标识和标题，按原站题号关联 [训练配置](../config/training.json)。每题在主能力下只列一次，可以按任一关联能力或方法查询。新增实现不产生新题号，也不复制样例。

`scripts/practice` 负责选择题目和实现。`scripts/practice_runner.py` 根据题型选择独立的编译和运行方式。查题和构建均不访问在线 CLI。已有题目在补分类前仍能本地练习，`./scripts/practice check` 会报告待补的映射。

## 组件职责

| 组件 | 职责 | 不负责 |
| --- | --- | --- |
| 力扣中国站 | 题库、账号、在线解释执行、隐藏测试、最终判题 | 本地编辑与调试 |
| Homebrew `leetcode-cli` | 访问力扣 API、题库缓存、模板、在线测试和提交 | 四位题号目录、本地 C 编译 |
| `scripts/leetcode` | 命令兼容、缓存与正式题目目录同步 | 判题、生成隐藏测试 |
| 外部原题平台 | LeetCode 之外的题面、隐藏测试与最终判题 | LeetCode 缓存和提交 |
| `external-problems/` | 按来源/集合保存标准输入输出题面、样例和解答 | LeetCode 函数合同和 CLI 缓存 |
| 本地练习工具 | 编译、页面样例、适用时运行 Sanitizer | 在线 Accepted 判断 |
| VS Code | 编辑、clangd、任务、LLDB | 题库和在线服务 |
| Agent | 推荐、分析、建议、进度整理 | 默认自动解题或自动提交 |

## 原有 C 实现的数据流

```text
leetcode.cn
    │ 题面 / 模板 / Examples
    ▼
.cache/leetcode-cli/          上游状态层，Git 忽略
    │ scripts/leetcode show
    ▼
problems/NNNN-slug/           正式训练层，Git 跟踪
    │ build-c / test-c
    ▼
problems/.../c/.build/        临时构建层，Git 忽略

提交方向：
problems/.../c/solution.c
    │ 平台兼容检查 + Example/Sanitizer + 冻结快照
    │ scripts/leetcode submit
    ▼
.cache/leetcode-cli/code/      与快照 cmp/SHA-256 一致
    │ upstream exec
    ▼
leetcode.cn 隐藏测试
```

`problems/` 是解题代码和人工整理文档的真值源；`.cache/leetcode-cli/` 只是可重建的适配状态。提交时只把已经通过本地门禁的冻结快照写入唯一缓存文件，任何直接操作上游缓存的流程都不能反过来覆盖已有 README 或正式解答。

外部题目使用另一条独立数据流：

```text
原题平台
    │ 题面 / 标准输入输出样例
    ▼
external-problems/<source>/<collection>/NNNN-slug/
    │ build-external-c / test-external-c
    ▼
external-problems/.../c/.build/    临时构建层，Git 忽略

提交方向：由用户在原题平台完成；仓库不提供跨平台通用提交器。
```

`external-problems/` 是外部练习的真值源，不写入 `.cache/leetcode-cli/`。外部脚本不调用 `scripts/leetcode`，LeetCode 脚本也不扫描或解析外部题目；两套路径解析器会拒绝越过各自根目录。

## 配置边界

- 仓库跟踪 `config/leetcode.toml.example`；
- 本机实际配置位于 `~/.leetcode/leetcode.toml`；
- CLI 数据位于仓库 `.cache/leetcode-cli/`；
- 外部题目元数据位于各题 `metadata.json`，不包含登录态或凭据；
- Cookie 只存在于 Chrome、权限为 `600` 的本机配置或临时环境变量；工作区不把 Chrome 自动读取或退出码 `0` 单独视为认证成功；
- `.clangd` 当前使用 Apple Silicon Homebrew 的 `/opt/homebrew/opt/uthash/include`。

## 语言与目录

| 协议 | 共享材料 | 实现与驱动 |
| --- | --- | --- |
| 力扣函数式 | `problems/NNNN-slug/{README.md,examples.txt}` | `c/solution.c` + `c/test.c`、`cpp/solution.cpp` + `cpp/test.cpp`、`rust/solution.rs` + `rust/test.rs` |
| 外部标准输入输出 | `external-problems/来源/课程/NNNN-slug/` 下的题面、`metadata.json` 与 `samples/` | `c/main.c`、`cpp/main.cpp`、`rust/main.rs` |

只建实际需要的实现。每种实现独立编译到自己的 `.build/`。力扣题使用本地驱动按对应接口调用函数。外部题的每种实现都运行同一批输入，并逐字节比较输出。Rust 使用 `rustc --edition=2021`，力扣驱动另加 `--test`。C 与 C++ 支持 `--sanitize`，Rust 不接受该参数。

旧的 C 和外部题 C++ 脚本仍负责对应工具链。现有平台提交路径只处理 C，其他实现提供本地训练能力。

## Agent 扩展

Agent 可以增加独立的训练记录，例如题号、日期、训练点、结果和复盘，但需要遵守：

- 推荐题目不等于自动生成解答；
- 分析代码不自动修改，除非用户明确要求；
- 提交力扣和推送远端都是显式动作；
- 外部题目默认不生成解答、不提交到原题平台；
- 付费或受限内容在提交、推送前重新确认可见性和授权；
- 训练记录不能包含 Cookie、账号令牌或浏览器数据。
