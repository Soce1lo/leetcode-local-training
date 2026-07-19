# 【设计模式专题之命令模式】15-自助点餐机

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1093&cid=14&lid=156>
- 设计模式：命令模式
- 网页核对日期：2026-07-19
- 输入协议：首行给出点单数 n

## 题目描述

小明去奶茶店买奶茶，他可以通过在自助点餐机上来点不同的饮品，请你使用命令模式设计一个程序，模拟这个自助点餐系统的功能。

## 输入描述

第一行是一个整数 n（1 ≤ n ≤ 100），表示点单的数量。
接下来的 n 行，每行包含一个字符串，表示点餐的饮品名称。

## 输出描述

输出执行完所有点单后的制作情况，每行输出一种饮品的制作情况。如果制作完成，输出 "XXX is ready!"，其中 XXX 表示饮品名称。

## 输入示例

```text
4
MilkTea
Coffee
Cola
MilkTea
```

## 输出示例

```text
MilkTea is ready!
Coffee is ready!
Cola is ready!
MilkTea is ready!
```

## 本地练习

`samples/01.in` 和 `samples/01.out` 保存页面样例；`c/main.c` 是可离线编译的 C11 最小框架，当前尚未实现解答。

```sh
./scripts/build-external-c external-problems/kamacoder/course-0014-design-patterns/0015-command-self-service-ordering
./scripts/build-external-c --sanitize external-problems/kamacoder/course-0014-design-patterns/0015-command-self-service-ordering
./scripts/test-external-c external-problems/kamacoder/course-0014-design-patterns/0015-command-self-service-ordering
```
