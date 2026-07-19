# 【设计模式专题装饰模式】8-咖啡加糖

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1086&cid=14&lid=149>
- 设计模式：装饰模式
- 网页核对日期：2026-07-19
- 输入协议：读取到 EOF

## 题目描述

小明喜欢品尝不同口味的咖啡，他发现每种咖啡都可以加入不同的调料，比如牛奶、糖和巧克力。他决定使用装饰者模式制作自己喜欢的咖啡。

请设计一个简单的咖啡制作系统，使用装饰者模式为咖啡添加不同的调料。系统支持两种咖啡类型：黑咖啡（Black Coffee）和拿铁（Latte）。

## 输入描述

多行输入，每行包含两个数字。第一个数字表示咖啡的选择（1 表示黑咖啡，2 表示拿铁），第二个数字表示要添加的调料类型（1 表示牛奶，2 表示糖）。

## 输出描述

根据每行输入，输出制作咖啡的过程，包括咖啡类型和添加的调料。

## 输入示例

```text
1 1
2 2
```

## 输出示例

```text
Brewing Black Coffee
Adding Milk
Brewing Latte
Adding Sugar
```

## 本地练习

`samples/01.in` 和 `samples/01.out` 保存页面样例；`c/main.c` 是可离线编译的 C11 最小框架，当前尚未实现解答。

```sh
./scripts/build-external-c external-problems/kamacoder/course-0014-design-patterns/0008-decorator-coffee-condiments
./scripts/build-external-c --sanitize external-problems/kamacoder/course-0014-design-patterns/0008-decorator-coffee-condiments
./scripts/test-external-c external-problems/kamacoder/course-0014-design-patterns/0008-decorator-coffee-condiments
```
