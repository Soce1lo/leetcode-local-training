# 外部输入题目

本目录按来源和课程保存标准输入/标准输出题目。[统一训练索引](../TRAINING.md)按能力点和算法查找本地题目。外部题使用包含 `main` 的程序和原页面的输入输出样例，力扣题使用 `problems/` 下的函数接口和本地测试驱动。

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
            ├── cpp/
            │   └── main.cpp
            └── rust/
                └── main.rs
```

`metadata.json` 保存来源、原站编号、链接、输入协议和样例数量。各语言共用 `samples/`，只收录原页面实际提供的样例。每题按需添加所选语言的入口，尚未准备某语言时可能只有说明文档。显式执行 `./scripts/practice add <题目标识> --lang <语言>` 可创建空练习骨架。

## 构建与样例测试

以[卡码网「积木工厂」](kamacoder/course-0014-design-patterns/0002-factory-method-block-factory/README.md)为例，题目标识 `kama:1076` 使用原站题号。

```sh
./scripts/practice show kama:1076
./scripts/practice build kama:1076 --lang c
./scripts/practice test kama:1076 --lang c
./scripts/practice test kama:1076 --lang c --sanitize
```

选择 `--lang cpp` 构建和测试 C++17 实现，选择 `--lang rust` 使用本机 `rustc`。Sanitizer 适用于 C 和 C++。原有 `build-external-c` 和 `test-external-c` 仍可使用，传题目目录作为参数，C++ 额外传 `--cpp`。外部题的本地构建与测试使用独立脚本和样例，在线评测由原题平台提供。
