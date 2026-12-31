#include <iostream>
#include <string>

// 状态模式
// TODO: 设计台灯和状态接口。

int main() {
    int command_count = 0;
    if (!(std::cin >> command_count)) {
        return 0;
    }

    for (int i = 0; i < command_count; ++i) {
        std::string command;
        if (!(std::cin >> command)) {
            return 0;
        }
        // TODO: 将命令交给台灯并输出状态。
    }

    return 0;
}
