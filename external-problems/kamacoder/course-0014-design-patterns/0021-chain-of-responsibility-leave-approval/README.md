# 【设计模式专题之责任链模式】21-请假审批

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1100&cid=14&lid=162>
- 设计模式：责任链模式
- 网页核对日期：2026-07-19
- 输入协议：首行给出申请数 N

## 题目描述

小明所在的公司请假需要在OA系统上发布申请，整个请求流程包括多个处理者，每个处理者负责处理不同范围的请假天数，如果一个处理者不能处理请求，就会将请求传递给下一个处理者，请你实现责任链模式，可以根据请求天数找到对应的处理者。

审批责任链由主管(Supervisor), 经理(Manager)和董事（Director)组成，他们分别能够处理3天、7天和10天的请假天数。如果超过10天，则进行否决。

## 输入描述

第一行是一个整数N（1 <= N <= 100), 表示请求申请的数量。

接下来的N行，每行包括一个请求申请的信息，格式为"姓名 请假天数"

## 输出描述

对于每个请假请求，输出一行，表示该请求是否被批准。如果被批准/否决，输出被哪一个职级的人批准/否决。

## 输入示例

```text
4
Alice 2
Bob 5
Tom 10
Jerry 12
```

## 输出示例

```text
Alice Approved by Supervisor.
Bob Approved by Manager.
Tom Approved by Director.
Jerry Denied by Director.
```

## 本地练习

`samples/01.in` 和 `samples/01.out` 保存页面样例；`c/main.c` 是可离线编译的 C11 最小框架，当前尚未实现解答。

```sh
./scripts/build-external-c external-problems/kamacoder/course-0014-design-patterns/0021-chain-of-responsibility-leave-approval
./scripts/build-external-c --sanitize external-problems/kamacoder/course-0014-design-patterns/0021-chain-of-responsibility-leave-approval
./scripts/test-external-c external-problems/kamacoder/course-0014-design-patterns/0021-chain-of-responsibility-leave-approval
```
