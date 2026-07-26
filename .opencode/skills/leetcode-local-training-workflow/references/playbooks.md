# 任务操作手册

## 目录

- [进入仓库与任务分流](#进入仓库与任务分流)
- [规划基础训练](#规划基础训练)
- [拉取或新增题目](#拉取或新增题目)
- [新增外部输入题目](#新增外部输入题目)
- [实现或修改 solution.c](#实现或修改-solutionc)
- [只补官方 Example 测试](#只补官方-example-测试)
- [排查 CLI 与认证](#排查-cli-与认证)
- [提交到力扣](#提交到力扣)
- [维护 VS Code 算法片段](#维护-vs-code-算法片段)
- [按修改类型验证](#按修改类型验证)
- [Git 提交与推送](#git-提交与推送)
- [常见失败与转向规则](#常见失败与转向规则)

## 进入仓库与任务分流

先运行只读检查：

```sh
git rev-parse --show-toplevel
git status --short --branch
git log -5 --oneline --decorate
```

根据任务补读：

| 用户意图 | 必读内容 | 默认动作边界 |
| --- | --- | --- |
| 了解仓库、总结流程 | `AGENTS.md`、`README.md`、相关 docs | 只读总结 |
| 推荐题目、规划复习 | `docs/phase-1-c-foundations.md`、现有题目目录 | 先规划；未要求时不生成解答 |
| 拉题、新增题目 | `docs/cli.md`、`docs/c-workflow.md` | 可落盘题面与模板；不自动解题 |
| 新增外部题目 | `docs/external-problems.md`、来源页面 | 放入 `external-problems/`；不自动解题或跨平台提交 |
| 分析或 review 解答 | 目标 README、`solution.c`、`test.c` | 只读；未要求时不修复 |
| 实现或修复解答 | 同上 | 只改明确题目并验证 |
| 只补测试 | README、`examples.txt`、已有 `test.c` | 不改 `solution.c` |
| CLI、认证、缓存问题 | `docs/cli.md`、`docs/troubleshooting.md`、相关脚本 | 先诊断；避免真实提交 |
| 提交力扣 | 目标题目、CLI 文档、当前认证状态 | 只有明确授权才提交 |
| Git 提交或推送 | `git status`、完整 diff、远端 | commit 与 push 分开授权 |

任务开始时识别工作区已有修改。与目标文件重叠时先读 diff，尽量做最小补丁；无法安全区分时再向用户说明冲突。

## 规划基础训练

1. 先确认用户想复习的语言知识点和当前熟悉度；若用户已明确“不求难，只求覆盖”，不要推荐困难题。
2. 按以下渐进主线组织：
   - 一维数组与原地修改；
   - 整数数组 `qsort`；
   - 结构体数组与双排序键；
   - `uthash` 集合、计数表和值到信息映射；
   - 动态一维/二维返回值与内存所有权。
3. 优先复用 `docs/phase-1-c-foundations.md` 的现有题单；新增题目前检查是否重复覆盖同一知识点。
4. 用户要求“写成计划”时把结果落到仓库文档，并为每题写训练点、顺序、难度和验证入口；不要只在聊天里列链接。
5. 用户要求“拉取到目录”时继续执行下一节；否则停在计划，不自动创建题目或解答。

## 拉取或新增题目

1. 先验证当前命令语义和认证链路：

   ```sh
   ./scripts/leetcode help
   ./scripts/doctor --online
   ```

2. 优先使用兼容层拉题：

   ```sh
   ./scripts/leetcode show <id>
   ```

3. 核对生成目录严格为 `problems/NNNN-slug/`，至少包含题面 README、`examples.txt` 和 `c/solution.c`。不要覆盖已有人工 README 或已有解答。
4. 根据题面官方 Examples 手工编写 `c/test.c`。`examples.txt` 只是原始输入，不是自动测试生成器。
5. 更新题目 README，至少写 CN 链接、训练点、官方 Example 数量和验证命令。
6. 运行普通测试、Sanitizer 和末尾换行检查。
7. 如果自动认证已被真实探针证明确实不可用，可以用力扣中国站公开 GraphQL 只读接口获取公开题面、C 模板和 Examples，再按同一目录合同落盘。明确说明：GraphQL fallback 只解决公开内容拉取，不证明账号认证或提交能力。

## 新增外部输入题目

1. 先确认题目不是 LeetCode 函数式题目，并读取 `docs/external-problems.md`。
2. 按 `external-problems/<source>/<collection>/NNNN-slug/` 建立目录，不放入 `problems/`。
3. 保存 README、`metadata.json` 和页面实际提供的成对 `samples/NN.in` / `samples/NN.out`。
4. 保留来源链接、原站编号、输入协议与获取日期，不保存 Cookie、登录态或浏览器数据。
5. 没有明确解题授权时不创建 `c/main.c`；用户开始练习后，`main.c` 使用完整程序和标准输入输出合同。
6. JSON 运行 `python3 -m json.tool`；已有解答时运行普通测试、Sanitizer 与末尾换行检查。
7. 付费或受限内容提交、推送前，重新核对仓库可见性和授权范围。

## 实现或修改 solution.c

只有用户明确要求解题、实现或修复时执行。

1. 阅读题目 README、函数签名、Examples 和已有测试，确认输入能否原地修改以及输出内存归属。
2. 只在目标 `solution.c` 中实现 LeetCode 函数；不要把测试辅助函数、`main` 或调试输出混进去。
3. 检查所有正常返回、空输入、提前返回和分配失败路径：
   - `returnSize` 失败时归零；
   - 二维结果同时维护行指针与 `returnColumnSizes`；
   - 已分配的中间对象在失败路径释放；
   - `uthash` 节点先从表删除再释放。
4. 对 `qsort` 使用分支比较而不是整数直接相减；根据元素是整数、结构体还是指针选择正确解引用层级。
5. 使用项目 `.clang-format` 检查格式，然后运行普通测试与 Sanitizer。

## 只补官方 Example 测试

1. 先列出缺少 `test.c` 的目标题目；已有完整测试保持不动。
2. 从当前题目 README 和 `examples.txt` 核对官方 Examples，不补边界猜测、随机用例或隐藏测试模拟。
3. 在 `test.c` 中包含 `solution.c`、提供 `main`，并为每个 Example：
   - 构造可被解答修改的独立输入；
   - 断言 `returnSize`/列长度和关键内容；
   - 释放返回结果与测试侧动态内存；
   - 输出明确的通过数量。
4. 对交集等返回顺序不唯一的问题：
   - 集合题按成员存在且无重复来断言；
   - 多重集合题按每个值的出现次数来断言；
   - 不先假定解答的固定排序。
5. 运行：

   ```sh
   ./scripts/test-c <id>
   ./scripts/test-c --sanitize <id>
   ```

6. 若测试编译失败或断言失败，先判断是测试驱动问题还是既有 `solution.c` 未完成。用户只授权补测试时，不顺手实现解答；报告每题的真实状态。

## 排查 CLI 与认证

1. 先分清调用的是工作区包装层还是 Homebrew 上游：

   ```sh
   type -a leetcode
   ./scripts/leetcode help
   ./scripts/leetcode upstream --version
   ```

2. 运行静态检查，再运行在线探针：

   ```sh
   ./scripts/doctor
   ./scripts/doctor --online
   ./scripts/leetcode auth-check 1
   ```

3. 成功标准包括真实题面非空、输出报告的字节数以及无已知错误标记。不能用单独的退出码 `0` 判定成功。
4. 认证来源优先级按当前脚本实际实现核对，通常为：环境变量覆盖本机配置；成对的显式 `csrf + session`；两者都为空时尝试 Chrome 自动认证。只配置一个字段视为错误。
5. 只检查本机配置是否存在、权限是否合理以及字段是否成对；不要打印字段值。需要用户输入认证信息时，让用户在本机终端使用静默提示：

   ```sh
   ./scripts/configure-leetcode-cli --prompt-auth
   ```

6. 看到 `ChromeNotLogin`、Cookie 过期、网络请求失败或空题面时按失败处理，即使上游退出 `0`。
7. 同一路径重复失败且没有新证据时，转向配置核对、显式认证或只读 GraphQL fallback，不要空转重试。
8. 修复 CLI 或缓存脚本后，用代表性既有题目做回归；需要验证 `submit` 同步行为时使用隔离的假上游 CLI，避免意外创建真实在线提交。

## 提交到力扣

只有用户明确授权真实提交时执行。

1. 确认目标题号与 `problems/.../c/solution.c`，检查工作区 diff，避免提交错误文件。
2. 先运行：

   ```sh
   ./scripts/test-c <id>
   ./scripts/test-c --sanitize <id>
   ./scripts/doctor --online
   ```

3. 使用工作区兼容入口：

   ```sh
   ./scripts/leetcode submit <id>
   ```

4. 不使用上游原生 `exec`，除非已明确验证缓存与正式解答逐字节一致，并且用户仍要求这样做。
5. 报告真实在线结果、题号和命令退出状态；超时、认证失败或未知响应不能写成 Accepted。

## 维护 VS Code 算法片段

1. 把 `config/vscode/c.json` 作为跟踪的片段真值源。
2. 默认只维护通用算法片段：安全 `qsort`、二分边界、前缀和、安全 `realloc` 和 `uthash` 操作；不增加函数或测试骨架，除非用户明确改变范围。
3. 修改后验证 JSON：

   ```sh
   python3 -m json.tool config/vscode/c.json >/dev/null
   ```

4. 用户明确要求安装到通用 VS Code 后运行：

   ```sh
   make install-vscode-snippets
   ```

5. 核对安装脚本报告的目标和条目数，不直接覆盖其他仓库或无关编辑器配置。

## 按修改类型验证

先运行与修改直接相关的最小验证，再按仓库 `AGENTS.md` 补齐门禁。

| 修改类型 | 必需证据 |
| --- | --- |
| `solution.c` / `test.c` | `.clang-format` 检查、`./scripts/test-c <id>`、`./scripts/test-c --sanitize <id>`、末尾换行 |
| 外部 `main.c` / 样例 | `.clang-format`、`./scripts/test-external-c <目录>`、`--sanitize`、末尾换行 |
| Shell 脚本 | `bash -n`、`shellcheck -x`、相关功能验证、`./scripts/check-final-newline`、`./scripts/doctor` |
| 文档 | `git diff --check`、仓库要求的脚本语法/ShellCheck/doctor 门禁、本地链接检查（若可用） |
| JSON | `python3 -m json.tool <file>`，再执行对应安装或消费路径的验证 |
| CLI/认证 | 静态 doctor + `doctor --online`/`auth-check`，报告真实内容或字节数 |
| 基础设施 | 上述门禁 + 代表性既有题目 normal/sanitize 回归 |

仓库当前列出的完整 Shell 门禁为：

```sh
bash -n scripts/common.sh scripts/external-common.sh scripts/build-c scripts/test-c scripts/build-external-c scripts/test-external-c scripts/check-final-newline scripts/install-vscode-snippets scripts/doctor scripts/configure-leetcode-cli scripts/leetcode
shellcheck -x scripts/common.sh scripts/external-common.sh scripts/build-c scripts/test-c scripts/build-external-c scripts/test-external-c scripts/check-final-newline scripts/install-vscode-snippets scripts/doctor scripts/configure-leetcode-cli scripts/leetcode
./scripts/check-final-newline
./scripts/doctor
```

每次执行前仍以当前 `AGENTS.md` 为准，因为脚本列表可能变化。

## Git 提交与推送

1. 提交前检查：

   ```sh
   git status --short --branch
   git diff --check
   git diff --stat
   git diff -- <目标路径>
   ```

2. 只暂存本次授权范围；不要把 `.cache`、`.build`、Cookie、本机配置、浏览器数据、静态分析临时文件或用户无关修改混入提交。
3. 用户只说“提交”时创建本地 commit，不自动 push。
4. 用户明确说“推送/发布到 GitHub”时才 push；推送后核对分支、远端与提交哈希。
5. 若用户明确要求“提交当前所有修改”，可以包含整个工作区，但仍要先检查敏感文件和构建产物，并如实说明包含的已有修改。

## 常见失败与转向规则

- `leetcode: unknown subcommand 'show'`：调用了上游；改用 `./scripts/leetcode show` 或调整当前 shell 的 PATH 后再验证 `type -a`。
- `ChromeNotLogin` 但 exit `0`：仍是失败；检查输出标记、题面字节数和认证配置。
- `show` 后正式代码未变化：原生 `edit` 只改缓存；确认使用的是工作区 `show`。
- 新 `test.c` 运行失败：先定位是解答未完成还是测试错误；只补测试的任务不应顺带改解答。
- 无序输出断言失败：改为集合/多重集合语义，不通过排序假设掩盖实现错误。
- Sanitizer 失败：优先当作真实内存或未定义行为问题，修复后重跑 normal 与 sanitize。
- 基础设施修复后担心题库受影响：核对修改文件、既有 `solution.c` 内容或 Git 对象哈希，并做隔离回归。
- `git diff --check` 报遗留格式问题：区分历史债与本轮改动，除非用户授权，不扩大修改面。
