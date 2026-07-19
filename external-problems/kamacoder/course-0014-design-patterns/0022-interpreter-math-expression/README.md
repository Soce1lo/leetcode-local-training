# 【设计模式专题之解释器模式】22-数学表达式

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1096&cid=14&lid=163>
- 设计模式：解释器模式
- 网页核对日期：2026-07-19
- 输入协议：读取到 EOF

## 题目描述

小明正在设计一个计算器，用于解释用户输入的简单数学表达式，每个表达式都是由整数、加法操作符+、乘法操作符组成的，表达式中的元素之间用空格分隔，请你使用解释器模式帮他实现这个系统。

## 输入描述

每行包含一个数学表达式，表达式中包含整数、加法操作符（+）和乘法操作符（*）。 表达式中的元素之间用空格分隔。

## 输出描述

对于每个输入的数学表达式，每行输出一个整数，表示对应表达式的计算结果。

## 输入示例

```text
2 + 3
5 * 2
3 + 4 * 2
```

## 输出示例

```text
5
10
11
```

## 本地练习

`samples/01.in` 和 `samples/01.out` 保存页面样例；`c/main.c` 是可离线编译的 C11 最小框架，当前尚未实现解答。

```sh
./scripts/build-external-c external-problems/kamacoder/course-0014-design-patterns/0022-interpreter-math-expression
./scripts/build-external-c --sanitize external-problems/kamacoder/course-0014-design-patterns/0022-interpreter-math-expression
./scripts/test-external-c external-problems/kamacoder/course-0014-design-patterns/0022-interpreter-math-expression
```
