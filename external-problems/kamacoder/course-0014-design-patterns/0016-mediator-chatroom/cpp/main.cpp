#include <iostream>
#include <string>

// 中介者模式
// TODO: 设计聊天室中介者与用户的接口。

int main() {
    int user_count = 0;
    if (!(std::cin >> user_count)) {
        return 0;
    }

    for (int i = 0; i < user_count; ++i) {
        std::string user_name;
        if (!(std::cin >> user_name)) {
            return 0;
        }
        // TODO: 注册聊天室用户。
    }

    std::string sender;
    std::string message;
    while (std::cin >> sender >> message) {
        // TODO: 将消息交给聊天室中介者处理。
    }

    return 0;
}
