# 【设计模式专题之模板方法模式】18-咖啡馆

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1087&cid=14&lid=159>
- 设计模式：模板方法模式
- 网页核对日期：2026-07-19
- 输入协议：读取到 EOF

## 题目描述

小明喜欢品尝不同类型的咖啡，她发现每种咖啡的制作过程有一些相同的步骤，他决定设计一个简单的咖啡制作系统，使用模板方法模式定义咖啡的制作过程。系统支持两种咖啡类型：美式咖啡（American Coffee）和拿铁（Latte）。

咖啡制作过程包括以下步骤：

1. 研磨咖啡豆 Grinding coffee beans

2. 冲泡咖啡 Brewing coffee

3. 添加调料 Adding condiments

其中，美式咖啡和拿铁的调料添加方式略有不同, 拿铁在添加调料时需要添加牛奶Adding milk

## 输入描述

多行输入，每行包含一个数字，表示咖啡的选择（1 表示美式咖啡，2 表示拿铁）。

## 输出描述

根据每行输入，输出制作咖啡的过程，包括咖啡类型和各个制作步骤，末尾有一个空行。

## 输入示例

```text
1
2
```

## 输出示例

```text
Making American Coffee:
Grinding coffee beans
Brewing coffee
Adding condiments

Making Latte:
Grinding coffee beans
Brewing coffee
Adding milk
Adding condiments
```

## 本地练习

`samples/01.in` 和 `samples/01.out` 保存页面样例；`c/main.c` 是可离线编译的 C11 最小框架，当前尚未实现解答。

```sh
./scripts/build-external-c external-problems/kamacoder/course-0014-design-patterns/0018-template-method-coffee-shop
./scripts/build-external-c --sanitize external-problems/kamacoder/course-0014-design-patterns/0018-template-method-coffee-shop
./scripts/test-external-c external-problems/kamacoder/course-0014-design-patterns/0018-template-method-coffee-shop
```
