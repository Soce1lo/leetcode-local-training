# LeetCode Local Training Workspace

一个面向个人训练的本地 LeetCode 工作区：力扣中国站负责题库和最终判题，VS Code、Clang 与本地脚本负责 C 语言编写、编译、Example 验证和调试。

当前重点支持 C11、`qsort`、`uthash`、基础指针与动态内存；目录已经按“题目 → 语言”分层，后续可以增加 Rust、C++ 和 Python。

## OpenCode

OpenCode 从仓库根目录启动时会自动读取 `AGENTS.md`，并发现项目级 Skill `leetcode-local-training-workflow`。该 Skill 汇总了训练边界、CLI 分层、官方 Example 测试、真实验证和发布流程；`AGENTS.md` 会要求 Agent 在开始工作前通过原生 `skill` 工具加载它。

验证发现结果：

```sh
opencode debug skill | rg -F '"name": "leetcode-local-training-workflow"'
```

Skill 本体位于 [`.opencode/skills/leetcode-local-training-workflow/`](.opencode/skills/leetcode-local-training-workflow/SKILL.md)，随仓库提交和分发，不依赖本机私有 Skill 目录。

## 工作流

```text
leetcode.cn 获取题目
        ↓
problems/NNNN-slug/c/solution.c 编写代码
        ↓
Clang C11 + Example + Sanitizer 本地验证
        ↓
同步到 CLI 缓存并提交力扣隐藏测试
        ↓
根据 Accepted / Failed 结果继续迭代
```

## 先理解两层 CLI

本仓库安装的是 Homebrew 当前提供的 `clearloop/leetcode-cli`。它的原生命令是 `pick/edit/test/exec`，并没有原生 `show/submit`。

为了满足本工作区的目录和命令约定，`scripts/leetcode` 提供兼容层：

| 工作区命令 | 作用 | 上游原生命令 |
| --- | --- | --- |
| `leetcode show <id>` | 拉取题面、C 模板和 Example，并同步到 `problems/` | `pick` + `edit` |
| `leetcode submit [id\|路径]` | 把 `problems/` 中的 `solution.c` 同步到缓存后提交 | `exec` |
| `leetcode auth-check [id]` | 用真实题目请求验证认证、网络与响应内容 | `pick` |
| `leetcode upstream ...` | 明确调用上游 CLI | 原样转发 |

直接运行原生 `exec` 会提交 `.cache/leetcode-cli/` 中的文件，可能绕过你刚编辑的 `problems/.../solution.c`。完整语义与安全边界见 [CLI 设计](docs/cli.md)。

## 快速开始

### 1. 安装与配置

```sh
brew install leetcode-cli uthash
code --install-extension llvm-vs-code-extensions.vscode-clangd
code --install-extension vadimcn.vscode-lldb

./scripts/configure-leetcode-cli --prompt-auth
./scripts/doctor --online
```

配置脚本默认使用 `leetcode.cn`，并在终端静默读取 `csrftoken` 与 `LEETCODE_SESSION`。实际配置只写入权限为 `600` 的 `~/.leetcode/leetcode.toml`，Cookie 不进入仓库，也不要粘贴到聊天中。

上游 CLI 的 Chrome 自动认证会把多种读取或解密失败误报成 `ChromeNotLogin`，并可能错误返回退出码 `0`。工作区兼容层因此检查实际输出，并用真实 `pick` 请求验收；自动认证通过时可以继续使用，失败时改用显式认证。不能把“Chrome 已登录”或“命令退出 0”当作成功。

### 2. 启用工作区兼容命令

在仓库根目录运行：

```sh
export PATH="$PWD/scripts:$PATH"
hash -r
type -a leetcode
```

输出中应优先看到当前仓库的 `scripts/leetcode`。如果不想修改 `PATH`，所有兼容命令也可以写成 `./scripts/leetcode ...`。

### 3. 完成一道题

