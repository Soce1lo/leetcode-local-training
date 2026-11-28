#include <iostream>

// 策略模式
// TODO: 设计优惠策略的接口。

int main() {
    int calculation_count = 0;
    if (!(std::cin >> calculation_count)) {
        return 0;
    }

    for (int i = 0; i < calculation_count; ++i) {
        int price = 0;
        int strategy_code = 0;
        if (!(std::cin >> price >> strategy_code)) {
            return 0;
        }
        // TODO: 应用该次优惠策略并输出价格。
    }

    return 0;
}
