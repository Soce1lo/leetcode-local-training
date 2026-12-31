#include <iostream>
#include <string>

// 迭代器模式
// TODO: 设计学生名单和迭代器。

int main() {
    int student_count = 0;
    if (!(std::cin >> student_count)) {
        return 0;
    }

    for (int i = 0; i < student_count; ++i) {
        std::string student_name;
        std::string student_id;
        if (!(std::cin >> student_name >> student_id)) {
            return 0;
        }
        // TODO: 将学生加入名单。
    }

    // TODO: 通过迭代器遍历名单并输出结果。
    return 0;
}
