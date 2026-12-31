#include <iostream>
#include <string>

// 工厂方法模式
// TODO: 设计积木与工厂的接口。

int main() {
    int order_count = 0;
    if (!(std::cin >> order_count)) {
        return 0;
    }

    for (int i = 0; i < order_count; ++i) {
        std::string block_type;
        int quantity = 0;
        if (!(std::cin >> block_type >> quantity)) {
            return 0;
        }
        // TODO: 根据订单生产积木并输出结果。
    }

    return 0;
}
