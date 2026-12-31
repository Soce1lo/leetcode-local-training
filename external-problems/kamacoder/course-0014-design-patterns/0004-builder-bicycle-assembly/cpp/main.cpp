#include <iostream>
#include <string>

// 建造者模式
// TODO: 设计自行车与建造者的接口。

int main() {
    int order_count = 0;
    if (!(std::cin >> order_count)) {
        return 0;
    }

    for (int i = 0; i < order_count; ++i) {
        std::string bicycle_type;
        if (!(std::cin >> bicycle_type)) {
            return 0;
        }
        // TODO: 根据订单装配自行车并输出配置。
    }

    return 0;
}
