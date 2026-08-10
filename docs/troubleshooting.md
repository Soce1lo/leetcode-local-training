# 常见问题

## `leetcode: unknown subcommand 'show'`

当前终端调用到了 Homebrew 上游，而不是工作区兼容层。

```sh
export PATH="$PWD/scripts:$PATH"
hash -r
type -a leetcode
```

也可以直接运行：

```sh
./scripts/leetcode show 1
```

## `ChromeNotLogin`

这不再被解释为“你没有登录 Chrome”。上游可能因为固定 Profile 路径、Cookie 数据库布局、解密或钥匙串读取失败而输出该信息，并且可能错误返回退出码 `0`。

从 Chrome DevTools 的 Application → Cookies → `https://leetcode.cn` 取得 `csrftoken` 和 `LEETCODE_SESSION`，然后在本机终端运行：

```sh
./scripts/configure-leetcode-cli --prompt-auth
./scripts/doctor --online
```

输入过程不会回显，配置文件权限为 `600`。不要把 Cookie 写进仓库或粘贴到聊天中。

临时认证也可以使用环境变量：

```sh
export LEETCODE_CSRF='<csrftoken>'
export LEETCODE_SESSION='<LEETCODE_SESSION>'
./scripts/leetcode auth-check
```

`auth-check` 必须实际返回非空题面才算通过；单独运行 `./scripts/doctor` 只检查本机依赖和认证配置状态，不证明 Chrome 自动认证当前可用。

## `未生成 C 模板`

先检查：

```sh
./scripts/doctor --online
leetcode upstream --version
```

如果在线认证通过但仍没有模板，再检查缓存配置。当前缓存模板使用单层文件名 `${fid}-${slug}.solution`，这是为了兼容上游不会自动创建深层父目录的行为。

## 原生 `edit` 后正式代码没有变化

这是预期行为。原生 `edit` 操作 `.cache/leetcode-cli/code/`，不会更新 `problems/`。

正式训练请使用：

```sh
leetcode show <id>
code problems/NNNN-slug/c/solution.c
```

## 担心提交了旧代码

不要直接运行原生 `exec`。使用：

```sh
leetcode submit <id>
```

兼容层会先检查平台兼容性，运行普通测试和 Sanitizer，冻结正式 `solution.c`，再用 `cmp` 与 SHA-256 确认缓存逐字节一致。看到 `EXACT_MATCH: yes` 后才会调用上游提交。

## 缺少 `uthash.h`

```sh
brew install uthash
brew --prefix uthash
./scripts/doctor
```

`uthash.h` 只由本地 `test.c` 通过 `#include <uthash.h>` 加载；正式 `solution.c` 不要引用它。否则 `leetcode submit` 会在联网前拒绝提交。

如果刚更新 `.clangd` 后，已打开的 `solution.c` 仍提示 `UT_hash_handle` 或 `HASH_*` 未定义，请在 VS Code 命令面板执行 `clangd: Restart language server`，再重新打开该文件。工作区会通过 `.clangd` 预加载 Homebrew 的 `uthash.h`；无需把本机 include 加回正式提交源码。

## 缺少 `test.c`

`leetcode show` 只拉取通用 C 函数模板和 Example 原始输入，无法自动为任意 C 签名生成安全的本地驱动。请根据题面官方 Examples 手工创建 `c/test.c`。

## Sanitizer 报错

先把它当作真实问题处理，重点检查：

- 越界读写；
- use-after-free；
- 未释放动态内存；
- 有符号整数或指针相关未定义行为。

修复后同时重跑普通模式和 Sanitizer：

```sh
./scripts/test-c <id>
./scripts/test-c --sanitize <id>
```
