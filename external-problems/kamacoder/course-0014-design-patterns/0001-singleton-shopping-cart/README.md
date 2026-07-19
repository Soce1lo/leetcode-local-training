# 【设计模式专题之单例模式】1.小明的购物车

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1074&cid=14&lid=142>
- 设计模式：单例模式
- 网页核对日期：2026-07-19
- 输入协议：读取到 EOF

## 题目描述

小明去了一家大型商场，拿到了一个购物车，并开始购物。请你设计一个购物车管理器，记录商品添加到购物车的信息（商品名称和购买数量），并在购买结束后打印出商品清单。（在整个购物过程中，小明只有一个购物车实例存在）。

## 输入描述

输入包含若干行，每行包含两部分信息，分别是商品名称和购买数量。商品名称和购买数量之间用空格隔开。

## 输出描述

输出包含小明购物车中的所有商品及其购买数量。每行输出一种商品的信息，格式为 "商品名称 购买数量"。

## 输入示例

```text
Apple 3
Banana 2
Orange 5
```

## 输出示例

```text
Apple 3
Banana 2
Orange 5
```

## 提示信息

本道题目请使用单例设计模式：

使用私有静态变量来保存购物车实例。

使用私有构造函数防止外部直接实例化。

## 本地练习

`samples/01.in` 和 `samples/01.out` 保存页面样例；`c/main.c` 是可离线编译的 C11 最小框架，当前尚未实现解答。

```sh
./scripts/build-external-c external-problems/kamacoder/course-0014-design-patterns/0001-singleton-shopping-cart
./scripts/build-external-c --sanitize external-problems/kamacoder/course-0014-design-patterns/0001-singleton-shopping-cart
./scripts/test-external-c external-problems/kamacoder/course-0014-design-patterns/0001-singleton-shopping-cart
```
