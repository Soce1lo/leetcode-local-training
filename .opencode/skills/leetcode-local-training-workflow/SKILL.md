---
name: leetcode-local-training-workflow
description: 指导编码 Agent 在 leetcode-local-training 仓库中与用户协作，涵盖 LeetCode 与 external-problems 双模块边界、基础 C 训练、题目拉取、函数式 Example 与标准输入输出样例、CLI 认证、真实验证、VS Code 片段以及 Git 和平台发布。只要当前工作涉及该仓库、其 problems/、external-problems/、scripts/、docs/ 或本地 C 训练流程，就使用此 Skill。
---

# LeetCode 本地训练协作

## 先建立当前事实

1. 确认仓库根目录并读取根目录 `AGENTS.md`；若存在更深层 `AGENTS.md`，同时遵守其作用域。
2. 运行 `git status --short --branch`，把已有修改视为用户的在途工作。除非用户明确要求处理全部修改，否则不要覆盖、格式化、暂存或提交无关文件。
3. 按任务读取当前仓库文档和目标文件，不要把本 Skill 中可能过时的状态当成事实：
   - 总览：`README.md`
   - C 题目和验证：`docs/c-workflow.md`
   - 外部输入题目：`docs/external-problems.md`
   - CLI、认证或提交：`docs/cli.md`、`docs/troubleshooting.md`
   - 组件边界：`docs/architecture.md`
   - 第一阶段题单：`docs/phase-1-c-foundations.md`
4. 先判断用户是在要求解释、审查、规划、修改、解题、拉题、提交力扣、提交 Git，还是推送 GitHub。不要把一种授权扩大成另一种。
5. 需要执行题目、CLI、验证或发布流程时，读取 [references/playbooks.md](references/playbooks.md) 中对应小节。

## 采用这些协作默认值

- 始终使用简体中文，先给结论与真实验证，再补实现细节。
- 把仓库定位为个人 C11 训练环境，而不是自动解题器。可以推荐、讲解、审查和整理进度；只有用户明确要求实现或修复解答时才修改 LeetCode `solution.c` 或外部题目 `main.c`。
- 推荐题目时优先“基础、覆盖完整、难度低”。当前训练主线从数组操作逐步过渡到 `qsort`、结构体、`uthash`、动态内存和 LeetCode 返回值。
- 用户只要求补测试时，只补缺失的 `test.c`，保留已有可用测试和所有 `solution.c`。测试只覆盖题面官方 Examples。
- 用户只要求代码模板时，默认提供 `qsort`、`uthash`、二分、前缀和、安全扩容等算法模板，不增加 LeetCode 函数骨架或测试骨架；跨工作区复用走仓库维护的 VS Code 全局片段安装流程。
- 用户要求“提交本次修改”时默认只创建本地 Git commit；只有明确要求“推送/发布到 GitHub”时才 push。
- 只有用户明确要求提交到力扣时才产生真实在线提交。认证检查和在线提交不是同一授权。

## 守住四个真值边界

### 1. 正式题目与缓存

- 把 `problems/NNNN-slug/` 作为题面整理、正式解答和本地 Example 测试的真值源。
- 把 `external-problems/<source>/<collection>/NNNN-slug/` 作为外部标准输入输出题目的真值源，不与 `problems/` 混放。
- 把 `.cache/leetcode-cli/` 作为可重建的上游状态层；不要提交，也不要用它覆盖人工整理的 README 或正式解答。
- 不要提交任何题目下的 `c/.build/`、Cookie、浏览器数据、本机配置或静态分析临时文件。

### 2. 工作区 CLI 与上游 CLI

- 把 `./scripts/leetcode show/submit/auth-check` 视为仓库兼容命令。
- 把 Homebrew 上游的 `pick/edit/test/exec` 视为另一层；需要显式调用时使用 `./scripts/leetcode upstream ...` 或当前已验证的上游绝对路径。
- 不要直接运行上游 `exec`。工作区 `submit` 会先把正式 `solution.c` 同步到缓存，上游 `exec` 可能提交旧缓存。
- 不要把上游 `test` 当成本地测试；它是在线解释执行，不能替代 Clang 和 Sanitizer。
- 外部题目不调用 LeetCode CLI；只使用 `build-external-c` / `test-external-c`，在线判题回到原题平台。

### 3. 本地验证与最终判题

- 本地只编译 C11 并运行官方 Examples；不生成隐藏测试、随机测试或通用判题框架。
- 外部题目只运行页面实际提供的 `.in/.out` 样例；不推测原平台隐藏测试。
- 力扣隐藏测试和 Accepted/Failed 才是最终判题。
- 对顺序不唯一的输出，按集合或多重集合语义断言，不写死某个返回排列。

### 4. 退出码与真实成功

- 不要只看退出码。上游 CLI 曾出现 `ChromeNotLogin` 却返回 `0` 的行为。
- 用响应内容、题面字节数、缓存产物、Example 通过数、Sanitizer 结果和远端回执验收。
- `./scripts/doctor` 只证明本地工具链与静态认证配置状态；`./scripts/doctor --online` 或 `./scripts/leetcode auth-check` 才证明当前网络与认证链路能返回真实题面。
- 永远不要读取并回显 Cookie 值，也不要要求用户把 Cookie 粘贴到聊天中。

## 维护 C 文件合同

- `solution.c` 只保留 LeetCode 可提交函数：无 `main`、断言、交互输入和调试输出。
- `test.c` 包含 `solution.c` 并提供本地 `main`；只编排官方 Examples，显式断言返回长度和内容，并释放输入与解答分配的内存。
- 使用 C11，通过 `-Wall -Wextra -Wpedantic`；涉及动态内存时同时运行 AddressSanitizer 与 UndefinedBehaviorSanitizer。
- `qsort` 比较器不要用可能溢出的直接相减；区分整数、结构体和指针数组的正确解引用层级。
- `uthash` 使用 `#include "uthash.h"`，匹配正确的 key 宏，并覆盖正常、失败和提前返回路径的节点释放。
- 严格维护 `returnSize`、`returnColumnSizes` 和返回内存所有权。
- 让 `solution.c`、`test.c` 和本地头文件以换行结束，并用仓库脚本硬性检查。

## 维护外部输入题目合同

- 外部题目按来源、集合、四位集合内序号组织；保留 README、`metadata.json` 和成对的 `samples/NN.in` / `samples/NN.out`。
- 外部 C 解答是包含 `main` 的 `c/main.c`，通过标准输入输出交互；不要使用 LeetCode 函数签名或包含式 `test.c`。
- 没有明确解题授权时只整理题面和样例，不创建 `main.c`。
- 普通验证运行 `./scripts/test-external-c <题目目录>`，涉及动态内存时再运行 `--sanitize`。
- 付费或受限内容只用于用户有权访问的本地训练；推送前确认仓库可见性和内容授权。

## 完成任务时给出可追溯证据

- 列出实际修改的文件，不把用户原有修改算作自己的成果。
- 报告运行过的命令、退出状态和有意义的数量，例如 `3/3 Examples passed`、Sanitizer 是否通过、在线题面字节数或提交结果。
- 若新测试暴露的是未完成或错误的 `solution.c`，明确区分“测试驱动已补齐”和“解答尚未通过”；不要削弱测试来制造通过。
- 外部题目尚无 `main.c` 时，把“题面与样例已就绪”和“解答尚未开始”分开报告，不伪造样例通过。
- 脚本或基础设施改动后，补做代表性既有题目回归，确认正式题库未被误伤。
- 提交或推送后报告仓库、分支、完整或短提交哈希与远端结果；没有执行的动作不要写成已完成。
