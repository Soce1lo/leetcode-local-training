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

`samples/01.in` 和 `samples/01.out` 保存页面样例；`c/main.c` 是可离线编译的 C11 最小框架，当前尚未实现解答。

```sh
./scripts/build-external-c external-problems/kamacoder/course-0014-design-patterns/0010-bridge-universal-remote
./scripts/build-external-c --sanitize external-problems/kamacoder/course-0014-design-patterns/0010-bridge-universal-remote
./scripts/test-external-c external-problems/kamacoder/course-0014-design-patterns/0010-bridge-universal-remote
```
