#include <iostream>

// 适配器模式
// TODO: 设计充电接口和扩展坞。

int main() {
    int test_count = 0;
    if (!(std::cin >> test_count)) {
        return 0;
    }

    for (int i = 0; i < test_count; ++i) {
        int charging_type = 0;
        if (!(std::cin >> charging_type)) {
            return 0;
        }
        // TODO: 处理该次充电并输出结果。
    }

    return 0;
}
