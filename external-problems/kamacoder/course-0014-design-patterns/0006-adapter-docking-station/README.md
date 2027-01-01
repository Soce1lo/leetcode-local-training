# 【设计模式专题之适配器模式】6. 扩展坞

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1085&cid=14&lid=147>
- 设计模式：适配器模式
- 网页核对日期：2026-07-19
- 输入协议：首行给出测试数据数 N

## 题目描述

小明购买了一台新电脑，该电脑使用 TypeC 接口，他已经有了一个USB接口的充电器和数据线，为了确保新电脑可以使用现有的USB接口充电器和数据线，他购买了一个TypeC到USB的扩展坞。

请你使用适配器模式设计并实现这个扩展坞系统，确保小明的新电脑既可以通过扩展坞使用现有的USB接口充电线和数据线，也可以使用TypeC接口充电。

## 输入描述

题目包含多行输入，第一行输入一个数字 N （1 < N <= 20)，表示后面有N组测试数据。

之后N行都是一个整数，1表示使用电脑本身的TypeC接口，2表示使用扩展坞的USB接口充电。

## 输出描述

根据每行输入，输出相应的充电信息。

## 输入示例

```text
3
1
2
1
```

## 输出示例

```text
TypeC
USB Adapter
TypeC
```

## 本地练习

本题的 [C 模板](c/main.c) 和 [C++ 模板](cpp/main.cpp) 共用[样例输入](samples/01.in)和[期望输出](samples/01.out)。独立实现后，在仓库根目录按所选实现验证。下例使用 C++，切换实现时将 `impl` 改为 `c` 或已添加的 `rust`。

```sh
./scripts/practice show kama:1085
impl=cpp
./scripts/practice build kama:1085 --lang "$impl"
./scripts/practice test kama:1085 --lang "$impl"
```

C 和 C++ 可在测试命令末尾加 `--sanitize`。参见[训练题库](../../../../TRAINING.md)和[本地练习说明](../../../../README.md)。
