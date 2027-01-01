# 【设计模式专题之桥接模式】10-万能遥控器

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1092&cid=14&lid=151>
- 设计模式：桥接模式
- 网页核对日期：2026-07-19
- 输入协议：首行给出操作数 N

## 题目描述

小明家有一个万能遥控器，能够支持多个品牌的电视。每个电视可以执行开机、关机和切换频道的操作，请你使用桥接模式模拟这个操作。

## 输入描述

第一行是一个整数 N（1 <= N <= 100），表示后面有 N 行输入。

接下来的 N 行，每行包含两个数字。第一个数字表示创建某个品牌的遥控和电视，第二个数字表示执行的操作。

其中，0 表示创建 Sony 品牌的电视，1 表示创建 TCL 品牌的遥控和电视；

2 表示开启电视、3表示关闭电视，4表示切换频道。

## 输出描述

对于每个操作，输出相应的执行结果。

## 输入示例

```text
6
0 2
1 2
0 4
0 3
1 4
1 3
```

## 输出示例

```text
Sony TV is ON
TCL TV is ON
Switching Sony TV channel
Sony TV is OFF
Switching TCL TV channel
TCL TV is OFF
```

## 本地练习

本题的 [C 模板](c/main.c) 和 [C++ 模板](cpp/main.cpp) 共用[样例输入](samples/01.in)和[期望输出](samples/01.out)。独立实现后，在仓库根目录按所选实现验证。下例使用 C++，切换实现时将 `impl` 改为 `c` 或已添加的 `rust`。

```sh
./scripts/practice show kama:1092
impl=cpp
./scripts/practice build kama:1092 --lang "$impl"
./scripts/practice test kama:1092 --lang "$impl"
```

C 和 C++ 可在测试命令末尾加 `--sanitize`。参见[训练题库](../../../../TRAINING.md)和[本地练习说明](../../../../README.md)。
