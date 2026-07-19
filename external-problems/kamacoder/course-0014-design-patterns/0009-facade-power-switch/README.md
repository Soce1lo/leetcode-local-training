# 【设计模式专题之外观模式】9-电源开关

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1089&cid=14&lid=150>
- 设计模式：外观模式
- 网页核对日期：2026-07-19
- 输入协议：首行给出操作数 N

## 题目描述

小明家的电源总开关控制了家里的三个设备：空调、台灯和电视机。每个设备都有独立的开关密码，分别用数字1、2和3表示。即输入1时，空调关闭，输入2时，台灯关闭，输入3时，电视机关闭，当输入为4时，表示要关闭所有设备。请你使用外观模式编写程序来描述电源总开关的操作。

## 输入描述

第一行是一个整数 N（1 <= N <= 100），表示后面有 N 行输入。

接下来的 N 行，每行包含一个数字，表示对应设备的开关操作（1表示关闭空调，2表示关闭台灯，3表示关闭电视机，4表示关闭所有设备）。

## 输出描述

输出关闭所有设备后的状态，当输入的数字不在1-4范围内时，输出Invalid device code.

## 输入示例

```text
4
1
2
3
4
```

## 输出示例

```text
Air Conditioner is turned off.
Desk Lamp is turned off.
Television is turned off.
All devices are off.
```

## 本地练习

`samples/01.in` 和 `samples/01.out` 保存页面样例；`c/main.c` 是可离线编译的 C11 最小框架，当前尚未实现解答。

```sh
./scripts/build-external-c external-problems/kamacoder/course-0014-design-patterns/0009-facade-power-switch
./scripts/build-external-c --sanitize external-problems/kamacoder/course-0014-design-patterns/0009-facade-power-switch
./scripts/test-external-c external-problems/kamacoder/course-0014-design-patterns/0009-facade-power-switch
```
