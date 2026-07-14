/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
#include <stdlib.h>
typedef struct ItemNode
{
    int value;
    int index;
} ItemNode;

static int cmp_item(const void *lhs, const void *rhs)
{
    const ItemNode *a = lhs;
    const ItemNode *b = rhs;
    return (a->value > b->value) - (a->value < b->value);
}
int *smallerNumbersThanCurrent(int *nums, int numsSize, int *returnSize)
{
    int *returnNums = malloc(sizeof(int) * numsSize);
    *returnSize = numsSize;
    ItemNode tmp[numsSize];
    for (int i = 0; i < numsSize; ++i)
    {
        tmp[i].index = i;
        tmp[i].value = nums[i];
    }
    qsort(tmp, numsSize, sizeof(ItemNode), cmp_item);
    int prev = -1;
    for (int i = 0; i < numsSize; ++i)
    {
        if (prev == -1 || tmp[prev].value != tmp[i].value)
        {
            prev = i;
        }
        returnNums[tmp[i].index] = prev;
    }

    return returnNums;
}
