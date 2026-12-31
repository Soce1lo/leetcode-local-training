# 外部输入题目

本目录保存 LeetCode 之外、采用标准输入/标准输出协议的练习题。它与 `problems/` 完全独立：

- `problems/` 只保存 LeetCode 题目，使用函数签名、`solution.c`、`test.c` 和力扣提交链路；
- `external-problems/` 按来源和课程分组，使用完整的 `main` 程序、`.in/.out` 样例文件和独立脚本；
- 外部题目不会进入 `.cache/leetcode-cli/`，也不能通过 `scripts/leetcode submit` 提交。

## 目录合同

```text
external-problems/
└── <source>/
    └── <collection>/
        └── NNNN-slug/
            ├── README.md
            ├── metadata.json
            ├── samples/
            │   ├── 01.in
            │   └── 01.out
            ├── c/
            │   └── main.c
            └── cpp/
                └── main.cpp
```

`c/main.c` 是标准输入/输出程序，必须包含 `main`。未开始解题时可以只保留 `c/README.md`，编译脚本会如实报告缺少 `main.c`。

`cpp/main.cpp` 是可选的 C++17 入口，通过编译和样例脚本的 `--cpp` 参数选用。可从[卡码网设计模式课程](kamacoder/course-0014-design-patterns/README.md)进入 C++ 练习。

## C 编译与样例测试

```sh
./scripts/build-external-c external-problems/kamacoder/course-0014-design-patterns/0001-singleton-shopping-cart
./scripts/test-external-c external-problems/kamacoder/course-0014-design-patterns/0001-singleton-shopping-cart
./scripts/test-external-c --sanitize external-problems/kamacoder/course-0014-design-patterns/0001-singleton-shopping-cart
```
