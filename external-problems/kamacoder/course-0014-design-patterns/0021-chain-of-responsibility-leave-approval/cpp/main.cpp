#include <iostream>
#include <string>

// 责任链模式
// TODO: 设计请假审批的处理接口。

int main() {
    int request_count = 0;
    if (!(std::cin >> request_count)) {
        return 0;
    }

    for (int i = 0; i < request_count; ++i) {
        std::string employee_name;
        int leave_days = 0;
        if (!(std::cin >> employee_name >> leave_days)) {
            return 0;
        }
        // TODO: 处理该笔请假申请并输出审批结果。
    }

    return 0;
}
