# CLI 设计与命令边界

## 为什么存在兼容层

`leetcode-cli` 这个名称对应过多个项目。旧版工具曾使用 `show/submit`，但 Homebrew 当前的 `clearloop/leetcode-cli` 使用 `pick/edit/test/exec`。

本工作区仍希望保留：

- `leetcode show <id>` 拉取题目；
- `leetcode submit` 提交当前训练代码；
- `problems/0001-slug/c/solution.c` 的四位题号目录；
- CLI 缓存与正式训练文件分离。

因此 `scripts/leetcode` 负责兼容和同步，而 Homebrew 二进制负责访问力扣。

## 两个可执行入口

启用工作区命令后：

```sh
export PATH="$PWD/scripts:$PATH"
hash -r
type -a leetcode
```

通常会看到：

```text
<workspace>/scripts/leetcode
/opt/homebrew/bin/leetcode
```

| 入口 | 含义 |
| --- | --- |
| `leetcode ...` | 优先执行工作区兼容层；未知命令转发给上游 |
| `leetcode upstream ...` | 通过兼容层明确调用上游 |
| `/opt/homebrew/bin/leetcode ...` | 绕过工作区，直接调用 Homebrew 上游 |

## 工作区兼容命令

### `leetcode show <id>`

内部流程：

1. 上游 `pick <id>` 获取并输出题面；
2. 上游 `edit --lang c <id>` 生成 C 模板和测试数据缓存；
3. 首次拉取时将题面写入 `problems/NNNN-slug/README.md`；
4. 首次拉取时将模板复制为 `c/solution.c`；
5. 将官方输入保存为 `examples.txt`；
6. 已存在的 `README.md` 和 `solution.c` 不会被重新拉取覆盖。

### `leetcode auth-check [id]`

内部调用上游 `pick`，但不把题面或模板写入正式 `problems/`。只有上游未输出已知错误标记、返回了非空题面时才通过；默认使用题号 `1`。

### `leetcode submit [id|路径]`

内部流程：

1. 根据题号、题目目录或题内文件定位 `problems/NNNN-slug/`；
2. 确认题号只对应一个现有上游缓存文件；
3. 冻结正式 `c/solution.c` 快照，并拒绝本机或非标准头文件；
4. 对同一源码运行普通 Example 与 Sanitizer；
5. 将已验证快照原子写入缓存，用 `cmp` 与 SHA-256 双重确认一致；
6. 输出源码、缓存和哈希后调用上游 `exec <id>`；
7. 输出力扣在线判题结果。

不传参数时，当前目录必须位于某个题目目录内部。

## 上游原生命令的实际影响

| 原生命令 | 行为 | 对当前工作区的影响 |
| --- | --- | --- |
| `pick <id>` | 获取并打印题面 | 不创建规范 `problems/` 目录 |
| `edit --lang c <id>` | 生成或编辑缓存代码 | 写入 `.cache/leetcode-cli/code/`，不更新正式解题文件 |
| `test <id>` | 调用力扣在线解释执行 | 不是本地 Clang 编译，也不运行 Sanitizer |
| `exec <id>` | 提交缓存代码 | 兼容层禁止直接调用；必须改用 `submit` |
| `list/stat/data` | 查询题库、统计或缓存 | 可以直接使用，不修改正式解题文件 |

推荐安全调用：

```sh
leetcode upstream list
leetcode upstream stat
leetcode upstream pick 1
```

不要绕过兼容层直接提交：

```sh
/opt/homebrew/bin/leetcode exec 1
```

`./scripts/leetcode exec` 与 `./scripts/leetcode upstream exec` 都会失败；绝对路径调用上游不受仓库脚本控制，因此工作流中不得使用。

## CN 站点与登录

默认配置：

```toml
[cookies]
site = "leetcode.cn"
```

工作区不会盲目信任上游的 Chrome 自动认证。已验证的上游版本可能在输出 `ChromeNotLogin` 后仍返回退出码 `0`，而且只读取固定 Chrome Profile；兼容层会检查实际输出，自动认证只有通过真实 `auth-check` 才算可用。

推荐在本机交互式配置，输入不会回显：

```sh
./scripts/configure-leetcode-cli --prompt-auth
./scripts/doctor --online
```

也可以临时通过环境变量提供：

```sh
export LEETCODE_CSRF='<csrftoken>'
export LEETCODE_SESSION='<LEETCODE_SESSION>'
./scripts/leetcode auth-check
```

需要把环境变量安全写入本机配置时，运行 `./scripts/configure-leetcode-cli --auth-from-env`。

切换国际站：

```sh
LEETCODE_SITE=leetcode.com ./scripts/configure-leetcode-cli
```

不传认证选项时，配置脚本保留已有 Cookie 字段；它会创建权限为 `600` 的备份，并把工作区缓存根目录设置为 `.cache/leetcode-cli/`。显式字段未配置时会尝试 Chrome 自动认证；只配置一个字段属于无效状态，`doctor` 会明确失败。

所有上游输出都会经过严格检查。即使 Homebrew CLI 返回 `0`，只要输出包含 `ChromeNotLogin`、Cookie 过期或网络请求错误，兼容层仍返回非零状态。

## 验收口径

第一阶段的命令验收特指工作区兼容层：

```sh
leetcode show <id>
leetcode auth-check [id]
make test PROBLEM=<id>
make sanitize PROBLEM=<id>
leetcode submit <id>
```

成功进入上游前还会输出 `LEETCODE_C_COMPAT_OK`、两个本地测试结果、提交快照 SHA-256 和 `EXACT_MATCH: yes`。任一门禁失败都不会产生在线提交。

其中 `show/submit` 不是 Homebrew 上游原生命令。在线提交会产生真实提交记录，只有用户明确授权时才执行。

如果同一最终源码、官方测试、编译选项和依赖已经有可追溯的本地验证记录，提交前的人工审查不必重复运行普通测试和 Sanitizer；兼容层仍会在冻结快照后执行自己的提交门禁。源码、测试、选项或依赖变化时，须先重跑受影响的本地验证。
