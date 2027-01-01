# 【设计模式专题之状态模式】20-开关台灯

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1097&cid=14&lid=161>
- 设计模式：状态模式
- 网页核对日期：2026-07-19
- 输入协议：首行给出命令数 n

## 题目描述

小明家有一个灯泡，刚开始为关闭状态（OffState）。台灯可以接收一系列的指令，包括打开（"ON"）、关闭（"OFF"）和闪烁（"blink"）。每次接收到一个指令后，台灯会执行相应的操作，并输出当前灯泡的状态。请设计一个程序模拟这个灯泡系统。

## 输入描述

第一行是一个整数 n（1 <= n <= 1000），表示接收的命令数量。

接下来的 n 行，每行包含一个字符串 s，表示一个命令（"ON"、"OFF"或"blink"）。

## 输出描述

对于每个命令，输出一行，表示执行该命令后灯泡的状态。

## 输入示例

```text
5
ON
OFF
BLINK
OFF
ON
```

## 输出示例

```text
Light is ON
Light is OFF
Light is Blinking
Light is OFF
Light is ON
```

## 本地练习

本题的 [C 模板](c/main.c) 和 [C++ 模板](cpp/main.cpp) 共用[样例输入](samples/01.in)和[期望输出](samples/01.out)。独立实现后，在仓库根目录按所选实现验证。下例使用 C++，切换实现时将 `impl` 改为 `c` 或已添加的 `rust`。

```sh
./scripts/practice show kama:1097
impl=cpp
./scripts/practice build kama:1097 --lang "$impl"
./scripts/practice test kama:1097 --lang "$impl"
```

C 和 C++ 可在测试命令末尾加 `--sanitize`。参见[训练题库](../../../../TRAINING.md)和[本地练习说明](../../../../README.md)。
