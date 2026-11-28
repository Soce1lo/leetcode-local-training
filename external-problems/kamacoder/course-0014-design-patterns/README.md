# 卡码网课程 14：设计模式

- 课程地址：<https://kamacoder.com/course.php?course_id=14>
- 课程题目数：23（课程页确认）
- 当前已获取：23
- C11 最小框架：23/23（可离线编译，尚未实现解答）
- C++17 练习模板：23/23（包含标准输入读取骨架）
- 重点 C 实作：9/9 题材料已就绪，见[重点 C 实作离线入口](FOCUS-PRACTICE.md)
- 题目协议：标准输入/标准输出
- 仓库模块：`external-problems/`，不属于 LeetCode `problems/`
- 内容权限：用户已于 2026-07-19 确认获得卡码网授权，可将题目内容保存并推送到本仓库

## C++ 练习

打开对应题目目录的 `cpp/main.cpp`，按 TODO 设计类、实现题目逻辑并输出结果。模板已经按题面的输入协议搭好读取流程，C 和 C++ 共用题目目录中的 `samples/`。

在仓库根目录运行以下命令，以第 2 题「积木工厂」为例。

```sh
problem=external-problems/kamacoder/course-0014-design-patterns/0002-factory-method-block-factory
./scripts/build-external-c --cpp "$problem"
./scripts/test-external-c --cpp "$problem"
./scripts/test-external-c --cpp --sanitize "$problem"
```

第一条脚本命令编译模板。后两条命令在实现完成后核对官方样例，`--sanitize` 同时启用 AddressSanitizer 和 UndefinedBehaviorSanitizer。

## 已获取题目

| 序号 | 设计模式 | 题目 | 页面 | 本地目录 |
| --- | --- | --- | --- | --- |
| 01 | 单例模式 | 小明的购物车 | <https://kamacoder.com/problempage.php?pid=1074&cid=14&lid=142> | [`0001-singleton-shopping-cart/`](0001-singleton-shopping-cart/) |
| 02 | 工厂方法模式 | 积木工厂 | <https://kamacoder.com/problempage.php?pid=1076&cid=14&lid=143> | [`0002-factory-method-block-factory/`](0002-factory-method-block-factory/) |
| 03 | 抽象工厂模式 | 家具工厂 | <https://kamacoder.com/problempage.php?pid=1077&cid=14&lid=144> | [`0003-abstract-factory-furniture-factory/`](0003-abstract-factory-furniture-factory/) |
| 04 | 建造者模式 | 自行车加工 | <https://kamacoder.com/problempage.php?pid=1084&cid=14&lid=145> | [`0004-builder-bicycle-assembly/`](0004-builder-bicycle-assembly/) |
| 05 | 原型模式 | 矩形原型 | <https://kamacoder.com/problempage.php?pid=1083&cid=14&lid=146> | [`0005-prototype-rectangle/`](0005-prototype-rectangle/) |
| 06 | 适配器模式 | 扩展坞 | <https://kamacoder.com/problempage.php?pid=1085&cid=14&lid=147> | [`0006-adapter-docking-station/`](0006-adapter-docking-station/) |
| 07 | 代理模式 | 小明买房子 | <https://kamacoder.com/problempage.php?pid=1088&cid=14&lid=148> | [`0007-proxy-house-purchase/`](0007-proxy-house-purchase/) |
| 08 | 装饰模式 | 咖啡加糖 | <https://kamacoder.com/problempage.php?pid=1086&cid=14&lid=149> | [`0008-decorator-coffee-condiments/`](0008-decorator-coffee-condiments/) |
| 09 | 外观模式 | 电源开关 | <https://kamacoder.com/problempage.php?pid=1089&cid=14&lid=150> | [`0009-facade-power-switch/`](0009-facade-power-switch/) |
| 10 | 桥接模式 | 万能遥控器 | <https://kamacoder.com/problempage.php?pid=1092&cid=14&lid=151> | [`0010-bridge-universal-remote/`](0010-bridge-universal-remote/) |
| 11 | 组合模式 | 公司组织架构 | <https://kamacoder.com/problempage.php?pid=1090&cid=14&lid=152> | [`0011-composite-company-structure/`](0011-composite-company-structure/) |
| 12 | 享元模式 | 图形编辑器 | <https://kamacoder.com/problempage.php?pid=1091&cid=14&lid=153> | [`0012-flyweight-graphics-editor/`](0012-flyweight-graphics-editor/) |
| 13 | 观察者模式 | 时间观察者 | <https://kamacoder.com/problempage.php?pid=1075&cid=14&lid=154> | [`0013-observer-time-observer/`](0013-observer-time-observer/) |
| 14 | 策略模式 | 超市打折 | <https://kamacoder.com/problempage.php?pid=1082&cid=14&lid=155> | [`0014-strategy-supermarket-discount/`](0014-strategy-supermarket-discount/) |
| 15 | 命令模式 | 自助点餐机 | <https://kamacoder.com/problempage.php?pid=1093&cid=14&lid=156> | [`0015-command-self-service-ordering/`](0015-command-self-service-ordering/) |
| 16 | 中介者模式 | 简易聊天室 | <https://kamacoder.com/problempage.php?pid=1094&cid=14&lid=157> | [`0016-mediator-chatroom/`](0016-mediator-chatroom/) |
| 17 | 备忘录模式 | redo 计数器应用 | <https://kamacoder.com/problempage.php?pid=1095&cid=14&lid=158> | [`0017-memento-redo-counter/`](0017-memento-redo-counter/) |
| 18 | 模板方法模式 | 咖啡馆 | <https://kamacoder.com/problempage.php?pid=1087&cid=14&lid=159> | [`0018-template-method-coffee-shop/`](0018-template-method-coffee-shop/) |
| 19 | 迭代器模式 | 学生名单 | <https://kamacoder.com/problempage.php?pid=1099&cid=14&lid=160> | [`0019-iterator-student-list/`](0019-iterator-student-list/) |
| 20 | 状态模式 | 开关台灯 | <https://kamacoder.com/problempage.php?pid=1097&cid=14&lid=161> | [`0020-state-lamp-switch/`](0020-state-lamp-switch/) |
| 21 | 责任链模式 | 请假审批 | <https://kamacoder.com/problempage.php?pid=1100&cid=14&lid=162> | [`0021-chain-of-responsibility-leave-approval/`](0021-chain-of-responsibility-leave-approval/) |
| 22 | 解释器模式 | 数学表达式 | <https://kamacoder.com/problempage.php?pid=1096&cid=14&lid=163> | [`0022-interpreter-math-expression/`](0022-interpreter-math-expression/) |
| 23 | 访问者模式 | 图形的面积 | <https://kamacoder.com/problempage.php?pid=1098&cid=14&lid=164> | [`0023-visitor-shape-area/`](0023-visitor-shape-area/) |
