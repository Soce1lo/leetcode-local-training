# 设计模式重点 C 实作：离线入口

最新学习计划要求完成 23 种模式的概念判断，但只对 9 种与 C 和嵌入式更相关的模式做完整 C11 实作。本项目是 LeetCode C 训练之后的 P2 副线：每周只使用剩余的 1–2 个学习时段，不设置固定完成题数。

这 9 道重点题的题面、输入输出协议、页面样例、`metadata.json` 和 `c/main.c` 已全部保存在仓库中。断网后不需要访问卡码网，也不要调用 LeetCode CLI。

## 当前先看

当前阶段只推进：

- [0002. 工厂方法模式：积木工厂](0002-factory-method-block-factory/README.md)

截至 2026-08-02，创建型阶段需要对 01–05 做概念对照，但只有工厂方法进入完整 C 实作。不要同时开始后面的 8 道重点题。

工厂方法的第一轮学习重点：

1. 先写出不使用模式时最简单的分支实现；
2. 识别真正变化的是“积木类型与创建过程”，而不是为了形式模拟类继承；
3. 再决定是否使用创建函数、产品结构体或函数表隔离创建逻辑；
4. 明确对象由谁创建、谁持有、谁销毁；
5. 完成页面样例和 Sanitizer 后，记录模式化实现是否比简单分支更值得。

```sh
code external-problems/kamacoder/course-0014-design-patterns/0002-factory-method-block-factory/README.md
code external-problems/kamacoder/course-0014-design-patterns/0002-factory-method-block-factory/c/main.c

./scripts/test-external-c external-problems/kamacoder/course-0014-design-patterns/0002-factory-method-block-factory
./scripts/test-external-c --sanitize external-problems/kamacoder/course-0014-design-patterns/0002-factory-method-block-factory
```

`c/main.c` 当前只有可编译的 TODO 框架，因此实现前页面样例测试会失败；这表示测试材料已就绪、解答尚未开始。

## 9 道重点题

| 阶段 | 顺序 | 模式与题目 | C 实作重点 | 当前状态 |
| --- | ---: | --- | --- | --- |
| 创建型 | 1 | [0002. 工厂方法：积木工厂](0002-factory-method-block-factory/README.md) | 创建隔离、产品表示、创建/销毁合同 | 当前先看 |
| 结构型 | 2 | [0006. 适配器：扩展坞](0006-adapter-docking-station/README.md) | 接口转换、硬件抽象层边界 | 排队 |
| 结构型 | 3 | [0007. 代理：小明买房子](0007-proxy-house-purchase/README.md) | 访问控制、资源包装、透明转发 | 排队 |
| 结构型 | 4 | [0009. 外观：电源开关](0009-facade-power-switch/README.md) | 子系统组合、稳定统一入口 | 排队 |
| 行为型 | 5 | [0013. 观察者：时间观察者](0013-observer-time-observer/README.md) | 回调列表、订阅者生命周期、通知顺序 | 排队 |
| 行为型 | 6 | [0014. 策略：超市打折](0014-strategy-supermarket-discount/README.md) | 策略函数替换、上下文与参数 | 排队 |
| 行为型 | 7 | [0015. 命令：自助点餐机](0015-command-self-service-ordering/README.md) | 请求封装、队列、执行边界 | 排队 |
| 行为型 | 8 | [0020. 状态：开关台灯](0020-state-lamp-switch/README.md) | 显式状态机、状态相关行为、转换规则 | 排队 |
| 行为型 | 9 | [0021. 责任链：请假审批](0021-chain-of-responsibility-leave-approval/README.md) | 处理器链、分层决策、终止条件 | 排队 |

阶段时间：

- 2026-07-23—2026-08-02：创建型，重点完成 `0002`；
- 2026-08-03—2026-08-16：结构型，重点完成 `0006 / 0007 / 0009`；
- 2026-08-17—2026-08-30：行为型，重点完成 `0013 / 0014 / 0015 / 0020 / 0021`；
- 2026-08-31—2026-09-07：补齐 9 道题的页面样例、Sanitizer 与复盘证据；
- 2026-09-08—2026-09-15：用 2–3 种真正有价值的模式完成组合练习，并记录至少 2 个拒绝使用模式的理由。

## 每道重点题的闭环

1. **识别变化点**：不用模式时，哪个接口、行为或生命周期会难以维护。
2. **理解标准表达**：先理解课程中的角色和协作关系，再转译为 C。
3. **比较最小方案**：先尝试普通函数、`enum`、表驱动或直接组合。
4. **设计 C 合同**：明确 `struct`、函数指针、上下文对象、所有权以及创建/销毁责任。
5. **独立实现**：只在题目的 `c/main.c` 中完成标准输入输出程序。
6. **真实验证**：运行页面样例和 AddressSanitizer、UndefinedBehaviorSanitizer。
7. **复盘取舍**：记录一个实现错误、一个设计取舍和一个闭卷问题；D+7 复习后再视为闭环。

通用验证命令：

```sh
./scripts/test-external-c <题目目录>
./scripts/test-external-c --sanitize <题目目录>
```

本地验证只覆盖页面实际提供的样例，不模拟隐藏测试，也不等于卡码网在线通过。

## C 实作边界

- 不机械复刻 Java/C++ 的类、继承和虚函数结构；
- 能用普通函数、`enum` 或表驱动清楚解决时，先保留最小方案；
- 只有模式确实改善变化隔离、接口稳定性或生命周期时，才接受额外复杂度；
- 使用函数指针或回调时，必须明确上下文对象和订阅者的有效期；
- 动态内存必须说明谁创建、谁持有、谁借用、谁释放；
- 拒绝不合适的模式是正式学习成果，不需要为了完成题目搭建伪对象系统。
