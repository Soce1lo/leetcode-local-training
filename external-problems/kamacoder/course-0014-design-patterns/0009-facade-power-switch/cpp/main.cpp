#include <iostream>

// 外观模式
// TODO: 设计设备与电源开关的接口。

int main() {
    int operation_count = 0;
    if (!(std::cin >> operation_count)) {
        return 0;
    }

    for (int i = 0; i < operation_count; ++i) {
        int device_code = 0;
        if (!(std::cin >> device_code)) {
            return 0;
        }
        // TODO: 处理设备操作并输出结果。
    }

    return 0;
}
