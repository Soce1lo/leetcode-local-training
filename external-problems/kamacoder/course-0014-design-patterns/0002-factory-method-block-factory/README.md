# 【设计模式专题之工厂方法模式】2.积木工厂

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1076&cid=14&lid=143>
- 设计模式：工厂方法模式
- 网页核对日期：2026-07-19
- 输入协议：首行给出后续记录数 N

## 题目描述

小明家有两个工厂，一个用于生产圆形积木，一个用于生产方形积木，请你帮他设计一个积木工厂系统，记录积木生产的信息。

## 输入描述

输入的第一行是一个整数 N（1 ≤ N ≤ 100），表示生产的次数。

接下来的 N 行，每行输入一个字符串和一个整数，字符串表示积木的类型。积木类型分为 "Circle" 和 "Square" 两种。整数表示该积木生产的数量

## 输出描述

对于每个积木，输出一行字符串表示该积木的信息。

## 输入示例

```text
3
Circle 1
Square 2
Circle 1
```

## 输出示例

```text
Circle Block
Square Block
Square Block
Circle Block
```

## 提示信息

在示例中，积木工厂生产了4块积木，其中有2块是圆形积木，2块是方形积木。根据输入的类型，每块积木的信息被输出到控制台。

## 本地练习

本题的 [C 模板](c/main.c) 和 [C++ 模板](cpp/main.cpp) 共用[样例输入](samples/01.in)和[期望输出](samples/01.out)。独立实现后，在仓库根目录按所选实现验证。下例使用 C++，切换实现时将 `impl` 改为 `c` 或已添加的 `rust`。

```sh
./scripts/practice show kama:1076
impl=cpp
./scripts/practice build kama:1076 --lang "$impl"
./scripts/practice test kama:1076 --lang "$impl"
```

C 和 C++ 可在测试命令末尾加 `--sanitize`。参见[训练题库](../../../../TRAINING.md)和[本地练习说明](../../../../README.md)。
