#include <iostream>

// 桥接模式
// TODO: 设计遥控器与电视的接口。

int main() {
    int operation_count = 0;
    if (!(std::cin >> operation_count)) {
        return 0;
    }

    for (int i = 0; i < operation_count; ++i) {
        int brand_code = 0;
        int operation_code = 0;
        if (!(std::cin >> brand_code >> operation_code)) {
            return 0;
        }
        // TODO: 将操作交给遥控器并输出结果。
    }

    return 0;
}
