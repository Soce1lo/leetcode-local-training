#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "solution.c"

static void runExample(int *nums, int numsSize, int *except, int exceptSize)
{
    int returnSize = 0;
    returnSize = removeDuplicates(nums, numsSize);
    assert(returnSize == exceptSize);
    for (int i = 0; i < exceptSize; ++i)
    {
        assert(nums[i] == except[i]);
    }
}

int main(void)
{
    int example1[] = {1, 1, 2};
    int except1[] = {1, 2};
    int example2[] = {0, 0, 1, 1, 1, 2, 2, 3, 3, 4};
    int except2[] = {0, 1, 2, 3, 4};

    runExample(example1, 3, except1, 2);
    runExample(example2, 10, except2, 5);

    puts("2/2 Examples passed");
    return 0;
}
