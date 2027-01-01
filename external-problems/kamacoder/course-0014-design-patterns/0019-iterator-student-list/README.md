# 【设计模式专题之迭代器模式】19-学生名单

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1099&cid=14&lid=160>
- 设计模式：迭代器模式
- 网页核对日期：2026-07-19
- 输入协议：首行给出学生数 N

## 题目描述

小明是一位老师，在进行班级点名时，希望有一个学生名单系统，请你实现迭代器模式提供一个迭代器使得可以按顺序遍历学生列表。

## 输入描述

第一行是一个整数 N （1 <= N <= 100), 表示学生的数量。

接下来的 N 行，每行包含一个学生的信息，格式为 姓名 学号

## 输出描述

输出班级点名的结果，即按顺序遍历学生列表，输出学生的姓名和学号

## 输入示例

```text
3
Alice 1001
Bob 1002
Charlie 1003
```

## 输出示例

```text
Alice 1001
Bob 1002
Charlie 1003
```

## 本地练习

本题的 [C 模板](c/main.c) 和 [C++ 模板](cpp/main.cpp) 共用[样例输入](samples/01.in)和[期望输出](samples/01.out)。独立实现后，在仓库根目录按所选实现验证。下例使用 C++，切换实现时将 `impl` 改为 `c` 或已添加的 `rust`。

```sh
./scripts/practice show kama:1099
impl=cpp
./scripts/practice build kama:1099 --lang "$impl"
./scripts/practice test kama:1099 --lang "$impl"
```

C 和 C++ 可在测试命令末尾加 `--sanitize`。参见[训练题库](../../../../TRAINING.md)和[本地练习说明](../../../../README.md)。
