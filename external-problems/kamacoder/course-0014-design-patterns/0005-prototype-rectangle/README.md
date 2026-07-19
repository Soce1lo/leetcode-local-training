# 【设计模式专题之原型模式】5. 矩形原型

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1083&cid=14&lid=146>
- 设计模式：原型模式
- 网页核对日期：2026-07-19
- 输入协议：矩形属性行后给出克隆数量 N

## 题目描述

公司正在开发一个图形设计软件，其中有一个常用的图形元素是矩形。设计师在工作时可能需要频繁地创建相似的矩形，而这些矩形的基本属性是相同的（颜色、宽度、高度），为了提高设计师的工作效率，请你使用原型模式设计一个矩形对象的原型。使用该原型可以快速克隆生成新的矩形对象。

## 输入描述

首先输入一个字符串，表示矩形的基本属性信息，包括颜色、长度和宽度，用空格分隔，例如 "Red 10 5"。

然后输入一个整数 N（1 ≤ N ≤ 100），表示使用原型创建的矩形数量。

## 输出描述

对于每个矩形，输出一行字符串表示矩形的详细信息，如 "Color: Red, Width: 10,Height: 5"。

## 输入示例

```text
Red 10 5
3
```

## 输出示例

```text
Color: Red, Width: 10, Height: 5
Color: Red, Width: 10, Height: 5
Color: Red, Width: 10, Height: 5
```

## 提示信息

使用原型模式中的克隆方法实现矩形对象的创建。

## 本地练习

`samples/01.in` 和 `samples/01.out` 保存页面样例；`c/main.c` 是可离线编译的 C11 最小框架，当前尚未实现解答。

```sh
./scripts/build-external-c external-problems/kamacoder/course-0014-design-patterns/0005-prototype-rectangle
./scripts/build-external-c --sanitize external-problems/kamacoder/course-0014-design-patterns/0005-prototype-rectangle
./scripts/test-external-c external-problems/kamacoder/course-0014-design-patterns/0005-prototype-rectangle
```
