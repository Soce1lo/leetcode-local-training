#include <iostream>
#include <string>

// 访问者模式
// TODO: 设计图形和面积访问者的接口。

int main() {
    int shape_count = 0;
    if (!(std::cin >> shape_count)) {
        return 0;
    }

    for (int i = 0; i < shape_count; ++i) {
        std::string shape_description;
        if (!std::getline(std::cin >> std::ws, shape_description)) {
            return 0;
        }
        // TODO: 根据图形描述创建对应对象，并使用访问者计算面积。
    }

    return 0;
}
