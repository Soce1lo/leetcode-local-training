# 【设计模式专题之观察者模式】13. 时间观察者

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1075&cid=14&lid=154>
- 设计模式：观察者模式
- 网页核对日期：2026-07-19
- 输入协议：学生数 N、N 行姓名、时钟更新次数

## 题目描述

小明所在的学校有一个时钟（主题），每到整点时，它就会通知所有的学生（观察者）当前的时间，请你使用观察者模式实现这个时钟通知系统。

注意点：时间从 0 开始，并每隔一个小时更新一次。

## 输入描述

输入的第一行是一个整数 N（1 ≤ N ≤ 20），表示学生的数量。

接下来的 N 行，每行包含一个字符串，表示学生的姓名。

最后一行是一个整数，表示时钟更新的次数。

## 输出描述

对于每一次时钟更新，输出每个学生的姓名和当前的时间。

## 输入示例

```text
2
Alice
Bob
3
```

## 输出示例

```text
Alice 1
Bob 1
Alice 2
Bob 2
Alice 3
Bob 3
```

## 提示信息

初始时钟时间为0（12:00 AM）。

第一次更新后，时钟变为1（1:00 AM），然后通知每个学生，输出学生名称和时钟点数。

第二次更新后，时钟变为2（2:00 AM），然后再次通知每个学生，输出学生名称和时钟点数

第三次更新后，时钟变为3（3:00 AM），然后再次通知每个学生，输出学生名称和时钟点数。

## 本地练习

`samples/01.in` 和 `samples/01.out` 保存页面样例；`c/main.c` 是可离线编译的 C11 最小框架，当前尚未实现解答。

```sh
./scripts/build-external-c external-problems/kamacoder/course-0014-design-patterns/0013-observer-time-observer
./scripts/build-external-c --sanitize external-problems/kamacoder/course-0014-design-patterns/0013-observer-time-observer
./scripts/test-external-c external-problems/kamacoder/course-0014-design-patterns/0013-observer-time-observer
```
