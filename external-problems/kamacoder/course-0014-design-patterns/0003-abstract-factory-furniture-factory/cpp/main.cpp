#include <iostream>
#include <string>

// 抽象工厂模式
// TODO: 设计家具产品与工厂的接口。

int main() {
    int order_count = 0;
    if (!(std::cin >> order_count)) {
        return 0;
    }

    for (int i = 0; i < order_count; ++i) {
        std::string furniture_style;
        if (!(std::cin >> furniture_style)) {
            return 0;
        }
        // TODO: 处理该风格的家具订单并输出结果。
    }

    return 0;
}
