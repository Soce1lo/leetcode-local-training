# 【设计模式专题之访问者模式】23-图形的面积

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1098&cid=14&lid=164>
- 设计模式：访问者模式
- 网页核对日期：2026-07-19
- 输入协议：首行给出图形数 n

## 题目描述

小明家有一些圆形和长方形面积的土地，请你帮他实现一个访问者模式，使得可以通过访问者计算每块土地的面积。

图形的面积计算规则如下：

圆形的面积计算公式为：3.14 * 半径 * 半径
矩形的面积计算公式为：长 * 宽

## 输入描述

第一行是一个整数 n（1 <= n <= 1000），表示图形的数量。

接下来的 n 行，每行描述一个图形，格式为 "Circle r" 或 "Rectangle width height"，其中 r、width、height 是正整数。

## 输出描述

对于每个图形，输出一行，表示该图形的面积。

## 输入示例

```text
3
Circle 5
Rectangle 3 4
Circle 2
```

## 输出示例

```text
78.5
12
12.56
```

## 本地练习

`samples/01.in` 和 `samples/01.out` 保存页面样例；`c/main.c` 是可离线编译的 C11 最小框架，当前尚未实现解答。

```sh
./scripts/build-external-c external-problems/kamacoder/course-0014-design-patterns/0023-visitor-shape-area
./scripts/build-external-c --sanitize external-problems/kamacoder/course-0014-design-patterns/0023-visitor-shape-area
./scripts/test-external-c external-problems/kamacoder/course-0014-design-patterns/0023-visitor-shape-area
```
