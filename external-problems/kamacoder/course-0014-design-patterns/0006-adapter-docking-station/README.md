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

`samples/01.in` 和 `samples/01.out` 保存页面样例；`c/main.c` 是可离线编译的 C11 最小框架，当前尚未实现解答。

```sh
./scripts/build-external-c external-problems/kamacoder/course-0014-design-patterns/0006-adapter-docking-station
./scripts/build-external-c --sanitize external-problems/kamacoder/course-0014-design-patterns/0006-adapter-docking-station
./scripts/test-external-c external-problems/kamacoder/course-0014-design-patterns/0006-adapter-docking-station
```
