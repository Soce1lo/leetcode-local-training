#include <iostream>
#include <string>

// 观察者模式
// TODO: 设计时钟与学生观察者的接口。

int main() {
    int student_count = 0;
    if (!(std::cin >> student_count)) {
        return 0;
    }

    for (int i = 0; i < student_count; ++i) {
        std::string student_name;
        if (!(std::cin >> student_name)) {
            return 0;
        }
        // TODO: 注册学生观察者。
    }

    int update_count = 0;
    if (!(std::cin >> update_count)) {
        return 0;
    }

    for (int i = 0; i < update_count; ++i) {
        // TODO: 更新时钟并通知观察者。
    }

    return 0;
}
