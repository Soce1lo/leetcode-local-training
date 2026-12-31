#include <iostream>
#include <string>

// 命令模式
// TODO: 设计点单命令和饮品制作对象。

int main() {
    int order_count = 0;
    if (!(std::cin >> order_count)) {
        return 0;
    }

    for (int i = 0; i < order_count; ++i) {
        std::string drink_name;
        if (!(std::cin >> drink_name)) {
            return 0;
        }
        // TODO: 记录该笔点单。
    }

    // TODO: 处理所有点单并输出制作结果。
    return 0;
}
