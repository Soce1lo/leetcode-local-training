# 【设计模式专题之组合模式】11-公司组织架构

- 来源：卡码网设计模式课程 14
- 页面：<https://kamacoder.com/problempage.php?pid=1090&cid=14&lid=152>
- 设计模式：组合模式
- 网页核对日期：2026-07-19
- 输入协议：公司名、记录数 N、N 行部门或员工记录

## 题目描述

小明所在的公司内部有多个部门，每个部门下可能有不同的子部门或者员工。

请你设计一个组合模式来管理这些部门和员工，实现对公司组织结构的统一操作。部门和员工都具有一个通用的接口，可以获取他们的名称以及展示公司组织结构。

## 输入描述

第一行是一个整数 N（1 <= N <= 100），表示后面有 N 行输入。

接下来的 N 行，每行描述一个部门或员工的信息。部门的信息格式为 D 部门名称，员工的信息格式为 E 员工名称，其中 D 或 E 表示部门或员工。

## 输出描述

输出公司的组织结构，展示每个部门下的子部门和员工

## 输入示例

```text
MyCompany
8
D HR
E HRManager
D Finance
E AccountantA
E AccountantB
D IT
E DeveloperA
E DeveloperB
```

## 输出示例

```text
Company Structure:
MyCompany
  HR
    HRManager
  Finance
    AccountantA
    AccountantB
  IT
    DeveloperA
    DeveloperB
```

## 本地练习

`samples/01.in` 和 `samples/01.out` 保存页面样例；`c/main.c` 是可离线编译的 C11 最小框架，当前尚未实现解答。

```sh
./scripts/build-external-c external-problems/kamacoder/course-0014-design-patterns/0011-composite-company-structure
./scripts/build-external-c --sanitize external-problems/kamacoder/course-0014-design-patterns/0011-composite-company-structure
./scripts/test-external-c external-problems/kamacoder/course-0014-design-patterns/0011-composite-company-structure
```
