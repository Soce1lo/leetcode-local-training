#include <iostream>
#include <string>

// 组合模式
// TODO: 设计部门与员工的公共接口。

int main() {
    std::string company_name;
    if (!std::getline(std::cin, company_name)) {
        return 0;
    }

    int record_count = 0;
    if (!(std::cin >> record_count)) {
        return 0;
    }

    for (int i = 0; i < record_count; ++i) {
        char record_type;
        std::string name;
        if (!(std::cin >> record_type >> name)) {
            return 0;
        }
        // TODO: 将部门或员工加入组织结构。
    }

    // TODO: 输出公司组织结构。

    return 0;
}
