#include <iostream>

// 代理模式
// TODO: 设计购房服务与代理的接口。

int main() {
    int house_count = 0;
    if (!(std::cin >> house_count)) {
        return 0;
    }

    for (int i = 0; i < house_count; ++i) {
        int house_area = 0;
        if (!(std::cin >> house_area)) {
            return 0;
        }
        // TODO: 将房屋信息交给购房代理并输出结果。
    }

    return 0;
}
