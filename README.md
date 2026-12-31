# Local Programming Training Workspace

这是一个面向个人训练的本地编程工作区。`problems/` 保存 LeetCode 函数式题目，`external-problems/` 保存其他平台的标准输入/输出题目。两类题目各有独立的编译和样例测试脚本。

基础训练使用 C11，覆盖 `qsort`、`uthash`、指针和动态内存。卡码网设计模式课程提供 C11 和 C++17 两种练习入口。

准备断网训练时，力扣可从[第一阶段后五题离线入口](OFFLINE-PRACTICE.md)开始。设计模式课程提供 [23 道 C++ 练习模板](external-problems/kamacoder/course-0014-design-patterns/README.md)和[重点 C 实作离线入口](external-problems/kamacoder/course-0014-design-patterns/FOCUS-PRACTICE.md)，题面和官方样例均已保存在仓库中。

## Codex 与 OpenCode

两端从仓库启动后读取 `AGENTS.md`，共用仓库级 `.agents/skills/leetcode-local-training-workflow` 链接。Skill 的唯一源码在 `~/Documents/Project/codex-personal-skills/skills/leetcode-local-training-workflow/`，安装范围由该仓库 `inventory.json` 维护，本仓库不再分发另一份 `.opencode/skills` 副本。

首次使用或换设备时，在个人 Skill 仓库运行 `scripts/install.sh` 预览，获授权后运行 `scripts/install.sh --apply`；Windows 使用同仓库的 `scripts/install.ps1` / `-Apply`，通过 `deployment.local.json` 覆写仓库位置。源码与安装入口详见个人 Skill 仓库 README。

本机链接不纳入 Git。验证两端都选择该项目链接，并读取同一 canonical 内容：

```sh
codex debug prompt-input
opencode debug skill --pure
```

Skill 汇总训练边界、CLI 分层、官方 Example、验证与授权流程；`AGENTS.md` 定义本仓库的当前约束。

## 工作流

```text
LeetCode：
leetcode.cn → problems/ → build-c / test-c → scripts/leetcode submit

外部题目：
原题平台 → external-problems/ → build-external-c / test-external-c → 原题平台判题
```

两条链路只共享编辑器和 C11 编译规则，不共享目录、源码合同、样例驱动、缓存或提交命令。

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
├── .agents/skills/             # 两端共用的本机链接，不纳入 Git
│   └── leetcode-local-training-workflow/
├── AGENTS.md                    # Agent 协作、修改和验证规则
├── config/
│   ├── leetcode.toml.example   # 无密钥的 CLI 配置示例
│   └── vscode/c.json           # 可安装到 VS Code 全局的 C 算法片段
├── docs/
│   ├── architecture.md         # 组件、数据流和扩展边界
│   ├── c-workflow.md           # C 编译、测试与新增题目流程
│   ├── cli.md                  # 兼容层与上游原生命令
│   ├── external-problems.md    # 外部标准输入/输出题目工作流
│   └── troubleshooting.md      # 常见问题
├── external-problems/
│   └── kamacoder/
│       └── course-0014-design-patterns/
│           └── 0001-singleton-shopping-cart/
│               ├── README.md
│               ├── metadata.json
│               ├── samples/   # 成对的 NN.in / NN.out
│               └── c/         # 包含 main 的完整程序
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
    ├── build-external-c       # 外部题目完整 C 程序编译
    ├── test-external-c        # 外部题目 stdin/stdout 样例比较
    ├── doctor                 # 环境与源文件末尾换行检查
    ├── check-final-newline    # 检查 C/C 头文件以换行结束
    └── install-vscode-snippets # 安装全局 C 算法片段
```

`.cache/leetcode-cli/` 保存 LeetCode 上游题库、模板和提交缓存；两类题目的 `c/.build/` 都只保存本地二进制与实际输出，不会进入 Git。

## 本地验证

外部题目的命令默认编译 `c/main.c`，加 `--cpp` 可编译 `cpp/main.cpp`。卡码网课程 14 的 23 道题均已保存网页题面、页面样例，以及可离线编译的 C11 和 C++17 练习模板。

```sh
./scripts/build-c 1
./scripts/test-c 1
./scripts/test-c --sanitize 1

./scripts/build-external-c external-problems/kamacoder/course-0014-design-patterns/0001-singleton-shopping-cart
./scripts/test-external-c external-problems/kamacoder/course-0014-design-patterns/0001-singleton-shopping-cart
./scripts/test-external-c --sanitize external-problems/kamacoder/course-0014-design-patterns/0001-singleton-shopping-cart

make test PROBLEM=0056
make sanitize PROBLEM=0056
make external-test EXTERNAL_PROBLEM=external-problems/kamacoder/course-0014-design-patterns/0001-singleton-shopping-cart
make check-final-newline
./scripts/doctor --online
```

编译固定使用：

```text
-std=c11 -Wall -Wextra -Wpedantic -g -O0
```

Sanitizer 模式额外启用 AddressSanitizer 与 UndefinedBehaviorSanitizer。LeetCode 的 `test.c` 是函数式 Example 驱动；外部题目则把 `samples/*.in` 重定向给完整程序并比较 `samples/*.out`。详见 [C 训练工作流](docs/c-workflow.md)和[外部输入题目工作流](docs/external-problems.md)。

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

外部题目：

| 来源 | 题目 | 训练点 | 本地状态 |
| --- | --- | --- | --- |
| 卡码网课程 14 | [设计模式 23 题](external-problems/kamacoder/course-0014-design-patterns/README.md) | 23 种 GoF 设计模式、标准输入输出 | 23/23 网页题面、页面样例、C11 框架与 C++17 模板已就绪 |

## 文档

- [第一阶段后五题离线入口](OFFLINE-PRACTICE.md)
- [设计模式重点 C 实作离线入口](external-problems/kamacoder/course-0014-design-patterns/FOCUS-PRACTICE.md)
- [第一阶段复习计划：数组、`qsort`、结构体与 `uthash`](docs/phase-1-c-foundations.md)
- [CLI 设计与命令边界](docs/cli.md)
- [C 训练工作流](docs/c-workflow.md)
- [外部输入题目工作流](docs/external-problems.md)
- [架构与扩展边界](docs/architecture.md)
- [常见问题](docs/troubleshooting.md)
- [Agent 协作规则](AGENTS.md)
- 协作 Skill：`.agents/skills/leetcode-local-training-workflow/SKILL.md`（按上方安装说明部署）

## 明确边界

本仓库不实现：

- 自建判题系统或隐藏测试模拟；
- 自动生成测试；
- AI 自动解题；
- Web UI 或在线服务。

本地只验证原题页面实际提供的样例。LeetCode 隐藏测试由力扣负责，外部题目隐藏测试由各自原题平台负责；两者都不在本地模拟。
