#include <stdlib.h>

int removeDuplicates(int *nums, int numsSize)
{
    int l = 0; // 有效索引
    int r = 0; // 当前检查指针
    if (numsSize <= 1)
    {
        return numsSize;
    }

    do
    {
        // 输入已经保证为非递减数组，l 和 r只有 == 和 < 两种情况
        if (nums[r] == nums[l])
        {
            // 重复数字，删除
            r++;
            continue;
        }
        else
        {
            l++;
            // 将符合条件的数字移动到下一位
            nums[l] = nums[r++];
            continue;
        }
    } while (l <= r && r < numsSize);

    return l + 1;
}
