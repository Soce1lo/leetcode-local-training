# 【设计模式专题之中介者模式】16-简易聊天室

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1094&cid=14&lid=157>
- 设计模式：中介者模式
- 网页核对日期：2026-07-19
- 输入协议：用户数 N、用户列表、消息记录直到 EOF

## 题目描述

小明正在设计一个简单的多人聊天室系统，有多个用户和一个聊天室中介者，用户通过中介者进行聊天，请你帮他完成这个系统的设计。

## 输入描述

第一行包括一个整数N,表示用户的数量（1 <= N <= 100) 第二行是N个用户，比如User1 User2 User3，用空格分隔 第三行开始，每行包含两个字符串，表示消息的发出者和消息内容，用空格分隔

## 输出描述

对于每个用户，输出一行，包含该用户收到的所有消息内容。

## 输入示例

```text
3
User1 User2 User3
User1 Hello_All!
User2 Hi_User1!
User3 How_is_everyone?
```

## 输出示例

```text
User2 received: Hello_All!
User3 received: Hello_All!
User1 received: Hi_User1!
User3 received: Hi_User1!
User1 received: How_is_everyone?
User2 received: How_is_everyone?
```

## 本地练习

`samples/01.in` 和 `samples/01.out` 保存页面样例；`c/main.c` 是可离线编译的 C11 最小框架，当前尚未实现解答。

```sh
./scripts/build-external-c external-problems/kamacoder/course-0014-design-patterns/0016-mediator-chatroom
./scripts/build-external-c --sanitize external-problems/kamacoder/course-0014-design-patterns/0016-mediator-chatroom
./scripts/test-external-c external-problems/kamacoder/course-0014-design-patterns/0016-mediator-chatroom
```
