#include <stdbool.h>
#include <stdlib.h>

static int cmp_int_asc(const void *lhs, const void *rhs)
{
    int a = *(const int *)lhs;
    int b = *(const int *)rhs;
    return (a > b) - (a < b);
}

// 这道题完全可以使用hash来检查，如果扫描并为这个数值建立hash索引，一旦被查到这个索引被建立就可以返回true了
// 但这里为了练习qsort所以先不用这个思路，而是排序后扫描临近元素是不是有相等
bool containsDuplicate(int *nums, int numsSize)
{
    qsort(nums, numsSize, sizeof(*nums), cmp_int_asc);
    for (int i = 0; i < numsSize - 1; i++)
    {
        if (nums[i] == nums[i + 1])
        {
            return true;
        }
    }
    return false;
}
