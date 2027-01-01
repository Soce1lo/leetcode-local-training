# 【设计模式专题之命令模式】15-自助点餐机

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1093&cid=14&lid=156>
- 设计模式：命令模式
- 网页核对日期：2026-07-19
- 输入协议：首行给出点单数 n

## 题目描述

小明去奶茶店买奶茶，他可以通过在自助点餐机上来点不同的饮品，请你使用命令模式设计一个程序，模拟这个自助点餐系统的功能。

## 输入描述

第一行是一个整数 n（1 ≤ n ≤ 100），表示点单的数量。
接下来的 n 行，每行包含一个字符串，表示点餐的饮品名称。

## 输出描述

输出执行完所有点单后的制作情况，每行输出一种饮品的制作情况。如果制作完成，输出 "XXX is ready!"，其中 XXX 表示饮品名称。

## 输入示例

```text
4
MilkTea
Coffee
Cola
MilkTea
```

## 输出示例

```text
MilkTea is ready!
Coffee is ready!
Cola is ready!
MilkTea is ready!
```

## 本地练习

本题的 [C 模板](c/main.c) 和 [C++ 模板](cpp/main.cpp) 共用[样例输入](samples/01.in)和[期望输出](samples/01.out)。独立实现后，在仓库根目录按所选实现验证。下例使用 C++，切换实现时将 `impl` 改为 `c` 或已添加的 `rust`。

```sh
./scripts/practice show kama:1093
impl=cpp
./scripts/practice build kama:1093 --lang "$impl"
./scripts/practice test kama:1093 --lang "$impl"
```

C 和 C++ 可在测试命令末尾加 `--sanitize`。参见[训练题库](../../../../TRAINING.md)和[本地练习说明](../../../../README.md)。
