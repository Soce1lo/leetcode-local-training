# 架构与扩展边界

## 组件职责

| 组件 | 职责 | 不负责 |
| --- | --- | --- |
| 力扣中国站 | 题库、账号、在线解释执行、隐藏测试、最终判题 | 本地编辑与调试 |
| Homebrew `leetcode-cli` | 访问力扣 API、题库缓存、模板、在线测试和提交 | 四位题号目录、本地 C 编译 |
| `scripts/leetcode` | 命令兼容、缓存与正式题目目录同步 | 判题、生成隐藏测试 |
| 外部原题平台 | LeetCode 之外的题面、隐藏测试与最终判题 | LeetCode 缓存和提交 |
| `external-problems/` | 按来源/集合保存标准输入输出题面、样例和解答 | LeetCode 函数合同和 CLI 缓存 |
| Clang 与两套脚本 | C11 编译、Warnings、页面样例、Sanitizer | 在线 Accepted 判断 |
| VS Code | 编辑、clangd、任务、LLDB | 题库和在线服务 |
| Agent | 推荐、分析、建议、进度整理 | 默认自动解题或自动提交 |

## 数据流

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

## 语言扩展

未来增加语言时沿用题目级目录：

```text
problems/0001-two-sum/
├── c/
├── cpp/
├── rust/
└── python/
```

每种语言应该拥有自己的：

- 可提交解答文件；
- 最小 Example 驱动；
- 编译或运行脚本；
- VS Code 任务；
- 语言版本和警告策略。

不要把 C 的 `test.c` 抽象成跨语言判题系统。语言扩展应共享目录和工作流概念，而不是共享一套复杂的自建判题协议。

外部题目也可以增加 `cpp/`、`rust/` 或 `python/`，但每种语言必须保持“完整程序 + 标准输入输出”的合同，并拥有自己的独立运行入口。不要把 LeetCode 的函数式解答文件复制到外部题目目录。

## Agent 扩展

Agent 可以增加独立的训练记录，例如题号、日期、训练点、结果和复盘，但需要遵守：

- 推荐题目不等于自动生成解答；
- 分析代码不自动修改，除非用户明确要求；
- 提交力扣和推送远端都是显式动作；
- 外部题目默认不生成解答、不提交到原题平台；
- 付费或受限内容在提交、推送前重新确认可见性和授权；
- 训练记录不能包含 Cookie、账号令牌或浏览器数据。
