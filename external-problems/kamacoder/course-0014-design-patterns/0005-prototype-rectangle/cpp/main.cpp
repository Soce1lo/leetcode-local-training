#include <iostream>
#include <string>

// 原型模式
// TODO: 设计矩形原型与克隆接口。

int main() {
    std::string color;
    int width = 0;
    int height = 0;
    int clone_count = 0;
    if (!(std::cin >> color >> width >> height >> clone_count)) {
        return 0;
    }

    // TODO: 使用输入的属性创建原型。
    for (int i = 0; i < clone_count; ++i) {
        // TODO: 从原型克隆矩形并输出属性。
    }

    return 0;
}
