# 【设计模式专题之代理模式】7-小明买房子

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1088&cid=14&lid=148>
- 设计模式：代理模式
- 网页核对日期：2026-07-19
- 输入协议：首行给出房屋数量 N

## 题目描述

小明想要购买一套房子，他决定寻求一家房屋中介来帮助他找到一个面积超过100平方米的房子，只有符合条件的房子才会被传递给小明查看。

## 输入描述

第一行是一个整数 N（1 ≤ N ≤ 100），表示可供查看的房子的数量。

接下来的 N 行，每行包含一个整数，表示对应房子的房屋面积。

## 输出描述

对于每个房子，输出一行，表示是否符合购房条件。如果房屋面积超过100平方米，输出 "YES"；否则输出 "NO"。

## 输入示例

```text
3
120
80
110
```

## 输出示例

```text
YES
NO
YES
```

## 本地练习

`samples/01.in` 和 `samples/01.out` 保存页面样例；`c/main.c` 是可离线编译的 C11 最小框架，当前尚未实现解答。

```sh
./scripts/build-external-c external-problems/kamacoder/course-0014-design-patterns/0007-proxy-house-purchase
./scripts/build-external-c --sanitize external-problems/kamacoder/course-0014-design-patterns/0007-proxy-house-purchase
./scripts/test-external-c external-problems/kamacoder/course-0014-design-patterns/0007-proxy-house-purchase
```
