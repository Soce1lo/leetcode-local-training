# 【设计模式专题之策略模式】14. 超市打折

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1082&cid=14&lid=155>
- 设计模式：策略模式
- 网页核对日期：2026-07-19
- 输入协议：首行给出计算次数 N

## 题目描述

小明家的超市推出了不同的购物优惠策略，你可以根据自己的需求选择不同的优惠方式。其中，有两种主要的优惠策略：

1. 九折优惠策略：原价的90%。

2. 满减优惠策略：购物满一定金额时，可以享受相应的减免优惠。

具体的满减规则如下：

满100元减5元

满150元减15元

满200元减25元

满300元减40元

请你设计一个购物优惠系统，用户输入商品的原价和选择的优惠策略编号，系统输出计算后的价格。

## 输入描述

输入的第一行是一个整数 N（1 ≤ N ≤ 20），表示需要计算优惠的次数。

接下来的 N 行，每行输入两个整数，第一个整数M( 0 < M < 400) 表示商品的价格, 第二个整数表示优惠策略，1表示九折优惠策略，2表示满减优惠策略

## 输出描述

每行输出一个数字，表示优惠后商品的价格

## 输入示例

```text
4
100 1
200 2
300 1
300 2
```

## 输出示例

```text
90
175
270
260
```

## 本地练习

`samples/01.in` 和 `samples/01.out` 保存页面样例；`c/main.c` 是可离线编译的 C11 最小框架，当前尚未实现解答。

```sh
./scripts/build-external-c external-problems/kamacoder/course-0014-design-patterns/0014-strategy-supermarket-discount
./scripts/build-external-c --sanitize external-problems/kamacoder/course-0014-design-patterns/0014-strategy-supermarket-discount
./scripts/test-external-c external-problems/kamacoder/course-0014-design-patterns/0014-strategy-supermarket-discount
```
