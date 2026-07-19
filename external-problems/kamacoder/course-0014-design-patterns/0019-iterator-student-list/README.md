# 【设计模式专题之迭代器模式】19-学生名单

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1099&cid=14&lid=160>
- 设计模式：迭代器模式
- 网页核对日期：2026-07-19
- 输入协议：首行给出学生数 N

## 题目描述

小明是一位老师，在进行班级点名时，希望有一个学生名单系统，请你实现迭代器模式提供一个迭代器使得可以按顺序遍历学生列表。

## 输入描述

第一行是一个整数 N （1 <= N <= 100), 表示学生的数量。

接下来的 N 行，每行包含一个学生的信息，格式为 姓名 学号

## 输出描述

输出班级点名的结果，即按顺序遍历学生列表，输出学生的姓名和学号

## 输入示例

```text
3
Alice 1001
Bob 1002
Charlie 1003
```

## 输出示例

```text
Alice 1001
Bob 1002
Charlie 1003
```

## 本地练习

`samples/01.in` 和 `samples/01.out` 保存页面样例；`c/main.c` 是可离线编译的 C11 最小框架，当前尚未实现解答。

```sh
./scripts/build-external-c external-problems/kamacoder/course-0014-design-patterns/0019-iterator-student-list
./scripts/build-external-c --sanitize external-problems/kamacoder/course-0014-design-patterns/0019-iterator-student-list
./scripts/test-external-c external-problems/kamacoder/course-0014-design-patterns/0019-iterator-student-list
```
