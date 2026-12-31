# 外部输入题目工作流

## 模块定位

`external-problems/` 专门保存 LeetCode 之外、采用标准输入/标准输出协议的练习题。它不会复用 LeetCode CLI、缓存、函数签名或提交链路。

| 边界 | LeetCode 题目 | 外部输入题目 |
| --- | --- | --- |
| 根目录 | `problems/` | `external-problems/` |
| 程序入口 | `c/solution.c` 中的题目函数 | `c/main.c` 或 `cpp/main.cpp` 中的完整程序 |
| 样例 | README、`examples.txt`、`c/test.c` | `samples/NN.in` 与 `samples/NN.out` |
| 本地命令 | `build-c`、`test-c` | `build-external-c`、`test-external-c` |
| 在线提交 | `scripts/leetcode submit` | 由原题平台负责，仓库不提供通用提交命令 |
| 隐藏测试 | 力扣判题 | 原题平台判题 |

两套脚本不互相调用，也不把外部题目同步到 `.cache/leetcode-cli/`。路径解析器会检查根目录：LeetCode 命令拒绝 `external-problems/`，外部命令也拒绝 `problems/`。

## 目录合同

```text
external-problems/<source>/<collection>/NNNN-slug/
├── README.md
├── metadata.json
├── samples/
│   ├── 01.in
│   ├── 01.out
│   ├── 02.in
│   └── 02.out
├── c/
│   └── main.c
└── cpp/
    └── main.cpp
```

- `<source>`：题目来源，例如 `kamacoder`；
- `<collection>`：课程或题单，例如 `course-0014-design-patterns`；
- `NNNN-slug`：集合内四位序号与稳定英文 slug；
- `metadata.json`：保存来源、原站编号、链接、输入协议和样例数量；
- `samples/NN.in` 与 `samples/NN.out` 必须成对，编号从 `01` 开始；
- `c/main.c` 是包含 `main` 的完整 C11 程序，不使用 LeetCode 函数合同。
- `cpp/main.cpp` 是可选的 C++17 程序，和 C 一样使用标准输入/输出。

## 编译与测试

以下命令既接受题目目录，也接受题目目录内的文件：

```sh
./scripts/build-external-c external-problems/kamacoder/course-0014-design-patterns/0001-singleton-shopping-cart
./scripts/test-external-c external-problems/kamacoder/course-0014-design-patterns/0001-singleton-shopping-cart
./scripts/test-external-c --sanitize external-problems/kamacoder/course-0014-design-patterns/0001-singleton-shopping-cart
```

也可以通过 Make：

```sh
make external-test EXTERNAL_PROBLEM=external-problems/kamacoder/course-0014-design-patterns/0001-singleton-shopping-cart
make external-sanitize EXTERNAL_PROBLEM=external-problems/kamacoder/course-0014-design-patterns/0001-singleton-shopping-cart
```

编译默认使用 C11。两个脚本都支持 `--cpp`，启用后使用 `${CXX:-clang++}` 按 C++17 编译 `cpp/main.cpp`，并测试同一份样例。两种语言均使用 `-Wall -Wextra -Wpedantic -g -O0`。Sanitizer 模式额外启用 AddressSanitizer 与 UndefinedBehaviorSanitizer。测试脚本把每个 `.in` 重定向到程序标准输入，并用 `diff -u` 逐字节比较对应 `.out`。

构建产物和实际输出分别写入 `c/.build/` 或 `cpp/.build/`，由 Git 忽略。C++ 用法示例见[卡码网设计模式课程](../external-problems/kamacoder/course-0014-design-patterns/README.md)。

## 新增外部题目

1. 确认题目来源、访问权限和集合归属；
2. 在 `external-problems/<source>/<collection>/NNNN-slug/` 创建目录；
3. 保存题面摘要和来源链接到 README；
4. 只录入原页面实际提供的输入输出样例，不生成或推测隐藏测试；
5. 写入 `metadata.json`，并用 `python3 -m json.tool` 验证；
6. 用户开始解题时再创建 `c/main.c`，不要默认生成答案；
7. 运行普通样例测试、Sanitizer 和 `./scripts/check-final-newline`。

付费或受限内容只用于用户获授权的本地训练。提交或推送前必须重新确认仓库可见性与内容授权，不得把登录态、Cookie 或其他凭据写入仓库。

## 当前课程

- [卡码网课程 14：设计模式](../external-problems/kamacoder/course-0014-design-patterns/README.md)
