# 【设计模式专题之备忘录模式】17-redo计数器应用

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1095&cid=14&lid=158>
- 设计模式：备忘录模式
- 网页核对日期：2026-07-19
- 输入协议：读取到 EOF

## 题目描述

小明正在设计一个简单的计数器应用，支持增加（Increment）和减少（Decrement）操作，以及撤销（Undo）和重做（Redo）操作，请你使用备忘录模式帮他实现。

## 输入描述

输入包含若干行，每行包含一个字符串，表示计数器应用的操作，操作包括 "Increment"、"Decrement"、"Undo" 和 "Redo"。

## 输出描述

对于每个 "Increment" 和 "Decrement" 操作，输出当前计数器的值，计数器数值从0开始 对于每个 "Undo" 操作，输出撤销后的计数器值。 对于每个 "Redo" 操作，输出重做后的计数器值。

## 输入示例

```text
Increment
Increment
Decrement
Undo
Redo
Increment
```

## 输出示例

```text
1
2
1
2
1
2
```

## 本地练习

本题的 [C 模板](c/main.c) 和 [C++ 模板](cpp/main.cpp) 共用[样例输入](samples/01.in)和[期望输出](samples/01.out)。独立实现后，在仓库根目录按所选实现验证。下例使用 C++，切换实现时将 `impl` 改为 `c` 或已添加的 `rust`。

```sh
./scripts/practice show kama:1095
impl=cpp
./scripts/practice build kama:1095 --lang "$impl"
./scripts/practice test kama:1095 --lang "$impl"
```

C 和 C++ 可在测试命令末尾加 `--sanitize`。参见[训练题库](../../../../TRAINING.md)和[本地练习说明](../../../../README.md)。