```sh
leetcode show 1
code problems/0001-two-sum/c/solution.c

make test PROBLEM=1
make sanitize PROBLEM=1

leetcode submit 1
```

在题目目录中可直接执行 `leetcode submit`，也可以传入题目目录或 `solution.c` 路径。

## 目录结构

```text
.
├── .opencode/skills/           # OpenCode 项目级协作 Skill
│   └── leetcode-local-training-workflow/
├── AGENTS.md                    # Agent 协作、修改和验证规则
├── config/
│   ├── leetcode.toml.example   # 无密钥的 CLI 配置示例
│   └── vscode/c.json           # 可安装到 VS Code 全局的 C 算法片段
├── docs/
│   ├── architecture.md         # 组件、数据流和扩展边界
│   ├── c-workflow.md           # C 编译、测试与新增题目流程
│   ├── cli.md                  # 兼容层与上游原生命令
│   └── troubleshooting.md      # 常见问题
├── problems/
│   └── 0001-two-sum/
│       ├── README.md           # 题目摘要、Examples 和训练点
│       ├── examples.txt        # CLI 拉取的 Example 原始输入
│       └── c/
│           ├── solution.c      # 可直接提交的 LeetCode 函数
│           └── test.c          # 只覆盖官方 Examples 的本地入口
└── scripts/
    ├── leetcode               # 工作区兼容 CLI、严格错误检测与认证验收
    ├── build-c                # C11 编译
    ├── test-c                 # Example 运行
    ├── doctor                 # 环境与源文件末尾换行检查
    ├── check-final-newline    # 检查 C/C 头文件以换行结束
    └── install-vscode-snippets # 安装全局 C 算法片段
```

`.cache/leetcode-cli/` 保存上游题库、模板和提交缓存；`problems/**/c/.build/` 保存本地二进制。两者都不会进入 Git。

## 本地验证

```sh
./scripts/build-c 1
./scripts/test-c 1
./scripts/test-c --sanitize 1

make test PROBLEM=0056
make sanitize PROBLEM=0056
make check-final-newline
./scripts/doctor --online
```

编译固定使用：

```text
-std=c11 -Wall -Wextra -Wpedantic -g -O0
```

Sanitizer 模式额外启用 AddressSanitizer 与 UndefinedBehaviorSanitizer。`test.c` 只是每道题的显式 Example 驱动，不是通用判题框架。详见 [C 训练工作流](docs/c-workflow.md)。

## VS Code

打开任意题目的 `solution.c` 或 `test.c` 后可以使用：

- `C: build current problem`：编译当前题目；
- `C: test Examples`：运行官方 Examples；
- `C: test Examples with sanitizers`：运行 Sanitizer；
- `Debug current C problem Examples`：使用 CodeLLDB 断点调试。

## 当前示例

| 题目 | 训练点 | 本地状态 |
| --- | --- | --- |
| [0001. Two Sum](problems/0001-two-sum/README.md) | `uthash`、动态内存、返回数组 | 3/3 Examples + Sanitizer 通过 |
| [0056. Merge Intervals](problems/0056-merge-intervals/README.md) | `qsort`、二级指针、二维结果 | 2/2 Examples + Sanitizer 通过 |

## 文档

- [第一阶段复习计划：数组、`qsort`、结构体与 `uthash`](docs/phase-1-c-foundations.md)
- [CLI 设计与命令边界](docs/cli.md)
- [C 训练工作流](docs/c-workflow.md)
- [架构与扩展边界](docs/architecture.md)
- [常见问题](docs/troubleshooting.md)
- [Agent 协作规则](AGENTS.md)
- [OpenCode 协作 Skill](.opencode/skills/leetcode-local-training-workflow/SKILL.md)

## 明确边界

本仓库不实现：

- 自建判题系统或隐藏测试模拟；
- 自动生成测试；
- AI 自动解题；
- Web UI 或在线服务。

本地只验证 LeetCode 官方 Examples。隐藏测试与 Accepted / Failed 最终结论始终由力扣提交负责。
