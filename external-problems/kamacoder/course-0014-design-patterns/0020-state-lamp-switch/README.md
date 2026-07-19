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

`samples/01.in` 和 `samples/01.out` 保存页面样例；`c/main.c` 是可离线编译的 C11 最小框架，当前尚未实现解答。

```sh
./scripts/build-external-c external-problems/kamacoder/course-0014-design-patterns/0020-state-lamp-switch
./scripts/build-external-c --sanitize external-problems/kamacoder/course-0014-design-patterns/0020-state-lamp-switch
./scripts/test-external-c external-problems/kamacoder/course-0014-design-patterns/0020-state-lamp-switch
```
