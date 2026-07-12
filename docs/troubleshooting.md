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

1. 在 Chrome 登录 `https://leetcode.cn/`；
2. 确认实际配置为 `site = "leetcode.cn"`；
3. 重新运行 `leetcode show 1`。

不用 Chrome 时，通过 `LEETCODE_CSRF` 和 `LEETCODE_SESSION` 提供 Cookie。不要把它们写进仓库。

## `未生成 C 模板`

先检查：

```sh
./scripts/doctor
leetcode upstream --version
```

然后重新运行 `./scripts/configure-leetcode-cli`。当前缓存模板使用单层文件名 `${fid}-${slug}.solution`，这是为了兼容上游不会自动创建深层父目录的行为。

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

兼容层会先把正式 `solution.c` 同步到缓存，再调用上游提交。

## 缺少 `uthash.h`

```sh
brew install uthash
brew --prefix uthash
./scripts/doctor
```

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
