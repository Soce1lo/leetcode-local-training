# 【设计模式专题装饰模式】8-咖啡加糖

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1086&cid=14&lid=149>
- 设计模式：装饰模式
- 网页核对日期：2026-07-19
- 输入协议：读取到 EOF

## 题目描述

小明喜欢品尝不同口味的咖啡，他发现每种咖啡都可以加入不同的调料，比如牛奶、糖和巧克力。他决定使用装饰者模式制作自己喜欢的咖啡。

请设计一个简单的咖啡制作系统，使用装饰者模式为咖啡添加不同的调料。系统支持两种咖啡类型：黑咖啡（Black Coffee）和拿铁（Latte）。

## 输入描述

多行输入，每行包含两个数字。第一个数字表示咖啡的选择（1 表示黑咖啡，2 表示拿铁），第二个数字表示要添加的调料类型（1 表示牛奶，2 表示糖）。

## 输出描述

根据每行输入，输出制作咖啡的过程，包括咖啡类型和添加的调料。

## 输入示例

```text
1 1
2 2
```

## 输出示例

```text
Brewing Black Coffee
Adding Milk
Brewing Latte
Adding Sugar
```

## 本地练习

本题的 [C 模板](c/main.c) 和 [C++ 模板](cpp/main.cpp) 共用[样例输入](samples/01.in)和[期望输出](samples/01.out)。独立实现后，在仓库根目录按所选实现验证。下例使用 C++，切换实现时将 `impl` 改为 `c` 或已添加的 `rust`。

```sh
./scripts/practice show kama:1086
impl=cpp
./scripts/practice build kama:1086 --lang "$impl"
./scripts/practice test kama:1086 --lang "$impl"
```

C 和 C++ 可在测试命令末尾加 `--sanitize`。参见[训练题库](../../../../TRAINING.md)和[本地练习说明](../../../../README.md)。
