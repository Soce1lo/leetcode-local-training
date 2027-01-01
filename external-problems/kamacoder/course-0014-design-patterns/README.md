# 卡码网课程 14：设计模式

课程页面列出 23 道题，仓库已收录全部题目的来源、输入输出协议和页面样例。23 道题均提供可编译的 C11 骨架和带标准输入读取骨架的 C++17 模板。用户于 2026-07-19 确认获得卡码网授权，可将题目内容保存并推送到本仓库。[卡码网设计模式课程](https://kamacoder.com/course.php?course_id=14)

从[统一训练索引](../../../TRAINING.md)按能力点和算法选题。[重点练习](FOCUS-PRACTICE.md)列出适合比较设计取舍的九道题，当前优先练习工厂方法。

## 本地练习

用原站题号查找题目，再打开所选语言的实现入口。本目录表格中的序号用于查阅课程，命令中的 `kama:1076` 使用元数据的 `problem_id`。

在仓库根目录以「积木工厂」为例：

```sh
./scripts/practice show kama:1076
./scripts/practice build kama:1076 --lang cpp
./scripts/practice test kama:1076 --lang cpp
./scripts/practice test kama:1076 --lang cpp --sanitize
```

C 入口为 `c/main.c`，C++ 入口为 `cpp/main.cpp`。用 Rust 练习时准备 `rust/main.rs` 并选择 `--lang rust`，本地需要 `rustc`。各语言共用题目目录下的 `samples/`。构建可先检查骨架；实现完成后运行样例，C 和 C++ 可再用 `--sanitize` 检查内存错误与未定义行为。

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
