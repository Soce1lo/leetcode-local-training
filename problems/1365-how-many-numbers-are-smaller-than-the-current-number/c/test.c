#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "solution.c"

static void runExample(int *nums, int numsSize, const int *expected)
{
    int returnSize = 0;
    int *actual = smallerNumbersThanCurrent(nums, numsSize, &returnSize);

    assert(actual != NULL);
    assert(returnSize == numsSize);
    for (int i = 0; i < returnSize; ++i)
    {
        assert(actual[i] == expected[i]);
    }
    free(actual);
}

int main(void)
{
    int example1[] = {8, 1, 2, 2, 3};
    const int expected1[] = {4, 0, 1, 1, 3};
    int example2[] = {6, 5, 4, 8};
    const int expected2[] = {2, 1, 0, 3};
    int example3[] = {7, 7, 7, 7};
    const int expected3[] = {0, 0, 0, 0};

    runExample(example1, 5, expected1);
    runExample(example2, 4, expected2);
    runExample(example3, 4, expected3);

    puts("3/3 Examples passed");
    return 0;
}
